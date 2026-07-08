/**
  ******************************************************************************
  * @file    Air780.h
  * @brief   Air780 ���� AT ����ӿڣ�USART3��
  ******************************************************************************
  */

#ifndef __AIR780_H
#define __AIR780_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f4xx.h"
#include <stdint.h>

extern char phoneNumber[];

/** 最近一次 AT+CCLK? 原始时间串，如 "24/05/25,12:30:00+32" */
#define AIR780_CLOCK_STR_MAX  32U
extern char air780_clock_str[AIR780_CLOCK_STR_MAX];

typedef struct
{
  uint8_t year;
  uint8_t month;
  uint8_t day;
  uint8_t hour;
  uint8_t minute;
  uint8_t second;
  int8_t  tz_quarter;
  uint8_t valid;
} Air780_Clock_t;

extern Air780_Clock_t air780_clock;

unsigned int sendCommand(char *Command, char *Response, unsigned long Timeout, unsigned char Retry);
unsigned int sendCommandReceive2Keyword(char *Command, char *Response, char *Response2,
                                      unsigned long Timeout, unsigned char Retry);
void errorLog(int num);
void initair780(void);
void sendMessage(const char *number, const uint8_t *ucs2_body, uint16_t ucs2_len);

unsigned int Air780_SyncNetworkTime(void);
unsigned int Air780_QueryClock(void);

/** UCS2 短信正文最大字节数（约 70 个汉字/字符） */
#define AIR780_SMS_UCS2_MAX  260U

#define AIR780_OP_NONE       0U
#define AIR780_OP_TEACH      1U   /* 55 01 FF 教学 */
#define AIR780_OP_EXPERIMENT 2U   /* 55 02 FF 实验 */
#define AIR780_OP_SULFUR     5U   /* 55 05 FF 硫磺 */
#define AIR780_OP_H2O2       6U   /* 55 06 FF 过氧化氢 */

/** 生成带时间的 UCS2 正文（数组1），返回字节长度 */
uint16_t Air780_BuildTimeSmsUcs2(uint8_t *out, uint16_t out_max);
/** 生成带时间的 UCS2 正文（数组2），返回字节长度 */
uint16_t Air780_BuildTimeSmsUcs2_2(uint8_t *out, uint16_t out_max);
/** 生成数组2格式正文并追加 取用{质量}g */
uint16_t Air780_BuildTimeSmsUcs2_2_Mass(uint8_t *out, uint16_t out_max, uint32_t mass_gram);
unsigned int Air780_SendTimeSms(void);
/** 发送数组2对应的短信 */
unsigned int Air780_SendTimeSms2(void);
/** 发送数组2格式短信，末尾追加 取用{质量}g 及化学品/用途说明 */
unsigned int Air780_SendTimeSms2WithMass(uint32_t mass_gram, uint8_t purpose, uint8_t chemical);

/** ��ʼ��ģ�鲢�����Զ��ţ�����ǰ�� delay_init��Serial3_Init */
void Air780_InitModemAndSendTestSms(void);

#ifdef __cplusplus
}
#endif

#endif /* __AIR780_H */
