#include "stm32f4xx.h"
#include "delay.h"
#include "usart.h"
#include "usart2.h"
#include "dht11.h"
#include "adc.h"
#include "string.h"
#include "servo.h"
#include "Timer.h"
#include "IO.h"
static const uint8_t Serial1_SuccessPkt[SERIAL1_SUCCESS_LEN] = {
	0xEF, 0xAA, 0x00, 0x00, 0x00, 0x00, 0x04, 0x12, 0x00, 0x00, 0x05, 0x1B
};

static float servo_angle = 0;

int main(void)
{
	SystemInit();
	SystemCoreClockUpdate();
	delay_init(SystemCoreClock / 1000000);
	uart2_init();
	uart_init();
	DHT22_init();
	ADC_PA01_Init();
	Servo_Init();
	IO_Init();
	Servo_SetAngle(90);
	while (1)
	{

	
		if (Serial_GetRxFlag() == 1)
		{
			if (Serial1_RxPktLen == SERIAL1_SUCCESS_LEN &&
			    memcmp(Serial1_RxHexPacket, Serial1_SuccessPkt, SERIAL1_SUCCESS_LEN) == 0)
			{
					Servo_SetAngle(0);
			}
		}

		static uint16_t dht_tick = 0;
		if (++dht_tick >= 2000)
		{
			dht_tick = 0;
			DHT22_SendUart2();
		}
		delay_ms(1);
	}
}
