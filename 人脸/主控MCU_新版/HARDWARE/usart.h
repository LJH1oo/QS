#ifndef __USART_H
#define __USART_H

#include "stm32f4xx.h"
#include <stdio.h>
#include "sys.h"
#include "string.h"
#include "dht11.h"
#include "adc.h"
#include "usart2.h"
#include "delay.h"

#define SERIAL1_RX_BUF_MAX  64
#define SERIAL1_SUCCESS_LEN 12

extern uint8_t Serial1_TxPacket[];
extern uint8_t Serial1_RxHexPacket[SERIAL1_RX_BUF_MAX];
extern uint16_t Serial1_RxPktLen;
extern uint8_t Serial1_RxFlag;

#define EN_USART1_RX  1
#define USART_REC_LEN  1024

extern u8 USART_RX_BUF[USART_REC_LEN];
extern u16 USART_RX_STA;

void uart_init(void);
void Serial_SendByte(uint8_t Byte);
void Serial_SendArray(uint8_t *Array, uint16_t Length);
uint8_t Serial_GetRxFlag(void);

#endif
