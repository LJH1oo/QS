#include "usart4.h"
#include "delay.h"



/*���շ����ǶԵ�Ƭ������*/
uint8_t Serial4_TxPacket[2];			  	//���巢�����ݰ����飬���ݰ���ʽ��FF 01 02 FE
/* 访问前导: AA 00 A9 AB A8 */
static const uint8_t Serial4_MassPreamble[] = {0xAA, 0x00, 0xA9, 0xAB, 0xA8};
/* 持续发送质量数据: A4 00 A5 A3 A2 */
static const uint8_t Serial4_MassReqStream[] = {0xA4, 0x00, 0xA5, 0xA3, 0xA2};
/* 质量变化时才发送: A4 00 A3 A5 A2 */
static const uint8_t Serial4_MassReqChange[] = {0xA4, 0x00, 0xA3, 0xA5, 0xA2};

volatile uint8_t Serial4_RxHexPacket[SERIAL4_RX_PKT_LEN];			  //�������Hex���ݰ�����   
volatile uint8_t Serial4_RxFlag;					      //����������ݰ���־λ
char    Serial4_RxcharPacket[100];    //��������ı����ݰ�����
unsigned char renshu;

static uint8_t Serial4_RxState = 0U;
static uint8_t Serial4_pRxPacket = 0U;

/**
  * ��    �������ڳ�ʼ��
  * ��    ������
  * �� �� ֵ����
  */
void Serial4_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	USART_InitTypeDef USART_InitStructure;
	NVIC_InitTypeDef NVIC_InitStructure;
	
	
	// ʹ��GPIO��USARTʱ��
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC,ENABLE); 
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_UART4,ENABLE);
	
	
	// ����PC10��PC11Ϊ���ù���
	GPIO_PinAFConfig(GPIOC, GPIO_PinSource10, GPIO_AF_UART4);
  GPIO_PinAFConfig(GPIOC, GPIO_PinSource11, GPIO_AF_UART4);
	
	//USART1�˿�����
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10 | GPIO_Pin_11; //GPIOC10��GPIOC11
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;//���ù���
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;	//�ٶ�50MHz
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP; //���츴�����
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP; //����
	GPIO_Init(GPIOC,&GPIO_InitStructure); //��ʼ��PC10��PC11

  //USART4 ��ʼ������
	USART_InitStructure.USART_BaudRate = 9600;//����������
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;//�ֳ�Ϊ8λ���ݸ�ʽ
	USART_InitStructure.USART_StopBits = USART_StopBits_1;//һ��ֹͣλ
	USART_InitStructure.USART_Parity = USART_Parity_No;//����żУ��λ
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;//��Ӳ������������
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;	//�շ�ģʽ
  USART_Init(UART4, &USART_InitStructure); //��ʼ������4
	
	
	USART_ITConfig(UART4, USART_IT_RXNE, ENABLE);//��������ж�

	//Usart4 NVIC ����
  NVIC_InitStructure.NVIC_IRQChannel = UART4_IRQn;//����4�ж�ͨ��
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=2;//��ռ���ȼ�1
	NVIC_InitStructure.NVIC_IRQChannelSubPriority =1;		//�����ȼ�1
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;			//IRQͨ��ʹ��
	NVIC_Init(&NVIC_InitStructure);	//����ָ���Ĳ�����ʼ��VIC�Ĵ���
	

	/*USARTʹ��*/
  USART_Cmd(UART4, ENABLE);

	while (USART_GetFlagStatus(UART4, USART_FLAG_RXNE) != RESET)
	{
		(void)USART_ReceiveData(UART4);
	}  //ʹ�ܴ���4
}

/**
  * ��    �������ڷ���һ���ֽ�
  * ��    ����Byte Ҫ���͵�һ���ֽ�
  * �� �� ֵ����
  */
void Serial4_SendByte(uint8_t Byte)
{
	while (USART_GetFlagStatus(UART4, USART_FLAG_TXE) == RESET);	//�ȴ��������
	USART_SendData(UART4, Byte);		//���ֽ�����д�����ݼĴ�����д���USART�Զ�����ʱ����
	/*�´�д�����ݼĴ������Զ����������ɱ�־λ���ʴ�ѭ�������������־λ*/
}

