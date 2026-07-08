#include "usart.h"
#include "usart2.h"
#include "stdio.h"

uint8_t Serial1_TxPacket[7] = {0x00, 0x03, 0x02, 0x00, 0x00, 0x00, 0x00};
uint8_t Serial1_RxHexPacket[SERIAL1_RX_BUF_MAX];
uint16_t Serial1_RxPktLen;
uint8_t Serial1_RxFlag;
uint8_t Serial_RxFlag;

#if SYSTEM_SUPPORT_UCOS
#include "includes.h"
#endif

#if 1
#pragma import(__use_no_semihosting)
struct __FILE
{
	int handle;
};

FILE __stdout;

void _sys_exit(int x)
{
	x = x;
}

int fputc(int ch, FILE *f)
{
	while ((USART1->SR & 0X40) == 0);
	USART1->DR = (u8)ch;
	return ch;
}
#endif

#if EN_USART1_RX

u8 USART_RX_BUF[USART_REC_LEN];
u16 USART_RX_STA = 0;

static uint16_t Serial1_GetPktLen(uint8_t *buf, uint16_t recvLen)
{
	uint32_t payloadSize;

	if (recvLen < 7)
	{
		return 0;
	}

	payloadSize = ((uint32_t)buf[3] << 24) |
	              ((uint32_t)buf[4] << 16) |
	              ((uint32_t)buf[5] << 8) |
	              (uint32_t)buf[6];

	if (payloadSize > SERIAL1_RX_BUF_MAX - 8)
	{
		return 0;
	}

	return (uint16_t)(8 + payloadSize);
}

void uart_init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	USART_InitTypeDef USART_InitStructure;
	NVIC_InitTypeDef NVIC_InitStructure;

	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);

	GPIO_PinAFConfig(GPIOA, GPIO_PinSource9, GPIO_AF_USART1);
	GPIO_PinAFConfig(GPIOA, GPIO_PinSource10, GPIO_AF_USART1);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9 | GPIO_Pin_10;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	USART_InitStructure.USART_BaudRate = 115200;
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;
	USART_InitStructure.USART_StopBits = USART_StopBits_1;
	USART_InitStructure.USART_Parity = USART_Parity_No;
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
	USART_Init(USART1, &USART_InitStructure);

	USART_Cmd(USART1, ENABLE);
	USART_ClearFlag(USART1, USART_FLAG_TC);

	USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);

	NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);
}

uint8_t Serial_GetRxFlag(void)
{
	if (Serial_RxFlag == 1)
	{
		Serial_RxFlag = 0;
		return 1;
	}
	return 0;
}

void Serial_SendByte(uint8_t Byte)
{
	USART_SendData(USART1, Byte);
	while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
}

void Serial_SendArray(uint8_t *Array, uint16_t Length)
{
	uint16_t i;

	for (i = 0; i < Length; i++)
	{
		Serial_SendByte(Array[i]);
	}
}

void USART1_IRQHandler(void)
{
#ifdef OS_TICKS_PER_SEC
	OSIntEnter();
#endif
	static uint8_t RxState = 0;
	static uint16_t pRxPacket = 0;
	static uint16_t pktTotalLen = 0;

	if (USART_GetITStatus(USART1, USART_IT_RXNE) != RESET)
	{
		uint8_t RxData = USART_ReceiveData(USART1);

		if (RxState == 0)
		{
			if (RxData == 0xEF)
			{
				Serial1_RxHexPacket[0] = RxData;
				pRxPacket = 1;
				pktTotalLen = 0;
				RxState = 1;
			}
		}
		else if (RxState == 1)
		{
			if (RxData == 0xAA)
			{
				Serial1_RxHexPacket[1] = RxData;
				pRxPacket = 2;
				RxState = 2;
			}
			else if (RxData == 0xEF)
			{
				Serial1_RxHexPacket[0] = RxData;
				pRxPacket = 1;
				pktTotalLen = 0;
				RxState = 1;
			}
			else
			{
				RxState = 0;
			}
		}
		else if (RxState == 2)
		{
			Serial1_RxHexPacket[pRxPacket++] = RxData;

			if (pRxPacket >= 7 && pktTotalLen == 0)
			{
				pktTotalLen = Serial1_GetPktLen(Serial1_RxHexPacket, pRxPacket);
				if (pktTotalLen == 0)
				{
					RxState = 0;
					pRxPacket = 0;
				}
			}

			if (pktTotalLen > 0 && pRxPacket >= pktTotalLen)
			{
				Serial1_RxPktLen = pktTotalLen;
				Serial_RxFlag = 1;
				Serial2_SendArray(Serial1_RxHexPacket, pktTotalLen);
				RxState = 0;
				pRxPacket = 0;
				pktTotalLen = 0;
			}
			else if (pRxPacket >= SERIAL1_RX_BUF_MAX)
			{
				RxState = 0;
				pRxPacket = 0;
				pktTotalLen = 0;
			}
		}

		USART_ClearITPendingBit(USART1, USART_IT_RXNE);
	}
#ifdef OS_TICKS_PER_SEC
	OSIntExit();
#endif
}
#endif

