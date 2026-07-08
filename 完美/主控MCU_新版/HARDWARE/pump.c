#include "pump.h"

/**
  * 函    数：水泵初始化
  * 参    数：无
  * 返 回 值：无
  */
void Pump_Init(void)
{
	TIM2_PWM_Init(8400-1,10-1);
}

/**
  * 函    数：水泵出水量设置
  * 参    数：Speed 要设置的速度，范围：0-100
  * 返 回 值：无
  */
void Pump_Set(unsigned int Speed)
{
		PUMP_SetCompare(Speed*100);				//PWM设置为流量值
}
