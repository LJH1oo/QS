#ifndef __SERIAL4_H
#define __SERIAL4_H

#include "stm32f4xx.h"                  // Device header
#include <stdio.h>
#include "delay.h" 
#include <stdarg.h>
#include "IO.h"
#include "data.h"

extern uint8_t Serial4_TxPacket[];
extern uint8_t Serial4_RxHexPacket[]; //串口发送的数据存在这里
extern char    Serial4_RxcharPacket[];

void Serial4_Init(void);
void Serial4_SendByte(uint8_t Byte);
void Serial4_SendArray(uint8_t *Array, uint16_t Length);
void Serial4_SendString(char *String);
void Serial4_SendNumber(uint32_t Number, uint8_t Length);
void Serial4_Printf(char *format, ...);

void Serial4_SendPacket(void);
uint8_t Serial4_GetRxFlag(void);//自动接收，判断这个函数等于1即可

void Recieve4_Date(void);

#endif
