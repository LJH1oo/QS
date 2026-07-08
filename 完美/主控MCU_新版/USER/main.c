#include "stm32f4xx.h"
#include "MFRC522.h"
#include "delay.h"
#include "usart.h"
#include "usart2.h"
#include "usart3.h"
#include "usart4.h"
#include "Air780.h"
#include <string.h>

#define NFC_UID_LEN           4U
#define NFC_POLL_MS             10U
#define NFC_ABSENT_ARM_MS       500UL
#define NFC_NO_CARD_LOOP_MS     50U
#define MASS_BASE_GRAM          50U
#define MASS_REQ_INTERVAL_MS    400UL
#define MASS_REQ_BOOT_DELAY_MS  100UL
#define MASS_ZERO_CAL_DELAY_MS  500UL
#define MASS_WARMUP_SKIP        2U

static unsigned char buf[6];
static unsigned char status;

static const uint8_t NFC_TARGET_UID[NFC_UID_LEN] = {0x8B, 0x3F, 0x0F, 0x07};

static uint8_t nfc_active = 0U;
static uint8_t nfc_can_start = 1U;
static unsigned long nfc_absent_ms = 0U;
static uint8_t mass_collect_active = 0U;
static uint8_t mass_has_reading = 0U;
static uint8_t mass_warmup_left = 0U;
static uint32_t mass_last_gram = 0U;
static unsigned long mass_req_acc_ms = 0U;
static uint8_t op_purpose = 0U;    /* 0x01=教学 0x02=实验 */
static uint8_t op_chemical = 0U;   /* 0x05=硫磺 0x06=过氧化氢 */

/* 串口1固定帧(16字节): t0.txt="张三"(GBK) + FF FF FF */
static const uint8_t NFC_T0_FRAME[] = {
  0x74, 0x30, 0x2E, 0x74, 0x78, 0x74, 0x3D, 0x22,
  0xD5, 0xC5, 0xC8, 0xFD,
  0x22,
  0xFF, 0xFF, 0xFF
};

static uint8_t nfc_uid_match(const uint8_t *uid)
{
  uint8_t rev[NFC_UID_LEN];

  if (memcmp(uid, NFC_TARGET_UID, NFC_UID_LEN) == 0)
  {
    return 1U;
  }

  rev[0] = uid[3];
  rev[1] = uid[2];
  rev[2] = uid[1];
  rev[3] = uid[0];
  if (memcmp(rev, NFC_TARGET_UID, NFC_UID_LEN) == 0)
  {
    return 1U;
  }
  return 0U;
}

static void nfc_send_t0(void)
{
  Serial_SendArray((uint8_t *)NFC_T0_FRAME, (uint16_t)sizeof(NFC_T0_FRAME));
}

static void nfc_service_send(void)
{
  if (nfc_active != 0U)
  {
    nfc_send_t0();
  }
}

static void nfc_on_no_card_field(void)
{
  nfc_active = 0U;

  nfc_absent_ms += NFC_NO_CARD_LOOP_MS;
  if (nfc_absent_ms >= NFC_ABSENT_ARM_MS)
  {
    nfc_can_start = 1U;
    nfc_absent_ms = 0U;
  }
}

static void nfc_on_target_match(void)
{
  nfc_absent_ms = 0U;

  if (nfc_can_start != 0U)
  {
    nfc_active = 1U;
    nfc_can_start = 0U;
  }

  (void)MFRC522_SelectTag(buf);
  (void)MFRC522_Halt();
  delay_ms(2);
}

static void MFRC(void)
{
  status = MFRC522_Request(PICC_REQALL, buf);
  if (status != MI_OK)
  {
    nfc_on_no_card_field();
    MFRC522_Reset();
    MFRC522_AntennaOff();
    MFRC522_AntennaOn();
    delay_ms(NFC_POLL_MS);
    nfc_service_send();
    return;
  }

  status = MFRC522_Anticoll(buf);
  if (status != MI_OK)
  {
    status = MFRC522_Anticoll(buf);
  }
  if (status != MI_OK)
  {
    delay_ms(NFC_POLL_MS);
    return;
  }

  if (!nfc_uid_match(buf))
  {
    nfc_active = 0U;
    (void)MFRC522_Halt();
    delay_ms(NFC_POLL_MS);
    return;
  }

  nfc_on_target_match();
  nfc_service_send();
  delay_ms(NFC_POLL_MS);
}

