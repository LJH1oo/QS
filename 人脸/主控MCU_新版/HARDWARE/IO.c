#include "IO.h"

/*****************************************************************************
 * @name       :void IO_Init(void)
 * @date       :2018-08-09 
 * @function   :Initialize LED GPIO
 * @parameters :None
 * @retvalue   :None
******************************************************************************/	 
void IO_Init(void)
{    	 
 	GPIO_InitTypeDef  GPIO_InitStructure;
  RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOE, ENABLE);//使能GPIOE时钟

  //GPIOE输出引脚初始化（PE2用作按键输入，不在此配置）
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1|GPIO_Pin_3|GPIO_Pin_4|GPIO_Pin_5|GPIO_Pin_6;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;//普通输出模式
  GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;//推挽输出
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;//100MHz
  GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;//浮空输出
  GPIO_Init(GPIOE, &GPIO_InitStructure);//初始化
	GPIO_SetBits(GPIOE,GPIO_Pin_1);

  //PE2按键：上拉输入，按下为低电平
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
  GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
  GPIO_Init(GPIOE, &GPIO_InitStructure);
}

/* PE2按键扫描，按下返回1（带消抖） */
uint8_t Key_PE2_Scan(void)
{
	static uint8_t key_up = 1;

	if (key_up && PEin(2) == 0)
	{
		delay_ms(10);
		if (PEin(2) == 0)
		{
			key_up = 0;
			return 1;
		}
	}
	else if (PEin(2) == 1)
	{
		key_up = 1;
	}
	return 0;
}


