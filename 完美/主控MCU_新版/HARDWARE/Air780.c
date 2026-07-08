/**
  ******************************************************************************
  * @file    Air780.c
  * @brief   ���� Air780 ���ţ�AT������ USART3��PB10 TX / PB11 RX����9600 8N1
  ******************************************************************************
  */
/*改109和110的数组*/
#include "Air780.h"
#include "usart3.h"
#include "delay.h"

#include <stdio.h>
#include <string.h>

unsigned long Time_Cont = 0;

#define Success  1U
#define Failure  0U

/* 1=跳过 NTP/GPRS，入网后只 AT+CCLK?，复位后发信最快 */
#define AIR780_SKIP_NTP        1

#define AIR780_NET_WAIT_MS     60000UL
#define AIR780_NET_POLL_MS     500U
#define AIR780_CNTP_WAIT_MS    12000UL

char phoneNumber[] = "13141360158";

char air780_clock_str[AIR780_CLOCK_STR_MAX] = {0};
Air780_Clock_t air780_clock = {0};

/* 原 UCS2 中文（大端） */  /*格式：时间+姓名+用途+当前重量*/
static const uint8_t sms_msg_chinese_ucs2[] = {
  0x67, 0x4E, 0x5C, 0xA9, 0xFF, 0x0C, 0x62, 0x11, 0x72, 0x31, 0x4F, 0x60
};

/* 第二组：张三于 + 时间 + 登录管理平台 教师编号1008611 */
static const uint8_t sms_msg2_prefix_ucs2[] = {
  0x5F, 0x20, 0x4E, 0x09, 0x4E, 0x8E  /* 张三于 */
};
static const uint8_t sms_msg2_suffix_ucs2[] = {
  0x76, 0x7B, 0x5F, 0x55, 0x7B, 0xA1, 0x74, 0x06, 0x5E, 0x73, 0x53, 0xF0,
  0x00, 0x20, 0x65, 0x59, 0x5E, 0x08, 0x7F, 0x16, 0x53, 0xF7,
  0x00, 0x31, 0x00, 0x30, 0x00, 0x30, 0x00, 0x38, 0x00, 0x36, 0x00, 0x31, 0x00, 0x31
  /* 登录管理平台 教师编号1008611 */
};
static const uint8_t sms_msg2_take_ucs2[] = {
  0x53, 0xD6, 0x75, 0x28  /* 取用 */
};
/* 硫磺 */
static const uint8_t sms_word_sulfur_ucs2[] = {
  0x78, 0x6B, 0x78, 0xFA
};
/* 过氧化氢 */
static const uint8_t sms_word_h2o2_ucs2[] = {
  0x8F, 0xC7, 0x6C, 0x27, 0x53, 0x16, 0x6C, 0x22
};
/* 用于教学 */
static const uint8_t sms_phrase_for_teach_ucs2[] = {
  0x75, 0x28, 0x4E, 0x8E, 0x65, 0x59, 0x5B, 0x66  /* 用于教学 */
};
/* 用于实验 */
static const uint8_t sms_phrase_for_exp_ucs2[] = {
  0x75, 0x28, 0x4E, 0x8E, 0x5B, 0x9E, 0x9A, 0x8C
};


static uint16_t ucs2_append_raw(uint8_t *buf, uint16_t off, uint16_t max,
                                const uint8_t *raw, uint16_t raw_len)
{ 
  if (raw == NULL || raw_len == 0U)
  {
    return off;
  }
  if ((uint32_t)off + (uint32_t)raw_len > max)
  {
    return off;
  }
  memcpy(buf + off, raw, raw_len);
  return (uint16_t)(off + raw_len);
}

/* UCS2 ���ģ���ˣ����ֽ������� sizeof һ�£��� C �ַ����� strlen */
static uint16_t ucs2_append_code(uint8_t *buf, uint16_t off, uint16_t max, uint16_t code)
{
  if ((uint32_t)off + 2U > max)
  {
    return off;
  }
  buf[off] = (uint8_t)(code >> 8);
  buf[off + 1U] = (uint8_t)(code & 0xFFU);
  return (uint16_t)(off + 2U);
}

