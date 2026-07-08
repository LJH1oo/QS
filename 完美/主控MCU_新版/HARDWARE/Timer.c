#include "Timer.h"

/*******************************************************************************
* 函 数 名         : TIM2_Init
* 函数功能         : TIM2初始化
* 输    入         : per: 重装载值
*                    psc: 分频系数
* 输    出         : 无
*******************************************************************************/
void TIM2_PWM_Init(u16 per, u16 psc)
{
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
    TIM_OCInitTypeDef TIM_OCInitStructure_Motor;
    GPIO_InitTypeDef GPIO_InitStructure;
		NVIC_InitTypeDef NVIC_InitStructure;
	
    // 使能GPIOA和TIM2时钟
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
    
    // GPIOA3设置为TIM2通道4复用功能
    GPIO_PinAFConfig(GPIOA, GPIO_PinSource3, GPIO_AF_TIM2);
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF; // 复用输出模式
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3; // 选择引脚
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz; // 设置为100MHz速率
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP; // 推挽输出
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL; // 上拉
    GPIO_Init(GPIOA, &GPIO_InitStructure); // 初始化GPIO

    // 定时器基础配置
    TIM_TimeBaseInitStructure.TIM_Period = per; // PWM周期
    TIM_TimeBaseInitStructure.TIM_Prescaler = psc; // 分频系数
    TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up; // 设置向上计数模式
    TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStructure);
	
		// 使能更新中断
		TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);
		TIM_ClearITPendingBit(TIM2,TIM_IT_Update);

    //配置NVIC
    NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1; // 抢占优先级
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;        // 子优先级
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    // PWM配置
    TIM_OCInitStructure_Motor.TIM_OCMode = TIM_OCMode_PWM1; // PWM模式1
    TIM_OCInitStructure_Motor.TIM_OCPolarity = TIM_OCPolarity_High; // 极性为高
    TIM_OCInitStructure_Motor.TIM_OutputState = TIM_OutputState_Enable; // 使能输出
    TIM_OCInitStructure_Motor.TIM_Pulse = 0; // 设置默认占空比为0%
    
    // 初始化通道4（GPIOA3）
    TIM_OC4Init(TIM2, &TIM_OCInitStructure_Motor);
    TIM_OC4PreloadConfig(TIM2, TIM_OCPreload_Enable); // 使能预装载寄存器
   
    // 使能定时器
    TIM_Cmd(TIM2, ENABLE);
}


/*******************************************************************************
* 函 数 名         : TIM3_CH1_PWM_Init
* 函数功能         : TIM3通道1 PWM初始化函数
* 输    入         : per: 重装载值
*                    psc: 分频系数
* 输    出         : 无
*******************************************************************************/
void TIM3_PWM_Init(u16 per, u16 psc)
{
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
    TIM_OCInitTypeDef TIM_OCInitStructure_Motor;
    GPIO_InitTypeDef GPIO_InitStructure;
	
    // 使能GPIOB和TIM3时钟
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);
    
    // GPIOB0设置为TIM3通道1复用功能
    GPIO_PinAFConfig(GPIOA, GPIO_PinSource7, GPIO_AF_TIM3);
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF; // 复用输出模式
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7; // 选择引脚
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz; // 设置为100MHz速率
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP; // 推挽输出
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL; // 上拉
    GPIO_Init(GPIOA, &GPIO_InitStructure); // 初始化GPIO

    // 定时器基础配置
    TIM_TimeBaseInitStructure.TIM_Period = per; // PWM周期
    TIM_TimeBaseInitStructure.TIM_Prescaler = psc; // 分频系数
    TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up; // 设置向上计数模式
    TIM_TimeBaseInit(TIM3, &TIM_TimeBaseInitStructure);

    // PWM配置
    TIM_OCInitStructure_Motor.TIM_OCMode = TIM_OCMode_PWM1; // PWM模式1
    TIM_OCInitStructure_Motor.TIM_OCPolarity = TIM_OCPolarity_High; // 极性为高
    TIM_OCInitStructure_Motor.TIM_OutputState = TIM_OutputState_Enable; // 使能输出
    TIM_OCInitStructure_Motor.TIM_Pulse = 0; // 设置默认占空比为50%
    
    // 初始化通道1（GPIOB0）
    TIM_OC2Init(TIM3, &TIM_OCInitStructure_Motor);
    TIM_OC2PreloadConfig(TIM3, TIM_OCPreload_Enable); // 使能预装载寄存器
   
    // 使能定时器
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

void Motor_SetCompare(uint16_t Compare_Motor)  //直流电机驱动
{
	TIM_SetCompare2(TIM3, Compare_Motor);
}
void Servo_SetCompare(uint16_t Compare_Servo)  ////舵机驱动
{
	TIM_SetCompare1(TIM4, Compare_Servo);
}
void PUMP_SetCompare(uint16_t Compare_PUMP)  ////水泵驱动
{
	TIM_SetCompare4(TIM2, Compare_PUMP);
}
