#ifndef __SERIAL5_H
#define __SERIAL5_H

#include "stm32f4xx.h"                  // Device header
#include <stdio.h>
#include "delay.h" 
#include <stdarg.h>
#include "IO.h"
#include "data.h"

//extern uint8_t Serial5_TxPacket[];
//extern uint8_t Serial5_RxHexPacket[]; //串口发送的数据存在这里
//extern char    Serial5_RxcharPacket[];

void Serial5_Init(void);
void Serial5_SendByte(uint8_t Byte);
void Serial5_SendArray(uint8_t *Array, uint16_t Length);
void Serial5_SendString(char *String);
void Serial5_SendNumber(uint32_t Number, uint8_t Length);
void Serial5_Printf(char *format, ...);

void Serial5_SendPacket(void);
uint8_t Serial5_GetRxFlag(void);//自动接收，判断这个函数等于1即可

void Recieve5_Date(void);

#endif