static uint16_t ucs2_append_ascii(uint8_t *buf, uint16_t off, uint16_t max, const char *s)
{
  while (s != NULL && *s != '\0')
  {
    off = ucs2_append_code(buf, off, max, (uint16_t)(uint8_t)*s);
    s++;
  }
  return off;
}

uint16_t Air780_BuildTimeSmsUcs2(uint8_t *out, uint16_t out_max)
{
  char time_txt[40];
  uint16_t len = 0U;

  if (out == NULL || out_max < 2U)
  {
    return 0U;
  }

  if (air780_clock.valid)
  {
    snprintf(time_txt, sizeof(time_txt),
             "20%02u-%02u-%02u %02u:%02u:%02u",
             (unsigned)air780_clock.year, (unsigned)air780_clock.month,
             (unsigned)air780_clock.day, (unsigned)air780_clock.hour,
             (unsigned)air780_clock.minute, (unsigned)air780_clock.second);
  }
  else if (air780_clock_str[0] != '\0')
  {
    strncpy(time_txt, air780_clock_str, sizeof(time_txt) - 1U);
    time_txt[sizeof(time_txt) - 1U] = '\0';
  }
  else
  {
    strcpy(time_txt, "--");
  }

  /* 中文 + 时间 */
  len = ucs2_append_raw(out, len, out_max,
		                     sms_msg_chinese_ucs2,         //不同的数组改这个
                        (uint16_t)sizeof(sms_msg_chinese_ucs2));//这个sizeof里的也改
  len = ucs2_append_ascii(out, len, out_max, time_txt);
  return len;
}

uint16_t Air780_BuildTimeSmsUcs2_2(uint8_t *out, uint16_t out_max)
{
  char time_txt[40];
  uint16_t len = 0U;

  if (out == NULL || out_max < 2U)
  {
    return 0U;
  }

  if (air780_clock.valid)
  {
    snprintf(time_txt, sizeof(time_txt),
             "20%02u-%02u-%02u %02u:%02u:%02u",
             (unsigned)air780_clock.year, (unsigned)air780_clock.month,
             (unsigned)air780_clock.day, (unsigned)air780_clock.hour,
             (unsigned)air780_clock.minute, (unsigned)air780_clock.second);
  }
  else if (air780_clock_str[0] != '\0')
  {
    strncpy(time_txt, air780_clock_str, sizeof(time_txt) - 1U);
    time_txt[sizeof(time_txt) - 1U] = '\0';
  }
  else
  {
    strcpy(time_txt, "--");
  }

  len = ucs2_append_raw(out, len, out_max,
                        sms_msg2_prefix_ucs2,
                        (uint16_t)sizeof(sms_msg2_prefix_ucs2));
  len = ucs2_append_ascii(out, len, out_max, time_txt);
  len = ucs2_append_raw(out, len, out_max,
                        sms_msg2_suffix_ucs2,
                        (uint16_t)sizeof(sms_msg2_suffix_ucs2));
  return len;
}

uint16_t Air780_BuildTimeSmsUcs2_2_Mass(uint8_t *out, uint16_t out_max, uint32_t mass_gram)
{
  char mass_txt[12];
  uint16_t len;

  len = Air780_BuildTimeSmsUcs2_2(out, out_max);
  if (len == 0U)
  {
    return 0U;
  }

  len = ucs2_append_raw(out, len, out_max,
                        sms_msg2_take_ucs2,
                        (uint16_t)sizeof(sms_msg2_take_ucs2));

  (void)snprintf(mass_txt, sizeof(mass_txt), "%lu", (unsigned long)mass_gram);
  len = ucs2_append_ascii(out, len, out_max, mass_txt);
  len = ucs2_append_ascii(out, len, out_max, "g");
  return len;
}

