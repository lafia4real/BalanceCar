/*
 * @Author: lafia4real 1650374245@qq.com
 * @Date: 2024-11-25 15:25:39
 * @LastEditors: lafia4real 1650374245@qq.com
 * @LastEditTime: 2024-12-16 22:32:56
 * @FilePath: \平衡小车\Hardware\Motor.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#include "stm32f10x.h"
#include "Motor.h"
#include "PWM.h"

int PWM_MAX = 7200;
int PWM_MIN = -7200;
char PWM_Zero=0,stop=0;

/**
 * @description: 电机初始化函数
 * @return {*}
 */
void Motor_Init(void)
{
    //开启时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);

    //配置GPIO
    GPIO_InitTypeDef GPIO_InitSturcture;
    GPIO_InitSturcture.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitSturcture.GPIO_Pin = GPIO_Pin_12 | GPIO_Pin_13 | GPIO_Pin_14 | GPIO_Pin_15;
    GPIO_InitSturcture.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB,&GPIO_InitSturcture);
}

/**
 * @description: 电机PWM幅值限制函数
 * @return {*}
 */
void PWM_Limit(int *motor1,int *motor2)
{
    if(*motor1 > PWM_MAX)   *motor1 = PWM_MAX;
    if(*motor1 < PWM_MIN)   *motor1 = PWM_MIN;

    if(*motor2 > PWM_MAX)   *motor2 = PWM_MAX;
    if(*motor2 < PWM_MIN)   *motor2 = PWM_MIN;
}

/**
 * @description: 绝对值函数
 * @return {*}
 */
int absolute(int p)
{
    int q;
    q = p > 0 ? p : (-p);
    return q;
}

/**
 * @description: 电机转向函数
 * @return {*}
 */
void Motor_Enable(int Motor1,int Motor2)
{
    //电机1转向
    if(Motor1 > 0)
    {
        Motor1_In1 = 1;
        Motor1_In2 = 0;
    }
    else
    {
        Motor1_In1 = 0;
        Motor1_In2 = 1;        
    }
    TIM_SetCompare1(TIM1,absolute(Motor1));

    //电机2转向
    if(Motor2 > 0)
    {
        Motor2_In1 = 1;
        Motor2_In2 = 0;
    }
    else
    {
        Motor2_In1 = 0;
        Motor2_In2 = 1;        
    }   
    TIM_SetCompare4(TIM1,absolute(Motor2)); 
}

/**
 * @description: 电机停转函数
 * @return {*}
 */
void Stop(float *Med_Jiaodu,float *Jiaodu)
{
	if(absolute(*Jiaodu-*Med_Jiaodu)>60)
	{
		Motor_Enable(PWM_Zero,PWM_Zero);
		stop=1;
	}
}
