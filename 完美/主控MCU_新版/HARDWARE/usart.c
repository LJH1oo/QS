#include "usart.h"
#include "stdio.h"                  // Device header
//NFC
uint8_t Serial1_TxPacket[7]={0x00,0x03,0x02,0x00,0x00,0x00,0x00};			   	//定义发送数据包数组
uint8_t Serial1_TxPacket1[21]={0x09,0x03,0x10};	//定义发送数据包数组
uint8_t Serial1_RxHexPacket[3];
volatile uint8_t Serial1_RxFlag;
static uint8_t Serial1_RxState = 0U;
unsigned char y;

uint8_t len;
uint8_t t;
////////////////////////////////////////////////////////////////////////////////// 	 
//如果使用ucos,则包括下面的头文件即可.
#if SYSTEM_SUPPORT_UCOS
#include "includes.h"					//ucos 使用	  
#endif

#if 1
#pragma import(__use_no_semihosting)             
//标准库需要的支持函数                 
struct __FILE 
{ 
	int handle; 
}; 

FILE __stdout;       
//定义_sys_exit()以避免使用半主机模式    
void _sys_exit(int x) 
{ 
	x = x; 
} 
//重定义fputc函数 
int fputc(int ch, FILE *f)
{ 	
	while((USART1->SR&0X40)==0);//循环发送,直到发送完毕   
	USART1->DR = (u8) ch;      
	return ch;
}
#endif
 
#if EN_USART1_RX   //如果使能了接收

//串口1中断服务程序
//注意,读取USARTx->SR能避免莫名其妙的错误   	
u8 USART_RX_BUF[USART_REC_LEN];     //接收缓冲,最大USART_REC_LEN个字节.
//接收状态
//bit15，	接收完成标志
//bit14，	接收到0x0d
//bit13~0，	接收到的有效字节数目
u16 USART_RX_STA=0;       //接收状态标记	

//初始化IO 串口1 
//bound:波特率
void uart_init(void)
{
   //GPIO端口设置
  GPIO_InitTypeDef GPIO_InitStructure;
	USART_InitTypeDef USART_InitStructure;
	NVIC_InitTypeDef NVIC_InitStructure;
	
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA,ENABLE); //使能GPIOA时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1,ENABLE);//使能USART1时钟
 
	//串口1对应引脚复用映射
	GPIO_PinAFConfig(GPIOA,GPIO_PinSource9,GPIO_AF_USART1); //GPIOA9复用为USART1
	GPIO_PinAFConfig(GPIOA,GPIO_PinSource10,GPIO_AF_USART1); //GPIOA10复用为USART1
	
	//USART1端口配置
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9 | GPIO_Pin_10; //GPIOA9与GPIOA10
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;//复用功能
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;	//速度50MHz
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP; //推挽复用输出
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP; //上拉
	GPIO_Init(GPIOA,&GPIO_InitStructure); //初始化PA9，PA10

   //USART1 初始化设置
	USART_InitStructure.USART_BaudRate = 9600;//波特率设置
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;//字长为8位数据格式
	USART_InitStructure.USART_StopBits = USART_StopBits_1;//一个停止位
	USART_InitStructure.USART_Parity = USART_Parity_No;//无奇偶校验位
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;//无硬件数据流控制
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;	//收发模式
  USART_Init(USART1, &USART_InitStructure); //初始化串口1
	
  USART_Cmd(USART1, ENABLE);  //使能串口1 
	
	USART_ClearFlag(USART1, USART_FLAG_TC);

	while (USART_GetFlagStatus(USART1, USART_FLAG_RXNE) != RESET)
	{
		(void)USART_ReceiveData(USART1);
	}
	Serial1_RxState = 0U;
	Serial1_RxFlag = 0U;
	
#if EN_USART1_RX	
	USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);//开启相关中断

	//Usart1 NVIC 配置
  NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;//串口1中断通道
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=1;//抢占优先级0
	NVIC_InitStructure.NVIC_IRQChannelSubPriority =1;		//子优先级0
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;			//IRQ通道使能
	NVIC_Init(&NVIC_InitStructure);	//根据指定的参数初始化VIC寄存器
