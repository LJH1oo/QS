#include "usart5.h" 



///*���շ����ǶԵ�Ƭ������*/
uint8_t Serial5_TxPacket[2];			  	//���巢�����ݰ����飬���ݰ���ʽ��FF 01 02 FE
uint8_t Serial5_RxHexPacket[2];			  //�������Hex���ݰ�����   
uint8_t Serial5_RxFlag;					      //����������ݰ���־λ
char    Serial5_RxcharPacket[100];    //��������ı����ݰ�����
//unsigned char renshu;
#define RX_BUFFER_SIZE 1024
char rx_buffer[RX_BUFFER_SIZE];
volatile uint16_t rx_index = 0;
/**
  * ��    �������ڳ�ʼ��
  * ��    ������
  * �� �� ֵ����
  */
void Serial5_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	USART_InitTypeDef USART_InitStructure;
	NVIC_InitTypeDef NVIC_InitStructure;
	
	
	// ʹ��GPIO��USARTʱ��
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOD,ENABLE);	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_UART5,ENABLE);
	
	
	// ����PC10��PC11Ϊ���ù���
	GPIO_PinAFConfig(GPIOD, GPIO_PinSource2, GPIO_AF_UART5);
 // GPIO_PinAFConfig(GPIOC, GPIO_PinSource11, GPIO_AF_UART4);
	
	//USART1�˿�����
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2 ; //GPIOC10��GPIOC11
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;//���ù���
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;	//�ٶ�50MHz
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP; //���츴�����
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP; //����
	GPIO_Init(GPIOD,&GPIO_InitStructure); //��ʼ��PC10��PC11

  //USART4 ��ʼ������
	USART_InitStructure.USART_BaudRate = 115200;//����������
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;//�ֳ�Ϊ8λ���ݸ�ʽ
	USART_InitStructure.USART_StopBits = USART_StopBits_1;//һ��ֹͣλ
	USART_InitStructure.USART_Parity = USART_Parity_No;//����żУ��λ
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;//��Ӳ������������
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;	//�շ�ģʽ
  USART_Init(UART5, &USART_InitStructure); //��ʼ������4
	
	
	USART_ITConfig(UART5, USART_IT_RXNE, ENABLE);//��������ж�

	//Usart4 NVIC ����
  NVIC_InitStructure.NVIC_IRQChannel = UART5_IRQn;//����4�ж�ͨ��
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=2;//��ռ���ȼ�1
	NVIC_InitStructure.NVIC_IRQChannelSubPriority =1;		//�����ȼ�1
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;			//IRQͨ��ʹ��
	NVIC_Init(&NVIC_InitStructure);	//����ָ���Ĳ�����ʼ��VIC�Ĵ���
	

	/*USARTʹ��*/
  USART_Cmd(UART5, ENABLE);  //ʹ�ܴ���4
}

/**
  * ��    �������ڷ���һ���ֽ�
  * ��    ����Byte Ҫ���͵�һ���ֽ�
  * �� �� ֵ����
  */
void Serial5_SendByte(uint8_t Byte)
{
	while (USART_GetFlagStatus(UART5, USART_FLAG_TXE) == RESET);	//�ȴ��������
	USART_SendData(UART5, Byte);		//���ֽ�����д�����ݼĴ�����д���USART�Զ�����ʱ����
	/*�´�д�����ݼĴ������Զ����������ɱ�־λ���ʴ�ѭ�������������־λ*/
}

/**
  * ��    �������ڷ���һ������
  * ��    ����Array Ҫ����������׵�ַ
  * ��    ����Length Ҫ��������ĳ���
  * �� �� ֵ����
	* ע������������ʱ����Ҫ��ʱһ��ʱ�䣬������һ�����ݻᱻ����
  */
void Serial5_SendArray(uint8_t *Array, uint16_t Length)
{
	uint16_t i;
	for (i = 0; i < Length; i ++)		//��������
	{
		Serial5_SendByte(Array[i]);		//���ε���Serial_SendByte����ÿ���ֽ�����
	}
}

/**
  * ��    �������ڷ���һ���ַ���
  * ��    ����String Ҫ�����ַ������׵�ַ
  * �� �� ֵ����
  */
