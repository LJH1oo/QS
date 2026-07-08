#include "motor.h"

/**
  * 函    数：直流电机初始化
  * 参    数：无
  * 返 回 值：无
  */
void Motor_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	
	//1.使能时钟
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC,ENABLE);
	
	//2.初始化为输出模式
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_8|GPIO_Pin_9;
	GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;   //开漏输出模式
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_100MHz;
	GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_NOPULL;	
	GPIO_Init(GPIOC,&GPIO_InitStruct);
	TIM3_PWM_Init(100-1, 84 - 1);												//初始化直流电机的底层PWM
}

/**
  * 函    数：直流电机设置速度
  * 参    数：Speed 要设置的速度，范围：-100~100
  * 返 回 值：无
  */
void Motor_SetSpeed(int8_t Speed)
{
	if (Speed >= 0)							//如果设置正转的速度值
	{
		
		GPIO_SetBits(GPIOC, GPIO_Pin_8);	//PA4置高电平
		GPIO_ResetBits(GPIOC, GPIO_Pin_9);	//PA5置低电平，设置方向为正转
		Motor_SetCompare(Speed);				//PWM设置为速度值
	}
	else									//否则，即设置反转的速度值
	{
		GPIO_ResetBits(GPIOC, GPIO_Pin_8);	//PA4置低电平
		GPIO_SetBits(GPIOC, GPIO_Pin_9);	//PA5置高电平，设置方向为反转
		Motor_SetCompare(-Speed);			//PWM设置为负的速度值，因为此时速度值为负数，而PWM只能给正数
	}
}

//void Motor2_SetSpeed(int8_t Speed)
//{
//	if (Speed >= 0)							//如果设置正转的速度值
//	{
//		GPIO_SetBits(GPIOA, GPIO_Pin_6);	//PA4置高电平
//		GPIO_ResetBits(GPIOA, GPIO_Pin_7);	//PA5置低电平，设置方向为正转
//		PWM_SetCompare3(Speed);				//PWM设置为速度值
//	}
//	else									//否则，即设置反转的速度值
//	{
//		GPIO_ResetBits(GPIOA, GPIO_Pin_6);	//PA4置低电平
//		GPIO_SetBits(GPIOA, GPIO_Pin_7);	//PA5置高电平，设置方向为反转
//		PWM_SetCompare3(-Speed);			//PWM设置为负的速度值，因为此时速度值为负数，而PWM只能给正数
//	}
//}
