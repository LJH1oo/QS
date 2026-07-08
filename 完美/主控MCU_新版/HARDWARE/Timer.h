#ifndef _Timer_H
#define _Timer_H

#include "sys.h"
#include "stm32f4xx.h"

void TIM2_PWM_Init(u16 per, u16 psc);
void TIM3_PWM_Init(u16 per,u16 psc);
void TIM4_PWM_Init(u16 per, u16 psc);
void Motor_SetCompare(uint16_t Compare_Motor);
void Servo_SetCompare(uint16_t Compare_Servo);
void PUMP_SetCompare(uint16_t Compare_PUMP);

#endif