#endif
	
}
void Serial_SendByte(uint8_t Byte)
{
	USART_SendData(USART1, Byte);		//将字节数据写入数据寄存器，写入后USART自动生成时序波形
	while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);	//等待发送完成
	/*下次写入数据寄存器会自动清除发送完成标志位，故此循环后，无需清除标志位*/
}

void Serial_SendArray(uint8_t *Array, uint16_t Length)
{
	uint16_t i;
	for (i = 0; i < Length; i ++)		//遍历数组
	{
		Serial_SendByte(Array[i]);		//依次调用Serial_SendByte发送每个字节数据
	}
	while (USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET);
}

static uint8_t Serial1_AppendDigits(uint8_t *buf, uint8_t pos, uint32_t val)
{
	uint8_t tmp[10];
	uint8_t i = 0;
	uint8_t j;

	if (val == 0)
	{
		buf[pos++] = (uint8_t)'0';
		return pos;
	}
	while (val > 0)
	{
		tmp[i++] = (uint8_t)('0' + (val % 10));
		val /= 10;
	}
	while (i > 0)
	{
		j = (uint8_t)(i - 1);
		buf[pos++] = tmp[j];
		i--;
	}
	return pos;
}

/* t3.txt="质量" + FF FF FF，经串口1发给屏幕 */
void Serial_SendT3Mass(uint32_t mass_gram)
{
	uint8_t frame[20];
	uint8_t len;
	static const uint8_t T3_PREFIX[] = {
		0x74, 0x33, 0x2E, 0x74, 0x78, 0x74, 0x3D, 0x22
	};

	memcpy(frame, T3_PREFIX, sizeof(T3_PREFIX));
	len = (uint8_t)sizeof(T3_PREFIX);
	len = Serial1_AppendDigits(frame, len, mass_gram);
	frame[len++] = 0x22;
	frame[len++] = 0xFF;
	frame[len++] = 0xFF;
	frame[len++] = 0xFF;
	Serial_SendArray(frame, len);
}

uint8_t Serial1_GetRxFlag(void)
{
	if (Serial1_RxFlag == 1)
	{
		Serial1_RxFlag = 0;
		return 1;
	}
	return 0;
}

void USART1_IRQHandler(void)                	//串口1中断服务程序
{
	
#ifdef OS_TICKS_PER_SEC	 	//如果时钟节拍数定义了,说明要使用ucosII了.
	OSIntEnter();    
#endif
	if ((USART_GetITStatus(USART1, USART_IT_RXNE) != RESET)
	    || (USART_GetFlagStatus(USART1, USART_FLAG_ORE) != RESET))
	{
		uint8_t RxData = (uint8_t)USART_ReceiveData(USART1);

		if (Serial1_RxState == 0U)
		{
			if (RxData == 0x55)
			{
				Serial1_RxHexPacket[0] = RxData;
				Serial1_RxState = 1U;
			}
		}
		else if (Serial1_RxState == 1U)
		{
			if ((RxData == 0x01) || (RxData == 0x02) || (RxData == 0x03) || (RxData == 0x04)
			    || (RxData == 0x05) || (RxData == 0x06))
			{
				Serial1_RxHexPacket[1] = RxData;
				Serial1_RxState = 2U;
			}
			else
			{
				Serial1_RxState = 0U;
			}
		}
		else if (Serial1_RxState == 2U)
		{
			if (RxData == 0xFF)
			{
				Serial1_RxHexPacket[2] = RxData;
				Serial1_RxFlag = 1U;
				Serial1_RxState = 0U;
			}
			else
			{
				Serial1_RxState = 0U;
			}
		}

		USART_ClearITPendingBit(USART1, USART_IT_RXNE);
	}
#ifdef OS_TICKS_PER_SEC	 	//如果时钟节拍数定义了,说明要使用ucosII了.
	OSIntExit();  											 
#endif
} 
#endif	


