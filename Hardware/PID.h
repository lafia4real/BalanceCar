#ifndef __PID__H
#define __PID__H

int PID_Vertical(float Med,float Angle,float Gyro_Y);
int PID_Velocity(int Target,int Encoder_left,int Encoder_right);
int PID_Turn(int Gyro_Z,int RC);
void EXTI9_5_IRQHandler(void);

#endif
