#ifndef __MFRC522_H
#define	__MFRC522_H
#include "stm32f4xx.h"                  // Device header
#include "delay.h"                       // 确保你的工程里有 F4 版本的延时函数
#include "math.h"

/*****************辰哥单片机设计******************
 * 文件			:	MFRC522射频模块h文件 (F407移植版)
 * 版本			: V1.1
 * 日期			: 2026.04.17
 * MCU			:	STM32F407
 * 接口			:	见代码							
 * IP账号		:	辰哥单片机设计
 **********************BEGIN***********************/

/***************根据自己需求更改****************/
// MFRC522射频模块 GPIO宏定义
/*********************************** RC522 引脚定义 *********************************************/
#define               MFRC522_GPIO_SDA_PORT    	               		GPIOA			   
#define               MFRC522_GPIO_SDA_PIN		                   	GPIO_Pin_4
											
#define               MFRC522_GPIO_SCK_PORT    	              		GPIOA			   
#define               MFRC522_GPIO_SCK_PIN		                  	GPIO_Pin_5
											
#define               MFRC522_GPIO_MOSI_PORT    	              	GPIOA			   
#define               MFRC522_GPIO_MOSI_PIN		                		GPIO_Pin_7
											
#define               MFRC522_GPIO_MISO_PORT    	              	GPIOA			   
#define               MFRC522_GPIO_MISO_PIN		                		GPIO_Pin_6
											
#define               MFRC522_GPIO_RST_PORT    	              		GPIOB		   
#define               MFRC522_GPIO_RST_PIN		                  	GPIO_Pin_0

/*********************END**********************/

// 引脚操作宏定义 (F1/F4 通用)
#define          MFRC522_SDA_L          		GPIO_ResetBits ( MFRC522_GPIO_SDA_PORT, MFRC522_GPIO_SDA_PIN )
#define          MFRC522_SDA_H          		GPIO_SetBits ( MFRC522_GPIO_SDA_PORT, MFRC522_GPIO_SDA_PIN )

#define          MFRC522_RST_L      				GPIO_ResetBits( MFRC522_GPIO_RST_PORT, MFRC522_GPIO_RST_PIN )
#define          MFRC522_RST_H     					GPIO_SetBits ( MFRC522_GPIO_RST_PORT, MFRC522_GPIO_RST_PIN )

#define          MFRC522_SCK_L            	GPIO_ResetBits( MFRC522_GPIO_SCK_PORT, MFRC522_GPIO_SCK_PIN )
#define          MFRC522_SCK_H            	GPIO_SetBits ( MFRC522_GPIO_SCK_PORT, MFRC522_GPIO_SCK_PIN )

#define          MFRC522_MOSI_L           	GPIO_ResetBits( MFRC522_GPIO_MOSI_PORT, MFRC522_GPIO_MOSI_PIN )
#define          MFRC522_MOSI_H            	GPIO_SetBits ( MFRC522_GPIO_MOSI_PORT, MFRC522_GPIO_MOSI_PIN )

#define          MFRC522_MISO_READ          GPIO_ReadInputDataBit ( MFRC522_GPIO_MISO_PORT, MFRC522_GPIO_MISO_PIN )

// 函数声明
void MFRC522_Init(void);
char MFRC522_Reset(void);
void Write_MFRC522(unsigned char Address, unsigned char value);
unsigned char Read_MFRC522(unsigned char Address);  
void MFRC522_AntennaOn(void);
void MFRC522_AntennaOff(void);
char MFRC522_Request(unsigned char req_code,unsigned char *pTagType);
char MFRC522_Anticoll(unsigned char *pSnr);
char MFRC522_SelectTag(unsigned char *pSnr);
char MFRC522_AuthState(unsigned char auth_mode,unsigned char addr,unsigned char *pKey,unsigned char *pSnr);
char MFRC522_Read(unsigned char addr,unsigned char *pData);
char MFRC522_Halt(void);
char MFRC522_Write(unsigned char addr,unsigned char *pData);

