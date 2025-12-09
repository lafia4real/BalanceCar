/*
 * @Author: lafia4real 1650374245@qq.com
 * @Date: 2024-11-11 19:10:38
 * @LastEditors: lafia4real 1650374245@qq.com
 * @LastEditTime: 2024-12-26 22:35:27
 * @FilePath: \平衡小车\User\main.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#include "stm32f10x.h"                  // Device header
#include "sys.h"

#include "Delay.h"
#include "LED.h"
#include "OLED.h"
#include "PWM.h"
#include "Motor.h"
#include "mpu6050.h"
#include "inv_mpu.h"
#include "Encoder.h"
#include "PID.h"
#include "exti.h"
#include "Bluetooth.h"


uint8_t ID;
float pitch,roll,yaw;
short AX,AY,AZ,GX,GY,GZ;
int32_t TIM2_Speed;
int32_t TIM4_Speed;

int main(void)
{
	Delay_ms(5); // 延时0.5s 使MPU6050初始化稳定
	NVIC_Config();   
	
	USART3_Init();
//	USART_SendString("AT+NAME hc_05_sxwl \r\n");
	
	OLED_Init();	
	OLED_Clear();	
	
	MPU_Init();    // 初始化MPU6050
	mpu_dmp_init();	
	MPU6050_EXTI_Init();
	
	Encoder_TIM2_Init();
	Encoder_TIM4_Init();
	Motor_Init();

	PWM_Init(0,7199);
	
	OLED_ShowString(0,0,"LAFIA-",16);
	OLED_ShowCHinese(54,0,0);//平
	OLED_ShowCHinese(72,0,1);//衡
	OLED_ShowCHinese(90,0,2);//小
	OLED_ShowCHinese(108,0,3);//车
	
//	OLED_ShowString(0,2,"P:",16);
//	OLED_ShowString(0,4,"R:",16);
//	OLED_ShowString(0,6,"Y:",16);

	while(1)
	{
		//电机驱动
//		Motor1_Cmd();
//		Motor2_Cmd();
//		Motor_Enable(1,1);
		
		//六轴原始数据输出
//		MPU_Get_Gyroscope(&GX,&GY,&GZ);
//		MPU_Get_Accelerometer(&AX,&AY,&AZ);		
//		OLED_ShowSignedNum(2,1,GX,5);
//		OLED_ShowSignedNum(3,1,GY,5);
//		OLED_ShowSignedNum(4,1,GZ,5);	
//		OLED_ShowSignedNum(2,8,AX,5);
//		OLED_ShowSignedNum(3,8,AY,5);
//		OLED_ShowSignedNum(4,8,AZ,5);	
		
		//DMP角度解算
//		if(mpu_dmp_get_data(&pitch, &roll, &yaw) != 0)
//		{
//			OLED_ShowNum(36,2,pitch,2,16);
//			OLED_ShowNum(36,4,roll,2,16);
//			OLED_ShowNum(36,6,yaw,2,16);		
//		}

//		//电机转速显示
//		TIM2_Speed = Encoder_Count(2);
//		OLED_ShowUnsignedNum(54,2,TIM2_Speed,4,16);

//		TIM4_Speed = Encoder_Count(4);
//		OLED_ShowUnsignedNum(54,6,TIM4_Speed,4,16);
		

	}
}