static uint16_t ucs2_append_op_detail(uint8_t *out, uint16_t off, uint16_t max,
                                      uint8_t purpose, uint8_t chemical)
{
  const uint8_t *chem = NULL;
  uint16_t chem_len = 0U;
  const uint8_t *usage = NULL;
  uint16_t usage_len = 0U;

  if (chemical == 0x05U)
  {
    chem = sms_word_sulfur_ucs2;
    chem_len = (uint16_t)sizeof(sms_word_sulfur_ucs2);
  }
  else if (chemical == 0x06U)
  {
    chem = sms_word_h2o2_ucs2;
    chem_len = (uint16_t)sizeof(sms_word_h2o2_ucs2);
  }
  else
  {
    return off;
  }

  if (purpose == 0x01U)
  {
    usage = sms_phrase_for_teach_ucs2;
    usage_len = (uint16_t)sizeof(sms_phrase_for_teach_ucs2);
  }
  else if (purpose == 0x02U)
  {
    usage = sms_phrase_for_exp_ucs2;
    usage_len = (uint16_t)sizeof(sms_phrase_for_exp_ucs2);
  }
  else
  {
    return off;
  }

  off = ucs2_append_code(out, off, max, 0x0020U);
  off = ucs2_append_raw(out, off, max, chem, chem_len);
  off = ucs2_append_code(out, off, max, 0x0020U);
  off = ucs2_append_raw(out, off, max, usage, usage_len);
  return off;
}

uint16_t Air780_BuildTimeSmsUcs2_2_MassDetail(uint8_t *out, uint16_t out_max,
                                              uint32_t mass_gram,
                                              uint8_t purpose, uint8_t chemical)
{
  uint16_t len;

  len = Air780_BuildTimeSmsUcs2_2_Mass(out, out_max, mass_gram);
  if (len == 0U)
  {
    return 0U;
  }

  len = ucs2_append_op_detail(out, len, out_max, purpose, chemical);
  return len;
}

static unsigned int Air780_WaitNetwork(unsigned long timeout_ms)
{
  unsigned long elapsed = 0U;

  while (elapsed < timeout_ms)
  {
    if (sendCommandReceive2Keyword("AT+CREG?\r\n", ",1", "OK\r\n", 1500U, 1U) == Success
        || sendCommandReceive2Keyword("AT+CREG?\r\n", ",5", "OK\r\n", 1500U, 1U) == Success)
    {
      return Success;
    }
    delay_ms(AIR780_NET_POLL_MS);
    elapsed += AIR780_NET_POLL_MS;
  }
  return Failure;
}

unsigned int Air780_SendTimeSms(void)
{
  static uint8_t sms_body[AIR780_SMS_UCS2_MAX];
  uint16_t sms_len;

  (void)Air780_QueryClock();

  sms_len = Air780_BuildTimeSmsUcs2(sms_body, (uint16_t)sizeof(sms_body));
  if (sms_len == 0U)
  {
    return Failure;
  }

  sendMessage(phoneNumber, sms_body, sms_len);
  return Success;
}

unsigned int Air780_SendTimeSms2(void)
{
  static uint8_t sms_body[AIR780_SMS_UCS2_MAX];
  uint16_t sms_len;

  (void)Air780_QueryClock();

  sms_len = Air780_BuildTimeSmsUcs2_2(sms_body, (uint16_t)sizeof(sms_body));
  if (sms_len == 0U)
  {
    return Failure;
  }

  sendMessage(phoneNumber, sms_body, sms_len);
  return Success;
}

unsigned int Air780_SendTimeSms2WithMass(uint32_t mass_gram, uint8_t purpose, uint8_t chemical)
{
  static uint8_t sms_body[AIR780_SMS_UCS2_MAX];
  uint16_t sms_len;

  (void)Air780_QueryClock();

  sms_len = Air780_BuildTimeSmsUcs2_2_MassDetail(sms_body, (uint16_t)sizeof(sms_body),
                                                 mass_gram, purpose, chemical);
  if (sms_len == 0U)
  {
    return Failure;
  }

  sendMessage(phoneNumber, sms_body, sms_len);
  return Success;
}

/**
  * @brief �ϵ���ʼ��ģ�鲢��һ�����Զ��ţ�����ǰ������� delay_init��Serial3_Init��
  */
void Air780_InitModemAndSendTestSms(void)
{
  initair780();
  delay_ms(200);
  (void)Air780_SendTimeSms();
}

/**
  * @brief �����ţ�����Ϊ UCS2 ԭʼ�ֽ�����ÿ�ַ� 2 �ֽ� Big Endian��
  * @note  �������������� strlen / strstr �ȴ����ԣ������ƿ��ܺ� 0x00����ģ�鳣������ UCS2 ���ġ�
  */