static void op_session_reset(void)
{
  op_purpose = 0U;
  op_chemical = 0U;
}

static void op_record_cmd(uint8_t cmd)
{
  if (cmd == 0x01U)
  {
    op_session_reset();
    op_purpose = 0x01U;
  }
  else if (cmd == 0x02U)
  {
    op_session_reset();
    op_purpose = 0x02U;
  }
  else if (cmd == 0x05U)
  {
    op_chemical = 0x05U;
  }
  else if (cmd == 0x06U)
  {
    op_chemical = 0x06U;
  }
}

static void mass_collect_start(void)
{
  mass_collect_active = 1U;
  mass_has_reading = 0U;
  mass_warmup_left = MASS_WARMUP_SKIP;
  mass_last_gram = 0U;
  mass_req_acc_ms = 0U;

  Serial4_ResetRx();
  delay_ms(MASS_REQ_BOOT_DELAY_MS);
  /* 03 开始时零点校准一次，等待模块处理后再启动持续访问 */
  Serial4_SendMassZeroCal();
  delay_ms(MASS_ZERO_CAL_DELAY_MS);
  Serial4_SendMassRequestStream();
}

static void mass_collect_service(void)
{
  if (mass_collect_active == 0U)
  {
    mass_req_acc_ms = 0U;
    return;
  }

  mass_req_acc_ms += NFC_NO_CARD_LOOP_MS;
  if (mass_req_acc_ms >= MASS_REQ_INTERVAL_MS)
  {
    mass_req_acc_ms = 0U;
    /* 轮询只发访问指令，不再重复发零点校准 */
    Serial4_SendMassRequestStream();
  }
}

static uint32_t mass_collect_finish(void)
{
  uint32_t result = 0U;

  if (mass_has_reading != 0U)
  {
    if (mass_last_gram < MASS_BASE_GRAM)
    {
      result = MASS_BASE_GRAM - mass_last_gram;
    }
  }

  mass_collect_active = 0U;
  mass_has_reading = 0U;
  mass_warmup_left = 0U;
  mass_last_gram = 0U;
  mass_req_acc_ms = 0U;
  return result;
}

static void mass_on_rx(void)
{
  uint32_t gram;

  if (mass_collect_active == 0U)
  {
    return;
  }

  if (Serial4_IsValidMassPacket() == 0U)
  {
    return;
  }

  gram = Serial4_CalcMassGram();
  if (mass_warmup_left > 0U)
  {
    mass_warmup_left--;
    return;
  }

  mass_last_gram = gram;
  mass_has_reading = 1U;
  Serial_SendT3Mass(gram);
}

static void process_cmd_packet(uint8_t cmd)
{
  op_record_cmd(cmd);

  if (cmd == 0x01U)
  {
    (void)Air780_SendTimeSms2();
  }
  else if (cmd == 0x02U)
  {
    (void)Air780_SendTimeSms2();
  }
  else if (cmd == 0x03U)
  {
    mass_collect_start();
    Serial2_SendArray((uint8_t *)"\x55\x03\xFF", 3);
  }
  else if (cmd == 0x04U)
  {
    uint8_t had_reading = mass_has_reading;
    uint32_t use_gram = mass_collect_finish();

    Serial2_SendArray((uint8_t *)"\x55\x04\xFF", 3);
    if (had_reading != 0U)
    {
      (void)Air780_SendTimeSms2WithMass(use_gram, op_purpose, op_chemical);
    }
    op_session_reset();
  }
}

static void serial1_drain_rx(void)
{
  while (Serial1_GetRxFlag() == 1U)
  {
    process_cmd_packet(Serial1_RxHexPacket[1]);
  }
}

static void serial2_drain_cmd_rx(void)
{
  while (Serial2_GetCmdRxFlag() == 1U)
  {
    process_cmd_packet(Serial2_CmdPacket[1]);
  }
}

int main(void)
{
  SystemInit();
  delay_init(168);
  System_Init();
  uart_init();
  uart2_init();
  Serial3_Init();
  Serial4_Init();

  MFRC522_Init();
  MFRC522_Reset();
  MFRC522_AntennaOn();
  delay_ms(50);

  initair780();
  delay_ms(200);

  Serial4_ResetRx();

  while (1)
  {
    serial1_drain_rx();
    serial2_drain_cmd_rx();

    mass_collect_service();

    if (Serial4_GetRxFlag() == 1U)
    {
      mass_on_rx();
    }

    MFRC();
  }
}
