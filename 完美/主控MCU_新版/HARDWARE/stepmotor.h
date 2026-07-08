#ifndef __STEPMOTOR_H
#define	__STEPMOTOR_H
#include "sys.h"

/***************根据自己需求更改****************/
// 步进电机 GPIO宏定义

#define	MOTOR_CLK				RCC_AHB1Periph_GPIOE

#define MOTOR_A 				GPIO_Pin_7
#define MOTOR_B 				GPIO_Pin_8
#define MOTOR_C 				GPIO_Pin_9
#define MOTOR_D 				GPIO_Pin_10
#define MOTOR_PROT 			GPIOE

#define MOTOR_A_HIGH GPIO_SetBits(MOTOR_PROT,MOTOR_A)
#define MOTOR_A_LOW GPIO_ResetBits(MOTOR_PROT,MOTOR_A)

#define MOTOR_B_HIGH GPIO_SetBits(MOTOR_PROT,MOTOR_B)
#define MOTOR_B_LOW GPIO_ResetBits(MOTOR_PROT,MOTOR_B)

#define MOTOR_C_HIGH GPIO_SetBits(MOTOR_PROT,MOTOR_C)
#define MOTOR_C_LOW GPIO_ResetBits(MOTOR_PROT,MOTOR_C)

#define MOTOR_D_HIGH GPIO_SetBits(MOTOR_PROT,MOTOR_D)
#define MOTOR_D_LOW GPIO_ResetBits(MOTOR_PROT,MOTOR_D)

/*********************END**********************/

void StepMOTOR_Init(void);
void StepMOTOR_Rhythm_4_1_4(u8 step,u8 dly);
void StepMOTOR_Direction(u8 dir,u8 num,u8 dly);
void StepMOTOR_Direction_Angle(u8 dir,u8 num,u16 angle,u8 dly);
void StepMOTOR_STOP(void);
void StepMOTOR_RotateToAngle(uint16_t targetAngle, uint8_t speed);
void StepMOTOR_RotateToAngle1(uint16_t targetAngle, uint8_t speed); 

#endif



