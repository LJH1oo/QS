#include "dht11.h"
#include "usart2.h"
#include "adc.h"
#include "string.h"

#define DHT22_MODBUS_ADDR       0x01
#define DHT22_MODBUS_FUNC       0x46
/* 有人云 40001 = 保持寄存器起始地址 0x0000（非 0x0001） */
#define DHT22_MODBUS_REG_ADDR   0x0000
#define DHT22_MODBUS_REG_LEN    0x0005
#define DHT22_MODBUS_DATA_LEN   0x0A

void DHT22_Mode(uint8_t mode)
{
	GPIO_InitTypeDef gpio;

	gpio.GPIO_Pin = DHT22_GPIO_PIN;
	gpio.GPIO_Speed = GPIO_Speed_50MHz;

	if (mode == DHT22_OUT)
	{
		gpio.GPIO_Mode = GPIO_Mode_OUT;
		gpio.GPIO_OType = GPIO_OType_PP;
		gpio.GPIO_PuPd = GPIO_PuPd_NOPULL;
	}
	else
	{
		gpio.GPIO_Mode = GPIO_Mode_IN;
		gpio.GPIO_PuPd = GPIO_PuPd_UP;
	}

	GPIO_Init(DHT22_GPIO_PORT, &gpio);
}

void DHT22_Rst(void)
{
	DHT22_Mode(DHT22_OUT);
	DHT22_Low;
	delay_ms(20);
	DHT22_High;
	delay_us(30);
}

uint8_t DHT22_Check(void)
{
	uint8_t retry = 0;

	DHT22_Mode(DHT22_IN);

	while (GPIO_ReadInputDataBit(DHT22_GPIO_PORT, DHT22_GPIO_PIN) && retry < 200)
	{
		retry++;
		delay_us(1);
	}
	if (retry >= 200)
	{
		return 1;
	}

	retry = 0;
	while (!GPIO_ReadInputDataBit(DHT22_GPIO_PORT, DHT22_GPIO_PIN) && retry < 200)
	{
		retry++;
		delay_us(1);
	}
	if (retry >= 200)
	{
		return 1;
	}

	return 0;
}

uint8_t DHT22_Read_Bit(void)
{
	uint8_t retry = 0;

	while (GPIO_ReadInputDataBit(DHT22_GPIO_PORT, DHT22_GPIO_PIN) && retry < 100)
	{
		retry++;
		delay_us(1);
	}

	retry = 0;
	while (!GPIO_ReadInputDataBit(DHT22_GPIO_PORT, DHT22_GPIO_PIN) && retry < 100)
	{
		retry++;
		delay_us(1);
	}

	delay_us(40);
	if (GPIO_ReadInputDataBit(DHT22_GPIO_PORT, DHT22_GPIO_PIN))
	{
		return 1;
	}

	return 0;
}

uint8_t DHT22_Read_Byte(void)
{
	uint8_t i;
	uint8_t dat = 0;

	for (i = 0; i < 8; i++)
	{
		dat <<= 1;
		dat |= DHT22_Read_Bit();
	}

	return dat;
}

uint8_t DHT22_Read_Data(uint16_t *temp, uint16_t *humi)
{
	uint8_t buf[5];
	uint8_t i;

	__disable_irq();

	DHT22_Rst();
	if (DHT22_Check() == 0)
	{
		for (i = 0; i < 5; i++)
		{
			buf[i] = DHT22_Read_Byte();
		}

		__enable_irq();

		if ((uint8_t)(buf[0] + buf[1] + buf[2] + buf[3]) == buf[4])
		{
			*humi = ((uint16_t)buf[0] << 8) | buf[1];
			*temp = ((uint16_t)buf[2] << 8) | buf[3];
			return 0;
		}
	}
	else
	{
		__enable_irq();
	}

	return 1;
}

void DHT22_init(void)
{
	RCC_AHB1PeriphClockCmd(DHT22_GPIO_CLK, ENABLE);
	DHT22_Mode(DHT22_OUT);
	DHT22_High;
}

static uint16_t Modbus_CRC16(uint8_t *buf, uint16_t len)
{
	uint16_t crc = 0xFFFF;
	uint16_t i;
	uint8_t j;

	for (i = 0; i < len; i++)
	{
		crc ^= buf[i];
		for (j = 0; j < 8; j++)
		{
			if (crc & 0x0001)
			{
				crc = (crc >> 1) ^ 0xA001;
			}
			else
			{
				crc >>= 1;
			}
		}
	}

	return crc;
}

void DHT22_SendUart2(void)
{
	uint8_t frame[19];
	uint16_t temp = 0;
	uint16_t humi = 0;
	uint16_t water;
	uint16_t smoke;
	uint16_t crc;

	if (DHT22_Read_Data(&temp, &humi) != 0)
	{
		temp = 0;
		humi = 0;
	}
	else
	{
		temp /= 10;
		humi /= 10;
	}
	water = ADC_GetWaterPercent_PA0();
	smoke = ADC_GetSmokePercent_PA1();

	frame[0]  = DHT22_MODBUS_ADDR;
	frame[1]  = DHT22_MODBUS_FUNC;
	frame[2]  = (uint8_t)(DHT22_MODBUS_REG_ADDR >> 8);
	frame[3]  = (uint8_t)(DHT22_MODBUS_REG_ADDR & 0xFF);
	frame[4]  = (uint8_t)(DHT22_MODBUS_REG_LEN >> 8);
	frame[5]  = (uint8_t)(DHT22_MODBUS_REG_LEN & 0xFF);
	frame[6]  = DHT22_MODBUS_DATA_LEN;
	frame[7]  = (uint8_t)(temp >> 8);
	frame[8]  = (uint8_t)(temp & 0xFF);
	frame[9]  = (uint8_t)(humi >> 8);
	frame[10] = (uint8_t)(humi & 0xFF);
	frame[11] = (uint8_t)(smoke >> 8);
	frame[12] = (uint8_t)(smoke & 0xFF);
	frame[13] = (uint8_t)(water >> 8);
	frame[14] = (uint8_t)(water & 0xFF);

	/* 新增: 数字30 = 0x001E */
	frame[15] = 0x00;
	frame[16] = 0x1E;

	/* CRC校验: 覆盖 frame[0]~frame[16] 共17字节 */
	crc = Modbus_CRC16(frame, 17);
	frame[17] = (uint8_t)(crc & 0xFF);
	frame[18] = (uint8_t)(crc >> 8);

	Serial2_SendArray(frame, 19);
}