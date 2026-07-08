#include "stepmotor.h"

void StepMOTOR_Init(void)
{
	GPIO_InitTypeDef  GPIO_InitStructure;
  RCC_AHB1PeriphClockCmd(MOTOR_CLK, ENABLE);//使能GPIOE时钟

  //GPIOE初始化设置
  GPIO_InitStructure.GPIO_Pin = MOTOR_A|MOTOR_B|MOTOR_C|MOTOR_D;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;//普通输出模式
  GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;//推挽输出
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;//100MHz
  GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;//浮空输出
  GPIO_Init(MOTOR_PROT, &GPIO_InitStructure);//初始化

	GPIO_ResetBits(MOTOR_PROT, MOTOR_A|MOTOR_D|MOTOR_B|MOTOR_C);
}

void StepMOTOR_Rhythm_4_1_4(uint8_t step,uint8_t dly)
{
	switch(step)
	{
		case 0 :
			;;
		break;
		
		case 1 :
			MOTOR_A_LOW;MOTOR_B_HIGH;MOTOR_C_HIGH;MOTOR_D_HIGH;	//1
		break;
		
		case 2 :
			MOTOR_A_HIGH;MOTOR_B_LOW;MOTOR_C_HIGH;MOTOR_D_HIGH;	//2
		break;
		
		case 3 :
			MOTOR_A_HIGH;MOTOR_B_HIGH;MOTOR_C_LOW;MOTOR_D_HIGH;	//3
		break;
		
		case 4 :
			MOTOR_A_HIGH;MOTOR_B_HIGH;MOTOR_C_HIGH;MOTOR_D_LOW;	//4
		break;		
	}
	delay_ms(dly);
}

void StepMOTOR_Rhythm_4_2_4(uint8_t step,uint8_t dly)
{
	switch(step)
	{
		case 0 :
			;;
		break;
		
		case 1 :
			MOTOR_A_LOW;MOTOR_B_HIGH;MOTOR_C_HIGH;MOTOR_D_LOW;	//1
		break;
		
		case 2 :
			MOTOR_A_LOW;MOTOR_B_LOW;MOTOR_C_HIGH;MOTOR_D_HIGH;	//2
		break;
		
		case 3 :
			MOTOR_A_HIGH;MOTOR_B_LOW;MOTOR_C_LOW;MOTOR_D_HIGH;	//3
		break;
		
		case 4 :
			MOTOR_A_HIGH;MOTOR_B_HIGH;MOTOR_C_LOW;MOTOR_D_LOW;	//4
		break;		
	}
	delay_ms(dly);
}

void StepMOTOR_Rhythm_4_1_8(uint8_t step,uint8_t dly)
{
	switch(step)
	{
		case 0 :
			;;
		break;
		
		case 1 :
			MOTOR_A_LOW;MOTOR_B_HIGH;MOTOR_C_HIGH;MOTOR_D_HIGH;	//1
		break;
		
		case 2 :
			MOTOR_A_LOW;MOTOR_B_LOW;MOTOR_C_HIGH;MOTOR_D_HIGH;	//2
		break;
		
		case 3 :
			MOTOR_A_HIGH;MOTOR_B_LOW;MOTOR_C_HIGH;MOTOR_D_HIGH;	//3
		break;
		
		case 4 :
			MOTOR_A_HIGH;MOTOR_B_LOW;MOTOR_C_LOW;MOTOR_D_HIGH;	//4
		break;	
		
		case 5 :
			MOTOR_A_HIGH;MOTOR_B_HIGH;MOTOR_C_LOW;MOTOR_D_HIGH;	//5
		break;
		
		case 6 :
			MOTOR_A_HIGH;MOTOR_B_HIGH;MOTOR_C_LOW;MOTOR_D_LOW;	//6
		break;
		
		case 7 :
			MOTOR_A_HIGH;MOTOR_B_HIGH;MOTOR_C_HIGH;MOTOR_D_LOW;	//7
		break;
		
		case 8 :
			MOTOR_A_LOW;MOTOR_B_HIGH;MOTOR_C_HIGH;MOTOR_D_LOW;	//8
		break;			
	}
	delay_ms(dly);
}

void StepMOTOR_Direction(uint8_t dir,uint8_t num,uint8_t dly)	//方向 节拍 频率
{
	if(dir)
	{
		switch(num)
		{
			case 0:for(uint8_t i=1;i<9;i++){StepMOTOR_Rhythm_4_1_8(i,dly);}break;
			case 1:for(uint8_t i=1;i<5;i++){StepMOTOR_Rhythm_4_1_4(i,dly);}break;
			case 2:for(uint8_t i=1;i<5;i++){StepMOTOR_Rhythm_4_2_4(i,dly);}break;
			default:break;
		}
	}
	else
	{
		switch(num)
		{
			case 0:for(uint8_t i=8;i>0;i--){StepMOTOR_Rhythm_4_1_8(i,dly);}break;
			case 1:for(uint8_t i=4;i>0;i--){StepMOTOR_Rhythm_4_1_4(i,dly);}break;
			case 2:for(uint8_t i=4;i>0;i--){StepMOTOR_Rhythm_4_2_4(i,dly);}break;
			default:break;
		}	
	}
}

