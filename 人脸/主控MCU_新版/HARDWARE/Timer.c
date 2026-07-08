#include "Timer.h"

/*******************************************************************************
* ?? ?? ??         : TIM2_Init
* ????????         : TIM2?????
* ??    ??         : per: ??????
*                    psc: ??????
* ??    ??         : ??
*******************************************************************************/
void TIM2_PWM_Init(u16 per, u16 psc)
{
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
    TIM_OCInitTypeDef TIM_OCInitStructure_Motor;
    GPIO_InitTypeDef GPIO_InitStructure;
		NVIC_InitTypeDef NVIC_InitStructure;
	
    // ???GPIOA??TIM2???
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
    
    // GPIOA3?????TIM2???4????????
    GPIO_PinAFConfig(GPIOA, GPIO_PinSource3, GPIO_AF_TIM2);
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF; // ?????????
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3; // ???????
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz; // ?????100MHz????
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP; // ???????
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL; // ????
    GPIO_Init(GPIOA, &GPIO_InitStructure); // ?????GPIO

    // ?????????????
    TIM_TimeBaseInitStructure.TIM_Period = per; // PWM????
    TIM_TimeBaseInitStructure.TIM_Prescaler = psc; // ??????
    TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up; // ?????????????
    TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStructure);
	
		// ??????????
		TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);
		TIM_ClearITPendingBit(TIM2,TIM_IT_Update);

    //????NVIC
    NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1; // ????????
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;        // ???????
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    // PWM????
    TIM_OCInitStructure_Motor.TIM_OCMode = TIM_OCMode_PWM1; // PWM??1
    TIM_OCInitStructure_Motor.TIM_OCPolarity = TIM_OCPolarity_High; // ???????
    TIM_OCInitStructure_Motor.TIM_OutputState = TIM_OutputState_Enable; // ??????
    TIM_OCInitStructure_Motor.TIM_Pulse = 0; // ????????????0%
    
    // ????????4??GPIOA3??
    TIM_OC4Init(TIM2, &TIM_OCInitStructure_Motor);
    TIM_OC4PreloadConfig(TIM2, TIM_OCPreload_Enable); // ???????????
   
    // ???????
    TIM_Cmd(TIM2, ENABLE);
}


/*******************************************************************************
* ?? ?? ??         : TIM3_CH1_PWM_Init
* ????????         : TIM3???1 PWM?????????
* ??    ??         : per: ??????
*                    psc: ??????
* ??    ??         : ??
*******************************************************************************/
void TIM3_PWM_Init(u16 per, u16 psc)
{
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
    TIM_OCInitTypeDef TIM_OCInitStructure_Motor;
    GPIO_InitTypeDef GPIO_InitStructure;
	
    // ???GPIOB??TIM3???
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);
    
    // GPIOB0?????TIM3???1????????
    GPIO_PinAFConfig(GPIOA, GPIO_PinSource7, GPIO_AF_TIM3);
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF; // ?????????
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7; // ???????
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz; // ?????100MHz????
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP; // ???????
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL; // ????
    GPIO_Init(GPIOA, &GPIO_InitStructure); // ?????GPIO

    // ?????????????
    TIM_TimeBaseInitStructure.TIM_Period = per; // PWM????
    TIM_TimeBaseInitStructure.TIM_Prescaler = psc; // ??????
    TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up; // ?????????????
    TIM_TimeBaseInit(TIM3, &TIM_TimeBaseInitStructure);

    // PWM????
    TIM_OCInitStructure_Motor.TIM_OCMode = TIM_OCMode_PWM1; // PWM??1
    TIM_OCInitStructure_Motor.TIM_OCPolarity = TIM_OCPolarity_High; // ???????
    TIM_OCInitStructure_Motor.TIM_OutputState = TIM_OutputState_Enable; // ??????
    TIM_OCInitStructure_Motor.TIM_Pulse = 0; // ????????????50%
    
    // ????????1??GPIOB0??
    TIM_OC2Init(TIM3, &TIM_OCInitStructure_Motor);
    TIM_OC2PreloadConfig(TIM3, TIM_OCPreload_Enable); // ???????????
   
    // ???????
    TIM_Cmd(TIM3, ENABLE);
}





void TIM4_PWM_Init(u16 per, u16 psc)
{
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
    TIM_OCInitTypeDef TIM_OCInitStructure_Motor;
    GPIO_InitTypeDef GPIO_InitStructure;

    // 使能GPIOB和TIM4时钟
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);
    
    // GPIOB0设置为TIM3通道1复用功能
    GPIO_PinAFConfig(GPIOB, GPIO_PinSource6, GPIO_AF_TIM4);
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF; // 复用输出模式
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6; // 选择引脚
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz; // 设置为100MHz速率
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP; // 推挽输出
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP; // 上拉
    GPIO_Init(GPIOB, &GPIO_InitStructure); // 初始化GPIO

    // 定时器基础配置
    TIM_TimeBaseInitStructure.TIM_Period = per; // PWM周期
    TIM_TimeBaseInitStructure.TIM_Prescaler = psc; // 分频系数
    TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up; // 设置向上计数模式
    TIM_TimeBaseInit(TIM4, &TIM_TimeBaseInitStructure);

    // PWM配置
    TIM_OCInitStructure_Motor.TIM_OCMode = TIM_OCMode_PWM1; // PWM模式1
    TIM_OCInitStructure_Motor.TIM_OCPolarity = TIM_OCPolarity_High; // 极性为高
    TIM_OCInitStructure_Motor.TIM_OutputState = TIM_OutputState_Enable; // 使能输出
    TIM_OCInitStructure_Motor.TIM_Pulse = 0; // 设置默认占空比为50%
    
    // 初始化通道1（GPIOB6）
    TIM_OC1Init(TIM4, &TIM_OCInitStructure_Motor);
    TIM_OC1PreloadConfig(TIM4, TIM_OCPreload_Enable); // 使能预装载寄存器

    // 使能定时器
    TIM_Cmd(TIM4, ENABLE);
}


void Motor_SetCompare(uint16_t Compare_Motor)  //??????????
{
	TIM_SetCompare2(TIM3, Compare_Motor);
}
void Servo_SetCompare(uint16_t Compare_Servo)  ////舵机驱动
{
	TIM_SetCompare1(TIM4, Compare_Servo);
}
void PUMP_SetCompare(uint16_t Compare_PUMP)  ////???????
{
	TIM_SetCompare4(TIM2, Compare_PUMP);
}
