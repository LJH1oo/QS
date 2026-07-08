#include "usart3.h"
#include <stdio.h>
#include <string.h>
//���ŷ���
unsigned char USART3_RX_BUF[USART3_MAX_RECV_LEN];
uint16_t USART3_rx_point = 0;

void USART3_CLR_Buf(void)
{
  memset(USART3_RX_BUF, 0, USART3_MAX_RECV_LEN);
  USART3_rx_point = 0;
}

uint8_t Serial3_TxPacket[2];
uint8_t Serial3_RxHexPacket[2];
uint8_t Serial3_RxFlag;
char    Serial3_RxcharPacket[100];

void Serial3_Init(void)
{
  GPIO_InitTypeDef   GPIO_InitStructure;
  USART_InitTypeDef  USART_InitStructure;
  NVIC_InitTypeDef   NVIC_InitStructure;

  RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);
  RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3, ENABLE);

  GPIO_PinAFConfig(GPIOB, GPIO_PinSource10, GPIO_AF_USART3);
  GPIO_PinAFConfig(GPIOB, GPIO_PinSource11, GPIO_AF_USART3);

  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10 | GPIO_Pin_11;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
  GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
  GPIO_Init(GPIOB, &GPIO_InitStructure);

  USART_InitStructure.USART_BaudRate = USART3_AIR780_BAUDRATE;
  USART_InitStructure.USART_WordLength = USART_WordLength_8b;
  USART_InitStructure.USART_StopBits = USART_StopBits_1;
  USART_InitStructure.USART_Parity = USART_Parity_No;
  USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
  USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
  USART_Init(USART3, &USART_InitStructure);

  USART_ITConfig(USART3, USART_IT_RXNE, ENABLE);

  NVIC_InitStructure.NVIC_IRQChannel = USART3_IRQn;
  NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;
  NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
  NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
  NVIC_Init(&NVIC_InitStructure);

  USART_Cmd(USART3, ENABLE);
}

void Serial3_SendByte(uint8_t Byte)
{
  while (USART_GetFlagStatus(USART3, USART_FLAG_TXE) == RESET) { }
  USART_SendData(USART3, Byte);
}

void USART3_SendBytes(const uint8_t *data, uint16_t len)
{
  uint16_t i;
  for (i = 0; i < len; i++)
  {
    Serial3_SendByte(data[i]);
  }
}

void Serial3_SendArray(uint8_t *Array, uint16_t Length)
{
  uint16_t i;
  for (i = 0; i < Length; i++)
  {
    Serial3_SendByte(Array[i]);
  }
}

void Serial3_SendString(char *String)
{
  uint8_t i;
  for (i = 0; String[i] != '\0'; i++)
  {
    Serial3_SendByte(String[i]);
  }
}

uint32_t Serial3_Pow(uint32_t X, uint32_t Y)
{
  uint32_t Result = 1;
  while (Y--)
  {
    Result *= X;
  }
  return Result;
}

void Serial3_SendNumber(uint32_t Number, uint8_t Length)
{
  uint8_t i;
  for (i = 0; i < Length; i++)
  {
    Serial3_SendByte(Number / Serial3_Pow(10, Length - i - 1) % 10 + '0');
  }
}

int fputc3(int ch, FILE *f)
{
  (void)f;
  Serial3_SendByte((uint8_t)ch);
  return ch;
}

void Serial3_Printf(char *format, ...)
{
  char String[100];
  va_list arg;
  va_start(arg, format);
  vsprintf(String, format, arg);
  va_end(arg);
  Serial3_SendString(String);
}

void Serial3_SendPacket(void)
{
  Serial3_SendByte(0xFF);
  Serial3_SendArray(Serial3_TxPacket, 2);
  Serial3_SendByte(0xFE);
}

uint8_t Serial3_GetRxFlag(void)
{
  if (Serial3_RxFlag == 1)
  {
    Serial3_RxFlag = 0;
    return 1;
  }
  return 0;
}

void USART3_IRQHandler(void)
{
  if (USART_GetITStatus(USART3, USART_IT_RXNE) != RESET)
  {
    uint8_t b = (uint8_t)(USART_ReceiveData(USART3) & 0xFFU);
    if (USART3_rx_point < USART3_MAX_RECV_LEN)
    {
      USART3_RX_BUF[USART3_rx_point++] = b;
    }
    USART_ClearITPendingBit(USART3, USART_IT_RXNE);
  }
}
