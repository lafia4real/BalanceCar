/*
 * @Author: lafia4real 1650374245@qq.com
 * @Date: 2024-12-26 17:53:36
 * @LastEditors: lafia4real 1650374245@qq.com
 * @LastEditTime: 2024-12-27 21:35:01
 * @FilePath: \平衡小车\Hardware\Bluetooth.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#include "stm32f10x.h"

uint8_t Fore,Back,Left,Right;

/**
 * @description: 蓝牙初始化函数
 * @return {*} 
 */
void USART3_Init(void)
{
    //开启时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3,ENABLE);

    //配置GPIO--Tx
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB,&GPIO_InitStructure);

    //配置GPIO--Rx
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB,&GPIO_InitStructure);

    //配置USART
    USART_InitTypeDef USART_InitStructure;
    USART_InitStructure.USART_BaudRate = 9600;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_Init(USART3,&USART_InitStructure);

    //开启串口中断
    USART_ITConfig(USART3,USART_IT_RXNE,ENABLE);

    //串口使能
    USART_Cmd(USART3,ENABLE);
}

/**
 * @description: 串口发送一个字节
 * @return {*} 
 */
void USART_SendByte(uint8_t Byte)
{
    USART_SendData(USART3,Byte);
    while(USART_GetFlagStatus(USART3,USART_FLAG_TC) == RESET);
}

/**
 * @description: 串口发送一个字符串
 * @return {*} 
 */
void USART_SendString(char *String)
{
 u16 len,j;
  len=strlen(String);
  for(j=0;j<len;j++)
  {
    USART_SendByte(*String++);
  }
}

/**
 * @description: 串口中断函数
 * @param: 'A' 前进
 *         'B' 后退
 *         'C' 停止
 *         'E' 左转
 *         'D' 右转
 * @return {*} 
 */
void USART3_IRQHandler(void)
{
	int Bluetooth_Data;
    if(USART_GetITStatus(USART3,USART_IT_RXNE) != 0)
    {
        Bluetooth_Data = USART_ReceiveData(USART3);
        if(Bluetooth_Data == 'C') Fore = 0,Back = 0,Left = 0,Right = 0;     //停止
        else if(Bluetooth_Data == 'A') Fore = 1,Back = 0,Left = 0,Right = 0;     //前进
        else if(Bluetooth_Data == 'B') Fore = 0,Back = 1,Left = 0,Right = 0;     //后退
        else if(Bluetooth_Data == 'E') Fore = 0,Back = 0,Left = 1,Right = 0;     //左转
        else if(Bluetooth_Data == 'D') Fore = 0,Back = 0,Left = 0,Right = 1;     //右转
        else Fore = 0,Back = 0,Left = 0,Right = 0;
    }
}