/**
  * ��    �������ڷ���һ������
  * ��    ����Array Ҫ����������׵�ַ
  * ��    ����Length Ҫ��������ĳ���
  * �� �� ֵ����
	* ע������������ʱ����Ҫ��ʱһ��ʱ�䣬������һ�����ݻᱻ����
  */
void Serial4_SendArray(uint8_t *Array, uint16_t Length)
{
	uint16_t i;
	for (i = 0; i < Length; i ++)		//��������
	{
		Serial4_SendByte(Array[i]);		//���ε���Serial_SendByte����ÿ���ֽ�����
	}
}

/**
  * ��    �������ڷ���һ���ַ���
  * ��    ����String Ҫ�����ַ������׵�ַ
  * �� �� ֵ����
  */
void Serial4_SendString(char *String)
{
	uint8_t i;
	for (i = 0; String[i] != '\0'; i ++)//�����ַ����飨�ַ������������ַ���������־λ��ֹͣ
	{
		Serial4_SendByte(String[i]);		//���ε���Serial_SendByte����ÿ���ֽ�����
		delay_ms(1);
	}
}

/**
  * ��    �����η��������ڲ�ʹ�ã�
  * �� �� ֵ������ֵ����X��Y�η�
  */
uint32_t Serial4_Pow(uint32_t X, uint32_t Y)
{
	uint32_t Result = 1;	//���ý����ֵΪ1
	while (Y --)			//ִ��Y��
	{
		Result *= X;		//��X�۳˵����
	}
	return Result;
}

/**
  * ��    �������ڷ�������
  * ��    ����Number Ҫ���͵����֣���Χ��0~4294967295
  * ��    ����Length Ҫ�������ֵĳ��ȣ���Χ��0~10
  * �� �� ֵ����
  */
void Serial4_SendNumber(uint32_t Number, uint8_t Length)
{
	uint8_t i;
	for (i = 0; i < Length; i ++)		//�������ֳ��ȱ������ֵ�ÿһλ
	{
		Serial4_SendByte(Number / Serial4_Pow(10, Length - i - 1) % 10 + '0');	//���ε���Serial4_SendByte����ÿλ����
		delay_ms(1);
	}
}

/**
  * ��    ����ʹ��printf��Ҫ�ض���ĵײ㺯��
  * ��    ��������ԭʼ��ʽ���ɣ�����䶯
  * �� �� ֵ������ԭʼ��ʽ���ɣ�����䶯
  */
int fputc4(int ch, FILE *f)
{
	Serial4_SendByte(ch);			//��printf�ĵײ��ض����Լ��ķ����ֽں���
	return ch;
}

/**
  * ��    �����Լ���װ��prinf����
  * ��    ����format ��ʽ���ַ���
  * ��    ����... �ɱ�Ĳ����б�
  * �� �� ֵ����
  */
void Serial4_Printf(char *format, ...)
{
	char String[100];				//�����ַ�����
	va_list arg;					//����ɱ�����б��������͵ı���arg
	va_start(arg, format);			//��format��ʼ�����ղ����б���arg����
	vsprintf(String, format, arg);	//ʹ��vsprintf��ӡ��ʽ���ַ����Ͳ����б����ַ�������
	va_end(arg);					//��������arg
	Serial4_SendString(String);		//���ڷ����ַ����飨�ַ�����
}

/**
  * ��    �������ڷ������ݰ�
  * ��    ������
  * �� �� ֵ����
  * ˵    �������ô˺�����Serial_TxPacket��������ݽ����ϰ�ͷ��FF����β��FE������Ϊ���ݰ����ͳ�ȥ
  */
void Serial4_SendPacket(void)
{
	Serial4_SendByte(0xFF);
	Serial4_SendArray(Serial4_TxPacket, 2);
	Serial4_SendByte(0xFE);
}

void Serial4_ResetRx(void)
{
	Serial4_RxState = 0U;
	Serial4_pRxPacket = 0U;
	Serial4_RxFlag = 0U;

	while (USART_GetFlagStatus(UART4, USART_FLAG_RXNE) != RESET)
	{
		(void)USART_ReceiveData(UART4);
	}
	if (USART_GetFlagStatus(UART4, USART_FLAG_ORE) != RESET)
	{
		(void)USART_ReceiveData(UART4);
	}
}

