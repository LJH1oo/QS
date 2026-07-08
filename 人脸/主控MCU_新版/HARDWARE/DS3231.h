#ifndef __DS3231_H
#define __DS3231_H

//#include "common.h"
#include "stm32f4xx.h"

#define DS3231_ADDR 0xD0 // DS3231 I2Cµÿ÷∑

void DS3231_Init(void);
void DS3231_ReadTime(u8* hour, u8* min,u8* sec);
void DS3231_SetTime(u8 hour, u8 min,u8 sec);

#endif