void Serial5_SendString(char *String)
{
	uint8_t i;
	for (i = 0; String[i] != '\0'; i ++)//�����ַ����飨�ַ������������ַ���������־λ��ֹͣ
	{
		Serial5_SendByte(String[i]);		//���ε���Serial_SendByte����ÿ���ֽ�����
		delay_ms(1);
	}
}

/**
  * ��    �����η��������ڲ�ʹ�ã�
  * �� �� ֵ������ֵ����X��Y�η�
  */
uint32_t Serial5_Pow(uint32_t X, uint32_t Y)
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
void Serial5_SendNumber(uint32_t Number, uint8_t Length)
{
	uint8_t i;
	for (i = 0; i < Length; i ++)		//�������ֳ��ȱ������ֵ�ÿһλ
	{
		Serial5_SendByte(Number / Serial5_Pow(10, Length - i - 1) % 10 + '0');	//���ε���Serial4_SendByte����ÿλ����
		delay_ms(1);
	}
}

/**
  * ��    ����ʹ��printf��Ҫ�ض���ĵײ㺯��
  * ��    ��������ԭʼ��ʽ���ɣ�����䶯
  * �� �� ֵ������ԭʼ��ʽ���ɣ�����䶯
  */
int fputc5(int ch, FILE *f)
{
	Serial5_SendByte(ch);			//��printf�ĵײ��ض����Լ��ķ����ֽں���
	return ch;
}

/**
  * ��    �����Լ���װ��prinf����
  * ��    ����format ��ʽ���ַ���
  * ��    ����... �ɱ�Ĳ����б�
  * �� �� ֵ����
  */
void Serial5_Printf(char *format, ...)
{
	char String[100];				//�����ַ�����
	va_list arg;					//����ɱ�����б��������͵ı���arg
	va_start(arg, format);			//��format��ʼ�����ղ����б���arg����
	vsprintf(String, format, arg);	//ʹ��vsprintf��ӡ��ʽ���ַ����Ͳ����б����ַ�������
	va_end(arg);					//��������arg
	Serial5_SendString(String);		//���ڷ����ַ����飨�ַ�����
}

/**
  * ��    �������ڷ������ݰ�
  * ��    ������
  * �� �� ֵ����
  * ˵    �������ô˺�����Serial_TxPacket��������ݽ����ϰ�ͷ��FF����β��FE������Ϊ���ݰ����ͳ�ȥ
  */
void Serial5_SendPacket(void)
{
	Serial5_SendByte(0xFF);
	Serial5_SendArray(Serial5_TxPacket, 2);
	Serial5_SendByte(0xFE);

}

/**
  * ��    ������ȡ���ڽ������ݰ���־λ
  * ��    ������
  * �� �� ֵ�����ڽ������ݰ���־λ����Χ��0~1�����յ����ݰ��󣬱�־λ��1����ȡ���־λ�Զ�����
  */
uint8_t Serial5_GetRxFlag(void)
{
	if (Serial5_RxFlag == 1)			//�����־λΪ1
	{
		Serial5_RxFlag = 0;
		return 1;					//�򷵻�1�����Զ������־λ
	}
	return 0;						//�����־λΪ0���򷵻�0
}


void Recieve5_Date(void)
{
	if(rx_buffer[0] == 'A')  //Խ��
		Beep = 0;
	else
		Beep = 1;	
	if(rx_buffer[0] == 'B') //ճ��
		Supple_light = 1;
	else
		Supple_light = 0;
	if(rx_buffer[0] == 'F') //������PE2������������ů��ƿ����ѽ��ã�
		;
	else
		;	
}


/*˵  �����˺����õ�����Ƭ�������ı����ݰ�
 *��  ʽ���ڵ��Զ˷���ʱ��@��ͷ��Enter��β�����Ȳ�����100���ַ�
 *
 */
void UART5_IRQHandler(void)
{	
	if (USART_GetITStatus(UART5, USART_IT_RXNE) == SET)	//�ж��Ƿ���USART5�Ľ����¼��������ж�
	{
			char data = USART_ReceiveData(UART5);
			if (rx_index < RX_BUFFER_SIZE - 1) 
			{
				  rx_buffer[rx_index] = data;
					rx_index++;
			}
			if (data == '\n') // ��黻�з�
			{ 	
					rx_buffer[rx_index] = '\0'; // �����ַ���������
					Recieve5_Date();
					rx_index = 0; // ��������
			}
			USART_ClearITPendingBit(UART5, USART_IT_RXNE);		//�����־λ
	}
}
