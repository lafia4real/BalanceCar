#include "stm32f10x.h"
#include "PWM.h"

/**
 * @description: PWM初始化函数
 * @return {*} 无
 */
void PWM_Init(u16 Psc,u16 Per)
{
    //开启时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1,ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_AFIO,ENABLE);
    
    //配置GPIO
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8 | GPIO_Pin_11;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA,&GPIO_InitStructure);

    //配置时钟源
    TIM_InternalClockConfig(TIM1);

    //时基单元初始化
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitSturcture;
    TIM_TimeBaseInitSturcture.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInitSturcture.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInitSturcture.TIM_Period = Per;
    TIM_TimeBaseInitSturcture.TIM_Prescaler = Psc;
    TIM_TimeBaseInit(TIM1,&TIM_TimeBaseInitSturcture);

    //配置输出比较单元
    TIM_OCInitTypeDef TIM_OCInitStructure;
    TIM_OCStructInit(&TIM_OCInitStructure);
    TIM_OCInitStructure.TIM_OCIdleState = TIM_OCIdleState_Reset;
    TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
    TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
    TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
    TIM_OCInitStructure.TIM_Pulse = 0;
    TIM_OC1Init(TIM1,&TIM_OCInitStructure);
    TIM_OC4Init(TIM1,&TIM_OCInitStructure);

    //使能预装载寄存器
    TIM_OC1PreloadConfig(TIM1,TIM_OCPreload_Enable);
    TIM_OC4PreloadConfig(TIM1,TIM_OCPreload_Enable);

    //使能自动重装载寄存器
    TIM_ARRPreloadConfig(TIM1,ENABLE);

    //(高级定时器需要添加)设置TIM1的PWM主输出为使能
    TIM_CtrlPWMOutputs(TIM1,ENABLE);

    //使能计时器
    TIM_Cmd(TIM1,ENABLE);
}

//void PWM_SetCompare4(uint16_t Compare)
//{
//    TIM_SetCompare4(TIM1,Compare);
//}

//void PWM_SetCompare1(uint16_t Compare)
//{
//    TIM_SetCompare1(TIM1,Compare);
//}
