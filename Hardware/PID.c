/*
 * @Author: lafia4real 1650374245@qq.com
 * @Date: 2024-12-16 22:45:24
 * @LastEditors: lafia4real 1650374245@qq.com
 * @LastEditTime: 2024-12-26 22:33:45
 * @FilePath: \平衡小车\Hardware\PID.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#include "stm32f10x.h"
#include "PID.h"
#include "Encoder.h"
#include "Motor.h"
#include "mpu6050.h"
#include "inv_mpu.h"
#include "PWM.h"
#include "exti.h"

float Vertical_Kp = 240;
float Vertical_Kd = 0.68;

float Velocity_Kp = 0.65;
float Velocity_Ki = 0.00325; 

float Turn_Kd = -0.8;
float Turn_Kp = 6;

float Target_Speed = 0;     //期望速度--二次开发接口，用于控制小车前进后退及其速度
float Turn_Speed = 0;       //左右遥控数据
#define SPEED_Y 20          //俯仰(前后)最大设定速度
#define SPEED_Z 120          //偏航(左右)最大设定速度 


float Med_Angle = 0;

int Vertical_Output,Velocity_Output,Turn_Out;


int Encoder_Left,Encoder_Right,MOTO1,MOTO2;
float Pitch,Roll,Yaw;
short aacx,aacy,aacz,gyrox,gyroy,gyroz;

/**
 * @description: 直立环函数
 * @return {*} Med:机械中值角度 Angle:真实角度 Gyro_Y:真实角速度
 */
int PID_Vertical(float Med,float Angle,float Gyro_Y)
{
    int PWM_Out;

    //直立环 = P + D
    PWM_Out = Vertical_Kp * (Angle - Med) + Vertical_Kd * Gyro_Y;

    return PWM_Out;
}

/**
 * @description: 速度环函数(需要低通滤波，因为直接从编码器读取数值会有噪声
 *                         而直立环直接从MPU6050中读取，它自带滤波器，所以不用滤波)
 * @return {*}
 */
int PID_Velocity(int Target,int Encoder_left,int Encoder_right)
{
    //定义静态变量(可存储在静态存储器中，防止变量丢失)
    static int PWM_Out,Encoder_Err,Encoder_S,EnC_Err_Lowout,EnC_Err_Lowout_last;
    float a = 0.7;

    //1、计算速度误差
    Encoder_Err = ((Encoder_left + Encoder_right)- Target);

    //2、对速度误差进行低通滤波(原帖不确定是不是写错了，和网上搜的数值写反了)
    EnC_Err_Lowout = (1 - a) * Encoder_Err + a * EnC_Err_Lowout_last;
    EnC_Err_Lowout_last = EnC_Err_Lowout;   //防止速度过大影响直立环的正常工作（为啥）

    //3、对速度进行积分位移（即误差累加）
    Encoder_S += EnC_Err_Lowout;

    //4、积分限幅（误差累加的限幅）
    Encoder_S = Encoder_S > 10000 ? 10000 : (Encoder_S < (-10000) ? (-10000) : Encoder_S);

    //5、速度环 = P + I
    PWM_Out = Velocity_Kp * EnC_Err_Lowout + Velocity_Ki * Encoder_S;

    return PWM_Out;
}

/**
 * @description: 转向环函数
 * @return {*} 
 */
int PID_Turn(int Gyro_Z,int RC)
{

    int PWM_Out;

    //不是严格的PD控制器，Kd针对的是转向环的约束，但Kp针对的是遥控的转向
    PWM_Out = Turn_Kd * Gyro_Z + Turn_Kp * RC;

    return PWM_Out;
}


/**
 * @description: MPU6050中断函数
 * @return {*}
 */
void EXTI9_5_IRQHandler(void)
{
    int PWM_Out;
    if(EXTI_GetITStatus(EXTI_Line5) != 0)   //一级判定
    {
        if(PBin(5) == 0)   //二级判断
        {
            EXTI_ClearITPendingBit(EXTI_Line5);    //清除中断标志位

            //1、采集编码器数据&MPU6050角度信息
            //电机方向不一致，对其中一个电机取反
            Encoder_Left = -Encoder_Count(2);
            Encoder_Right = Encoder_Count(4);
            
            //读取角度
            mpu_dmp_get_data(&Pitch,&Roll,&Yaw);

            //读取角速度
            MPU_Get_Gyroscope(&gyrox,&gyroy,&gyroz);

            //读取加速度
            MPU_Get_Accelerometer(&aacx,&aacy,&aacz);
			
            /*********************二次开发--开始************************/
			//前后
            if((Fore == 0)&&(Back == 0)) Target_Speed = 0;
            if(Fore == 1) Target_Speed++;
            if(Back == 1) Target_Speed--;
            Target_Speed = Target_Speed > SPEED_Y ? SPEED_Y : (Target_Speed < (-SPEED_Y) ? (-SPEED_Y) : Target_Speed);

			//左右
            if((Left == 0)&&(Right == 0)) Turn_Speed = 0;
            if(Left == 1) Turn_Speed++;
            if(Right == 1) Turn_Speed--;
            Turn_Speed = Turn_Speed > SPEED_Z ? SPEED_Z : (Turn_Speed < (-SPEED_Z) ? (-SPEED_Z) : Turn_Speed);

            //转向约束
            if((Left == 0)&&(Right == 0)) Turn_Kd = -0.8;
            else if((Left == 1)||(Right == 1)) Turn_Kd = 0;

            /*********************二次开发--结束************************/

            //2、将数据压入闭环控制中，计算出控制输出量
            Velocity_Output = PID_Velocity(Target_Speed,Encoder_Left,Encoder_Right);    //速度环
            Vertical_Output = PID_Vertical(Velocity_Output + Med_Angle,Roll,gyrox);     //直立环
            Turn_Out = PID_Turn(gyroz,Turn_Speed);     //转向环

            PWM_Out = Vertical_Output;//最终输出

            //3、把控制输出量加载到电机上，完成最终控制
            MOTO1 = PWM_Out - Turn_Out;     //左电机
            MOTO2 = PWM_Out + Turn_Out;     //右电机
            PWM_Limit(&MOTO1,&MOTO2);       //PWM限幅
            Motor_Enable(MOTO1,MOTO2);      //电机使能
			
			Stop(&Med_Angle,&Pitch);//安全检测
        }
    }
}