void sendMessage(const char *number, const uint8_t *ucs2_body, uint16_t ucs2_len)
{
  char send_buf[48] = {0};
  unsigned long t;

  memset(send_buf, 0, sizeof(send_buf));
  strcpy(send_buf, "AT+CMGS=\"");
  strcat(send_buf, number);
  strcat(send_buf, "\"\r\n");
  if (sendCommand(send_buf, ">", 10000U, 2U) != Success)
  {
    errorLog(7);
  }

  USART3_CLR_Buf();
  USART3_SendBytes(ucs2_body, ucs2_len);

  t = 0;
  while (t < 300U)
  {
    delay_ms(50);
    t += 50;
    if (strstr((const char *)USART3_RX_BUF, "+CMS ERROR") != NULL
        || strstr((const char *)USART3_RX_BUF, "+CME ERROR") != NULL)
    {
      errorLog(8);
    }
  }

  memset(send_buf, 0, sizeof(send_buf));
  send_buf[0] = 0x1a;
  send_buf[1] = '\0';
  if (sendCommand(send_buf, "OK\r\n", 15000U, 15U) != Success)
  {
    errorLog(9);
  }
}

void initair780(void)
{
  if (sendCommand("AT\r\n", "OK\r\n", 3000U, 3U) != Success)
  {
    errorLog(11);
  }

  if (sendCommand("AT+CSQ\r\n", "OK\r\n", 3000U, 2U) != Success)
  {
    errorLog(12);
  }
  delay_ms(50);

  if (sendCommandReceive2Keyword("AT+CPIN?\r\n", "READY", "OK\r\n", 5000U, 5U) != Success)
  {
    errorLog(13);
  }
  delay_ms(50);

  if (Air780_WaitNetwork(AIR780_NET_WAIT_MS) != Success)
  {
    errorLog(3);
  }
  delay_ms(50);

  if (sendCommand("AT+CMGF=1\r\n", "OK\r\n", 3000U, 3U) != Success)
  {
    errorLog(5);
  }

  /*
   * ���� UCS2��CSMP ���һ�� DCS=8��
   * ���� AT+CSCS="UCS2"������ CMGS ����ҲҪ UCS2���������� ��>����
   */
  if (sendCommand("AT+CSCS=\"GSM\"\r\n", "OK\r\n", 3000U, 3U) != Success)
  {
    errorLog(5);
  }

  if (sendCommand("AT+CSMP=17,167,0,8\r\n", "OK\r\n", 3000U, 3U) != Success)
  {
    errorLog(6);
  }

#if (AIR780_SKIP_NTP != 0)
  (void)Air780_QueryClock();
#else
  if (Air780_SyncNetworkTime() != Success)
  {
    (void)Air780_QueryClock();
  }
#endif
}

unsigned int Air780_SyncNetworkTime(void)
{
  if (sendCommand("AT+SAPBR=3,1,\"CONTYPE\",\"GPRS\"\r\n", "OK\r\n", 5000U, 2U) != Success)
  {
    return Failure;
  }

  if (sendCommand("AT+SAPBR=3,1,\"APN\",\"\"\r\n", "OK\r\n", 5000U, 2U) != Success)
  {
    return Failure;
  }

  if (sendCommand("AT+SAPBR=1,1\r\n", "OK\r\n", 10000U, 2U) != Success)
  {
    return Failure;
  }
  delay_ms(50);

  if (sendCommand("AT+CNTPCID=1\r\n", "OK\r\n", 3000U, 2U) != Success)
  {
    return Failure;
  }
  USART3_CLR_Buf();
  USART3_SendBytes((const uint8_t *)"AT+CNTP\r\n", 9U);

  Time_Cont = 0;
  while (Time_Cont < AIR780_CNTP_WAIT_MS)
  {
    delay_ms(100);
    Time_Cont += 100;
    if (strstr((const char *)USART3_RX_BUF, "+CNTP: 1") != NULL
        || strstr((const char *)USART3_RX_BUF, "+CNTP:1") != NULL)
    {
      USART3_CLR_Buf();
      (void)sendCommand("AT+SAPBR=0,1\r\n", "OK\r\n", 8000U, 3U);
      delay_ms(100);
      return Air780_QueryClock();
    }
    if (strstr((const char *)USART3_RX_BUF, "+CNTP: 6") != NULL
        || strstr((const char *)USART3_RX_BUF, "+CNTP:6") != NULL)
    {
      break;
    }
  }
  USART3_CLR_Buf();
  return Failure;
}

