#ifndef __USART4_H
#define __USART4_H

#include "stm32f4xx.h"
#include <stdint.h>
#include <stdio.h>
#include <stdarg.h>

#define SERIAL4_RX_PKT_LEN    10U

extern uint8_t Serial4_TxPacket[];
extern volatile uint8_t Serial4_RxHexPacket[];
extern volatile uint8_t Serial4_RxFlag;
extern char    Serial4_RxcharPacket[];

void Serial4_Init(void);
void Serial4_SendByte(uint8_t Byte);
void Serial4_SendArray(uint8_t *Array, uint16_t Length);
void Serial4_SendString(char *String);
void Serial4_SendNumber(uint32_t Number, uint8_t Length);
void Serial4_Printf(char *format, ...);
void Serial4_SendPacket(void);
void Serial4_SendMassRequest(void);
void Serial4_SendMassZeroCal(void);
void Serial4_SendMassRequestStream(void);
void Serial4_SendMassRequestChange(void);
void Serial4_ResetRx(void);
uint8_t Serial4_GetRxFlag(void);
uint8_t Serial4_IsValidMassPacket(void);
uint32_t Serial4_CalcMassGram(void);

#endif
