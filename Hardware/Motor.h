#ifndef __MOTOR__H
#define __MOTOR__H
#include "sys.h"

#define Motor1_In1 PBout(13)
#define Motor1_In2 PBout(12)

#define Motor2_In1 PBout(14)
#define Motor2_In2 PBout(15)

void Motor_Init(void);
void PWM_Limit(int *motor1,int *motor2);
int absolute(int p);
void Motor_Enable(int Motor1,int Motor2);
void Stop(float *Med_Jiaodu,float *Jiaodu);


//void Motor1_Cmd(void);
//void Motor2_Cmd(void);

#endif
