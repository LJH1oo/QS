#ifndef __DHT11_H
#define __DHT11_H
#include <stm32f4xx.h>
#include "delay.h"


/*IO口定义区*/
#define DHT11_Clock  RCC_AHB1Periph_GPIOE
#define DHT11_GPIO   GPIOE
#define DHT11_GPIO_Pin GPIO_Pin_11

/*函数声明区*/
void DHT11_init(void);
extern u8 temp_val;//当前温度
extern u8 humi_val;//当前湿度
uint8_t DHT11_read(uint8_t * humi,uint8_t *temp);

#endif
