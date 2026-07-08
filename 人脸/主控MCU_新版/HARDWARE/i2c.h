#ifndef __I2C_H
#define __I2C_H

#include "stm32f4xx.h"

/************************ DS3231 I2C硬件参数 ************************/
#define DS3231_I2Cx              I2C1        // 使用I2C1外设
#define DS3231_I2Cx_CLK          RCC_APB1Periph_I2C1

#define DS3231_I2Cx_GPIO_PORT    GPIOB       // GPIO端口：GPIOB
#define DS3231_I2Cx_GPIO_CLK     RCC_AHB1Periph_GPIOB

#define DS3231_I2Cx_SCL_GPIO_PIN GPIO_Pin_6  // SCL引脚 -> PB6
#define DS3231_I2Cx_SDA_GPIO_PIN GPIO_Pin_7  // SDA引脚 -> PB7

#define DS3231_I2Cx_SCL_PIN_SRC  GPIO_PinSource6
#define DS3231_I2Cx_SDA_PIN_SRC  GPIO_PinSource7
#define DS3231_I2Cx_AF           GPIO_AF_I2C1 // 复用功能号：AF4

/************************ 函数声明 ************************/
void I2C2_Init(void);
void I2C_SendByte(I2C_TypeDef* I2Cx, u8 addr, u8 reg, u8 data);
u8 I2C_ReadByte(I2C_TypeDef* I2Cx, u8 addr, u8 reg);
void I2C_ReadBytes(I2C_TypeDef* I2Cx, u8 addr, u8 reg, u8* data, u8 len);

#endif