void StepMOTOR_Direction_Angle(uint8_t dir,uint8_t num,u16 angle,uint8_t dly) //方向 节拍  角度 频率
{
		for(u16 i=0;i<(64*angle/45);i++)	//64*64=4096 64*180=256 //512
		{
			StepMOTOR_Direction(dir,num,dly);	
		}
}

void StepMOTOR_STOP(void)
{
	GPIO_ResetBits(GPIOE, MOTOR_A|MOTOR_B|MOTOR_C|MOTOR_D);
}


/**
 * 驱动步进电机旋转到指定角度（绝对位置）
 * @param targetAngle 目标角度位置 (0-359度)
 * @param speed 旋转速度 (值越小速度越快)
 */
void StepMOTOR_RotateToAngle(uint16_t targetAngle, uint8_t speed) 
{
    static uint16_t currentAngle = 0;  // 静态变量保存当前角度位置
    uint16_t angleDiff;
    uint8_t direction;
    
    // 计算当前角度与目标角度的差值
    if (currentAngle < targetAngle) {
        // 计算顺时针和逆时针的角度差
        uint16_t clockwiseDiff = targetAngle - currentAngle;
        uint16_t counterClockwiseDiff = currentAngle + 360 - targetAngle;
        
        // 选择较短的路径
        if (clockwiseDiff <= counterClockwiseDiff) {
            direction = 1;  // 顺时针
            angleDiff = clockwiseDiff;
        } else {
            direction = 0;  // 逆时针
            angleDiff = counterClockwiseDiff;
        }
    } else if (currentAngle > targetAngle) {
        // 计算顺时针和逆时针的角度差
        uint16_t clockwiseDiff = currentAngle + 360 - targetAngle;
        uint16_t counterClockwiseDiff = currentAngle - targetAngle;
        
        // 选择较短的路径
        if (clockwiseDiff < counterClockwiseDiff) {
            direction = 1;  // 顺时针
            angleDiff = clockwiseDiff;
        } else {
            direction = 0;  // 逆时针
            angleDiff = counterClockwiseDiff;
        }
    } else {
        return;  // 角度相同，无需移动
    }
    
    // 计算步数 (64步 = 45度)
    uint16_t steps = (64 * angleDiff) / 45;
    
    // 驱动电机旋转到目标角度
    for (uint16_t i = 0; i < steps; i++) {
        // 假设 MOTOR_Direction 函数的参数为: 方向(0/1), 节拍, 延迟
        StepMOTOR_Direction(direction, 1, speed);
    }
    
    // 更新当前角度位置
    if (direction == 1) {  // 顺时针旋转
        currentAngle = (currentAngle + angleDiff) % 360;
    } else {  // 逆时针旋转
        currentAngle = (currentAngle >= angleDiff) ? 
                      (currentAngle - angleDiff) : 
                      (360 - (angleDiff - currentAngle));
    }
}




void StepMOTOR_RotateToAngle1(uint16_t targetAngle, uint8_t speed) 
{
    static uint16_t currentAngle = 0;  // 静态变量保存当前角度位置
    uint16_t angleDiff;
    uint8_t direction;
    
    // 角度相同，无需移动
    if (currentAngle == targetAngle) {
        return;
    }
    
    // 根据目标角度与当前角度的数值关系决定方向
    if (currentAngle < targetAngle) {
        direction = 1;  // 顺时针：数值增加
        angleDiff = targetAngle - currentAngle;
    } else {
        direction = 0;  // 逆时针：数值减少
        angleDiff = currentAngle - targetAngle;
    }
    
    // 计算步数 (64步 = 45度)
    uint16_t steps = (64 * angleDiff) / 45;
    
    // 驱动电机旋转到目标角度
    for (uint16_t i = 0; i < steps; i++) {
        // 假设 MOTOR_Direction 函数的参数为: 方向(0/1), 节拍, 延迟
        StepMOTOR_Direction(direction, 1, speed);
    }
    
    // 更新当前角度位置
    if (direction == 1) {  // 顺时针旋转
        currentAngle = (currentAngle + angleDiff) % 360;
    } else {  // 逆时针旋转
        currentAngle = (currentAngle >= angleDiff) ? 
                      (currentAngle - angleDiff) : 
                      (360 - (angleDiff - currentAngle));
    }
}