/////////////////////////////////////////////////////////////////////
// MF522 命令字、寄存器定义 (与 F1 完全通用，无需修改)
/////////////////////////////////////////////////////////////////////
#define PCD_IDLE              0x00
#define PCD_AUTHENT           0x0E
#define PCD_RECEIVE           0x08
#define PCD_TRANSMIT          0x04
#define PCD_TRANSCEIVE        0x0C
#define PCD_RESETPHASE        0x0F
#define PCD_CALCCRC           0x03

#define PICC_REQIDL           0x26
#define PICC_REQALL           0x52
#define PICC_ANTICOLL1        0x93
#define PICC_ANTICOLL2        0x95
#define PICC_AUTHENT1A        0x60
#define PICC_AUTHENT1B        0x61
#define PICC_READ             0x30
#define PICC_WRITE            0xA0
#define PICC_DECREMENT        0xC0
#define PICC_INCREMENT        0xC1
#define PICC_RESTORE          0xC2
#define PICC_TRANSFER         0xB0
#define PICC_HALT             0x50

#define DEF_FIFO_LENGTH       64
#define MAXRLEN  18

// PAGE 0
#define     RFU00                 0x00    
#define     CommandReg            0x01    
#define     ComIEnReg             0x02    
#define     DivlEnReg             0x03    
#define     ComIrqReg             0x04    
#define     DivIrqReg             0x05
#define     ErrorReg              0x06    
#define     Status1Reg            0x07    
#define     Status2Reg            0x08    
#define     FIFODataReg           0x09
#define     FIFOLevelReg          0x0A
#define     WaterLevelReg         0x0B
#define     ControlReg            0x0C
#define     BitFramingReg         0x0D
#define     CollReg               0x0E
#define     RFU0F                 0x0F
// PAGE 1     
#define     RFU10                 0x10
#define     ModeReg               0x11
#define     TxModeReg             0x12
#define     RxModeReg             0x13
#define     TxControlReg          0x14
#define     TxAutoReg             0x15
#define     TxSelReg              0x16
#define     RxSelReg              0x17
#define     RxThresholdReg        0x18
#define     DemodReg              0x19
#define     RFU1A                 0x1A
#define     RFU1B                 0x1B
#define     MifareReg             0x1C
#define     RFU1D                 0x1D
#define     RFU1E                 0x1E
#define     SerialSpeedReg        0x1F
// PAGE 2    
#define     RFU20                 0x20  
#define     CRCResultRegM         0x21
#define     CRCResultRegL         0x22
#define     RFU23                 0x23
#define     ModWidthReg           0x24
#define     RFU25                 0x25
#define     RFCfgReg              0x26
#define     GsNReg                0x27
#define     CWGsCfgReg            0x28
#define     ModGsCfgReg           0x29
#define     TModeReg              0x2A
#define     TPrescalerReg         0x2B
#define     TReloadRegH           0x2C
#define     TReloadRegL           0x2D
#define     TCounterValueRegH     0x2E
#define     TCounterValueRegL     0x2F
// PAGE 3      
#define     RFU30                 0x30
#define     TestSel1Reg           0x31
#define     TestSel2Reg           0x32
#define     TestPinEnReg          0x33
#define     TestPinValueReg       0x34
#define     TestBusReg            0x35
#define     AutoTestReg           0x36
#define     VersionReg            0x37
#define     AnalogTestReg         0x38
#define     TestDAC1Reg           0x39  
#define     TestDAC2Reg           0x3A   
#define     TestADCReg            0x3B   
#define     RFU3C                 0x3C   
#define     RFU3D                 0x3D   
#define     RFU3E                 0x3E   
#define     RFU3F		  		        0x3F

#define 	MI_OK                 0x26
#define 	MI_NOTAGERR           0xcc
#define 	MI_ERR                0xbb
#define     macDummy_Data         0x00

#endif /* __MFRC522_H */