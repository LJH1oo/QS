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


extern uint8_t Serial1_TxPacket[];			   	//定义发送数据包数组
extern uint8_t Serial1_RxHexPacket[3];
extern volatile uint8_t Serial1_RxFlag;

// 如果使能了接收
#define EN_USART1_RX  1
// 接收缓冲区大小
#define USART_REC_LEN  1024

extern u8 USART_RX_BUF[USART_REC_LEN]; // 接收缓冲
extern u16 USART_RX_STA; // 接收状态标记

void uart_init(void);
void usart_RandS(void);
void Serial1_SendByte(uint8_t Byte);
void Serial1_SendArray(uint8_t *Array, uint16_t Length);
void Data_uploads(void); 
void Send_Data(unsigned int Num);
uint32_t Base_conversion(int Num);
long hexToDec(char *source);
unsigned short CRC16(unsigned char* puchMsgg , unsigned short usDataLen);
void Serial_SendByte(uint8_t Byte);
void Serial_SendArray(uint8_t *Array, uint16_t Length);
void Serial_SendT3Mass(uint32_t mass_gram);
uint8_t Serial1_GetRxFlag(void);

#endif
