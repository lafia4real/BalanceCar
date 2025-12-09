#ifndef __ENCODER__H
#define __ENCODER__H

void Encoder_TIM2_Init(void);
void Encoder_TIM4_Init(void);
void TIM2_IRQHandler(void);
void TIM4_IRQHandler(void);
int Encoder_Count(int TIMx);

#endif
