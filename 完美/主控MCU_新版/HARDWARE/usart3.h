#ifndef __USART3_H
#define __USART3_H

#include <stdio.h>
#include <stdarg.h>
#include <stdint.h>
#include "stm32f4xx.h"
#include "sys.h"

#define USART3_MAX_RECV_LEN   200

/** Air780 串口波特率：需与模组一致；出厂常为 115200 时在 Keil 里改为 115200UL */
#ifndef USART3_AIR780_BAUDRATE
#define USART3_AIR780_BAUDRATE  9600UL
#endif

extern unsigned char USART3_RX_BUF[USART3_MAX_RECV_LEN];
extern uint16_t USART3_rx_point;

void USART3_CLR_Buf(void);
void USART3_SendBytes(const uint8_t *data, uint16_t len);

extern uint8_t Serial3_TxPacket[];
extern uint8_t Serial3_RxHexPacket[]; //���ڷ��͵����ݴ�������
extern char    Serial3_RxcharPacket[];
extern unsigned int yuzhi[28];  //��ֵ��������ר�ñ���


void Serial3_Init(void);
void Serial3_SendByte(uint8_t Byte);
void Serial3_SendArray(uint8_t *Array, uint16_t Length);
void Serial3_SendString(char *String);
void Serial3_SendNumber(uint32_t Number, uint8_t Length);
void Serial3_Printf(char *format, ...);
void Serial3_SendPacket(void);
uint8_t Serial3_GetRxFlag(void);//�Զ����գ��ж������������1����
void Manual_yuzhi(unsigned char i);


void Serial3_Data();
void Serial3_Data1(unsigned char Addr,unsigned int N,unsigned int M);

void Recieve3_Date(void);  //�������ݵ��жϺ���
void Updata_Scr(unsigned char i);  //�����ϴ�����

void Recieve_yuzhi(void);
#endif
