#include "stdint.h"
#ifndef __BLUETOOTH__H
#define __BLUETOOTH__H

void USART3_Init(void);
void USART_SendByte(uint8_t Byte);
void USART_SendString(char *String);
void USART3_IRQHandler(void);

#endif
