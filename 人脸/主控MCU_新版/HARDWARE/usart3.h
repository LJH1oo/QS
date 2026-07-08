#ifndef __USART3_H
#define __USART3_H

#include <stdio.h>
#include <stdarg.h>
#include "math.h"
#include "string.h"
#include "sys.h"  
#include "usart.h"

extern uint8_t Serial3_TxPacket[];
extern uint8_t Serial3_RxHexPacket[]; //串口发送的数据存在这里
extern char    Serial3_RxcharPacket[];
extern unsigned int yuzhi[28];  //阈值数据数组专用变量


void Serial3_Init(void);
void Serial3_SendByte(uint8_t Byte);
void Serial3_SendArray(uint8_t *Array, uint16_t Length);
void Serial3_SendString(char *String);
void Serial3_SendNumber(uint32_t Number, uint8_t Length);
void Serial3_Printf(char *format, ...);
void Serial3_SendPacket(void);
uint8_t Serial3_GetRxFlag(void);//自动接收，判断这个函数等于1即可
void Manual_yuzhi(unsigned char i);


void Serial3_Data();
void Serial3_Data1(unsigned char Addr,unsigned int N,unsigned int M);

void Recieve3_Date(void);  //接收数据的判断函数
void Updata_Scr(unsigned char i);  //数据上传函数

void Recieve_yuzhi(void);
#endif