static void Serial4_SendMassCmd(const uint8_t *cmd)
{
	uint16_t i;

	for (i = 0U; i < 5U; i++)
	{
		Serial4_SendByte(cmd[i]);
	}
	while (USART_GetFlagStatus(UART4, USART_FLAG_TC) == RESET);
}

void Serial4_SendMassZeroCal(void)
{
	Serial4_SendMassCmd(Serial4_MassPreamble);
}

void Serial4_SendMassRequestStream(void)
{
	Serial4_SendMassCmd(Serial4_MassReqStream);
}

void Serial4_SendMassRequestChange(void)
{
	Serial4_SendMassCmd(Serial4_MassReqChange);
}

void Serial4_SendMassRequest(void)
{
	Serial4_SendMassRequestStream();
}

uint8_t Serial4_IsValidMassPacket(void)
{
	/* 示例: AA A4 00 00 00 00 08 00 AC FF */
	if ((Serial4_RxHexPacket[0] == 0xAA)
	    && (Serial4_RxHexPacket[1] == 0xA4)
	    && (Serial4_RxHexPacket[2] == 0x00)
	    && (Serial4_RxHexPacket[3] == 0x00))
	{
		return 1U;
	}
	return 0U;
}

/**
  * ��    ������ȡ���ڽ������ݰ���־λ
  * ��    ������
  * �� �� ֵ�����ڽ������ݰ���־λ����Χ��0~1�����յ����ݰ��󣬱�־λ��1����ȡ���־λ�Զ�����
  */
uint32_t Serial4_CalcMassGram(void)
{
	return ((uint32_t)Serial4_RxHexPacket[4] << 16)
	     | ((uint32_t)Serial4_RxHexPacket[5] << 8)
	     |  (uint32_t)Serial4_RxHexPacket[6];
}

uint8_t Serial4_GetRxFlag(void)
{
	if (Serial4_RxFlag == 1)			//�����־λΪ1
	{
		Serial4_RxFlag = 0;
		return 1;					//�򷵻�1�����Զ������־λ
	}
	return 0;						//�����־λΪ0���򷵻�0
}

/**
  * ��    ����USART4�жϺ���
  * ˵    �����˺������ڵ�����Ƭ������Hex���ݰ�
  * ��    ʽ����FF��ͷ��Fe��β������Ϊ����8�ֽ����� 
  * ע������˺���Ϊ�жϺ�����������ã��жϴ������Զ�ִ��
  *           ������ΪԤ����ָ�����ƣ����Դ������ļ�����
  *           ��ȷ����������ȷ���������κβ��죬�����жϺ��������ܽ���
	*           ʹ��״̬����˼·�����δ������ݰ��Ĳ�ͬ����
  */
void UART4_IRQHandler(void)
{
			//�����ʾ��ǰ״̬��״̬�ľ�̬����
		//�����ʾ��ǰ��������λ�õľ�̬����
	if ((USART_GetITStatus(UART4, USART_IT_RXNE) != RESET)
	    || (USART_GetFlagStatus(UART4, USART_FLAG_ORE) != RESET))		//�ж��Ƿ���USART4�Ľ����¼��������ж�
	{
		uint8_t RxData = (uint8_t)USART_ReceiveData(UART4);				//��ȡ���ݼĴ���������ڽ��յ����ݱ���
		/*��ǰ״̬Ϊ0���������ݰ���ͷ*/
		if (Serial4_RxState == 0U)
		{
			if (RxData == 0xAA)			//�������ȷʵ�ǰ�ͷ
			{
				Serial4_RxState = 1U;			//����һ��״̬
				Serial4_pRxPacket = 0U;
				Serial4_RxHexPacket[Serial4_pRxPacket] = RxData;			//���ݰ���λ�ù���
			}
		}
		/*��ǰ״̬Ϊ1���������ݰ�����*/
		else if (Serial4_RxState == 1U)
		{
			Serial4_pRxPacket++;
			Serial4_RxHexPacket[Serial4_pRxPacket] = RxData;
			if (Serial4_pRxPacket >= (SERIAL4_RX_PKT_LEN - 1U))			//����չ�4������
			{
				Serial4_RxState = 0U;
				Serial4_RxFlag = 1U;			//����һ��״̬
			}
		}
		/*��ǰ״̬Ϊ2���������ݰ���β*/
		
		USART_ClearITPendingBit(UART4, USART_IT_RXNE);		//�����־λ
	}
}

