#ifndef __DHT11_H
#define __DHT11_H

#include <stm32f4xx.h>
#include "delay.h"

#define DHT22_GPIO_PORT    GPIOE
#define DHT22_GPIO_PIN     GPIO_Pin_11
#define DHT22_GPIO_CLK     RCC_AHB1Periph_GPIOE

#define DHT22_Low          GPIO_ResetBits(DHT22_GPIO_PORT, DHT22_GPIO_PIN)
#define DHT22_High         GPIO_SetBits(DHT22_GPIO_PORT, DHT22_GPIO_PIN)

#define DHT22_OUT          1
#define DHT22_IN           0

void DHT22_init(void);
void DHT22_Mode(uint8_t mode);
void DHT22_Rst(void);
uint8_t DHT22_Check(void);
uint8_t DHT22_Read_Bit(void);
uint8_t DHT22_Read_Byte(void);
uint8_t DHT22_Read_Data(uint16_t *temp, uint16_t *humi);
void DHT22_SendUart2(void);

#endif
