/*
 * @Author: lafia4real 1650374245@qq.com
 * @Date: 2024-12-01 18:01:41
 * @LastEditors: lafia4real 1650374245@qq.com
 * @LastEditTime: 2024-12-16 18:11:52
 * @FilePath: \平衡小车\Hardware\Encoder.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#include "stm32f10x.h"
#include "Encoder.h"

/**
 * @description: 编码器1初始化(左电机)
 * @return {*} 无
 */
void Encoder_TIM2_Init(void)
{
    //开启时钟
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_AFIO,ENABLE);

    //配置GPIO
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA,&GPIO_InitStructure);


    //时基单元初始化
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
    TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInitStructure.TIM_Period = 65535;
    TIM_TimeBaseInitStructure.TIM_Prescaler = 0;
    TIM_TimeBaseInit(TIM2,&TIM_TimeBaseInitStructure);

    //配置输入捕获单元
    TIM_ICInitTypeDef TIM_ICInitStructure;
    TIM_ICStructInit(&TIM_ICInitStructure);
    TIM_ICInitStructure.TIM_ICFilter = 10;
    TIM_ICInit(TIM2,&TIM_ICInitStructure);

    //配置编码器接口模式
    TIM_EncoderInterfaceConfig(TIM2,TIM_EncoderMode_TI12,TIM_ICPolarity_Rising,TIM_ICPolarity_Rising);

    //清除定时器溢出更新标志位（清除计数值）
    TIM_ClearFlag(TIM2,TIM_FLAG_Update);

    //定时器2溢出更新使能
    TIM_ITConfig(TIM2,TIM_IT_Update,ENABLE);

    //定时器数据清零（输入捕获的值从0开始计数）
    TIM_SetCounter(TIM2,0);

    //定时器使能
    TIM_Cmd(TIM2,ENABLE);
}

/**
 * @description: 编码器2初始化(右电机)
 * @return {*} 无
 */
void Encoder_TIM4_Init(void)
{
    //开启时钟
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4,ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB | RCC_APB2Periph_AFIO,ENABLE);

    //配置GPIO
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB,&GPIO_InitStructure);

    //时基单元初始化
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
    TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInitStructure.TIM_Period = 65535;
    TIM_TimeBaseInitStructure.TIM_Prescaler = 0;
    TIM_TimeBaseInit(TIM4,&TIM_TimeBaseInitStructure);

    //配置输入捕获单元
    TIM_ICInitTypeDef TIM_ICInitStructure;
    TIM_ICStructInit(&TIM_ICInitStructure);
    TIM_ICInitStructure.TIM_ICFilter = 10;
    TIM_ICInit(TIM4,&TIM_ICInitStructure);

    //配置编码器接口模式
    TIM_EncoderInterfaceConfig(TIM4,TIM_EncoderMode_TI12,TIM_ICPolarity_Rising,TIM_ICPolarity_Rising);

    //清除定时器溢出更新标志位（清除计数值）
    TIM_ClearFlag(TIM4,TIM_FLAG_Update);

    //定时器2溢出更新使能
    TIM_ITConfig(TIM4,TIM_IT_Update,ENABLE);

    //定时器数据清零（输入捕获的值从0开始计数）
    TIM_SetCounter(TIM4,0);

    //定时器使能
    TIM_Cmd(TIM4,ENABLE);
}

/**
 * @description: 电机速度读取
 * @return {*} 无
 */
int Encoder_Count(int TIMx)
{
    int value;
    switch(TIMx)
    {
        case 2:
            value = (short)TIM_GetCounter(TIM2);
            TIM_SetCounter(TIM2,0);
        break;

        case 4:
            value = (short)TIM_GetCounter(TIM4);
            TIM_SetCounter(TIM4,0);
        break;

        default:value = 0;
    }
	return value;
}

/**
 * @description: 编码器1定时器中断(左电机)
 * @return {*} 无
 */
void TIM2_IRQHandler(void)
{
    if(TIM_GetITStatus(TIM2,TIM_IT_Update) != 0)
        TIM_ClearITPendingBit(TIM2,TIM_IT_Update);
}

/**
 * @description: 编码器2定时器中断(右电机)
 * @return {*} 无
 */
void TIM4_IRQHandler(void)
{
    if(TIM_GetITStatus(TIM4,TIM_IT_Update) != 0)
        TIM_ClearITPendingBit(TIM4,TIM_IT_Update);
}