unsigned int Air780_QueryClock(void)
{
  const char *p;
  char sign;
  int y, mo, d, h, mi, s, tz;
  unsigned char n;

  air780_clock.valid = 0U;
  memset(air780_clock_str, 0, sizeof(air780_clock_str));

  USART3_CLR_Buf();
  for (n = 0; n < 2U; n++)
  {
    USART3_SendBytes((const uint8_t *)"AT+CCLK?\r\n", 10U);

    Time_Cont = 0;
    while (Time_Cont < 2000U)
    {
      delay_ms(100);
      Time_Cont += 100;
      if (strstr((const char *)USART3_RX_BUF, "+CCLK:") == NULL
          || strstr((const char *)USART3_RX_BUF, "OK") == NULL)
      {
        continue;
      }

      p = strstr((const char *)USART3_RX_BUF, "+CCLK:");
      p = strchr(p, '\"');
      if (p == NULL)
      {
        break;
      }
      p++;

      if (sscanf(p, "%d/%d/%d,%d:%d:%d%c%d",
                 &y, &mo, &d, &h, &mi, &s, &sign, &tz) != 8)
      {
        break;
      }

      snprintf(air780_clock_str, sizeof(air780_clock_str),
               "%02d/%02d/%02d,%02d:%02d:%02d%c%d",
               y, mo, d, h, mi, s, sign, tz);

      air780_clock.year = (uint8_t)y;
      air780_clock.month = (uint8_t)mo;
      air780_clock.day = (uint8_t)d;
      air780_clock.hour = (uint8_t)h;
      air780_clock.minute = (uint8_t)mi;
      air780_clock.second = (uint8_t)s;
      air780_clock.tz_quarter = (sign == '-') ? (int8_t)(-tz) : (int8_t)tz;
      air780_clock.valid = 1U;
      USART3_CLR_Buf();
      return Success;
    }
    Time_Cont = 0;
  }

  USART3_CLR_Buf();
  return Failure;
}

static void Sys_Soft_Reset(void)
{
  SCB->AIRCR = 0x05FA0000U | (uint32_t)0x04U;
}

void errorLog(int num)
{
  (void)num;

  while (1)
  {
    if (sendCommand("AT\r\n", "OK\r\n", 100, 10) == Success)
    {
      Sys_Soft_Reset();
    }
    delay_ms(200);
  }
}

unsigned int sendCommand(char *Command, char *Response, unsigned long Timeout, unsigned char Retry)
{
  unsigned char n;
  uint16_t len = (uint16_t)strlen(Command);

  USART3_CLR_Buf();
  for (n = 0; n < Retry; n++)
  {
    USART3_SendBytes((const uint8_t *)Command, len);

    Time_Cont = 0;
    while (Time_Cont < Timeout)
    {
      delay_ms(100);
      Time_Cont += 100;
      if (strstr((const char *)USART3_RX_BUF, (const char *)Response) != NULL)
      {
        USART3_CLR_Buf();
        return Success;
      }
    }
    Time_Cont = 0;
  }
  USART3_CLR_Buf();
  return Failure;
}

unsigned int sendCommandReceive2Keyword(char *Command, char *Response, char *Response2,
                                        unsigned long Timeout, unsigned char Retry)
{
  unsigned char n;
  uint16_t len = (uint16_t)strlen(Command);

  USART3_CLR_Buf();
  for (n = 0; n < Retry; n++)
  {
    USART3_SendBytes((const uint8_t *)Command, len);

    Time_Cont = 0;
    while (Time_Cont < Timeout)
    {
      delay_ms(100);
      Time_Cont += 100;
      if (strstr((const char *)USART3_RX_BUF, (const char *)Response) != NULL
          && strstr((const char *)USART3_RX_BUF, (const char *)Response2) != NULL)
      {
        USART3_CLR_Buf();
        return Success;
      }
    }
    Time_Cont = 0;
  }
  USART3_CLR_Buf();
  return Failure;
}
