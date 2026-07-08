#ifndef __USART2_H
#define __USART2_H

#include "stm32f4xx.h"

extern uint8_t Serial2_RxHexPacket[6];
extern uint8_t Serial2_RxFlag;

void uart2_init(void);
void Serial2_SendByte(uint8_t Byte);
void Serial2_SendArray(uint8_t *Array, uint16_t Length);

#endif
