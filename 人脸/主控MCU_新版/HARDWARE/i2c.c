#include "i2c.h"
#include "delay.h"
#include "stm32f4xx.h"                  // Device header

// I2C1初始化（用于DS3231，PB6=SCL、PB7=SDA）
void I2C2_Init(void) {
    GPIO_InitTypeDef GPIO_InitStruct;
    I2C_InitTypeDef I2C_InitStruct;

    // 1. 开启时钟：GPIOB挂载AHB1总线，I2C1挂载APB1总线
    RCC_AHB1PeriphClockCmd(DS3231_I2Cx_GPIO_CLK, ENABLE);
    RCC_APB1PeriphClockCmd(DS3231_I2Cx_CLK, ENABLE);

    // 2. 配置引脚复用功能（F4专属，替代F1的重映射）
    GPIO_PinAFConfig(DS3231_I2Cx_GPIO_PORT, DS3231_I2Cx_SCL_PIN_SRC, DS3231_I2Cx_AF);   
    GPIO_PinAFConfig(DS3231_I2Cx_GPIO_PORT, DS3231_I2Cx_SDA_PIN_SRC, DS3231_I2Cx_AF);

    // 3. GPIO配置：复用开漏模式
    GPIO_InitStruct.GPIO_Pin = DS3231_I2Cx_SCL_GPIO_PIN | DS3231_I2Cx_SDA_GPIO_PIN;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF;        // 复用功能模式
    GPIO_InitStruct.GPIO_OType = GPIO_OType_OD;      // 开漏输出（I2C标准要求）
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_NOPULL;    // 依赖外部上拉电阻，无内部上下拉
    GPIO_Init(DS3231_I2Cx_GPIO_PORT, &GPIO_InitStruct);

    // 4. I2C外设参数配置
    I2C_InitStruct.I2C_Mode = I2C_Mode_I2C;
    I2C_InitStruct.I2C_DutyCycle = I2C_DutyCycle_2;
    I2C_InitStruct.I2C_OwnAddress1 = 0x00;
    I2C_InitStruct.I2C_Ack = I2C_Ack_Enable;
    I2C_InitStruct.I2C_AcknowledgedAddress = I2C_AcknowledgedAddress_7bit;
    I2C_InitStruct.I2C_ClockSpeed = 100000;          // 100kHz标准模式
    I2C_Init(DS3231_I2Cx, &I2C_InitStruct);
		
		I2C_Cmd(DS3231_I2Cx, ENABLE);
}

// I2C发送1字节到指定寄存器
void I2C_SendByte(I2C_TypeDef* I2Cx, u8 addr, u8 reg, u8 data) {
    I2C_GenerateSTART(I2Cx, ENABLE);
    while(!I2C_CheckEvent(I2Cx, I2C_EVENT_MASTER_MODE_SELECT));

    I2C_Send7bitAddress(I2Cx, addr, I2C_Direction_Transmitter);
    while(!I2C_CheckEvent(I2Cx, I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED));

    I2C_SendData(I2Cx, reg);
    while(!I2C_CheckEvent(I2Cx, I2C_EVENT_MASTER_BYTE_TRANSMITTED));

    I2C_SendData(I2Cx, data);
    while(!I2C_CheckEvent(I2Cx, I2C_EVENT_MASTER_BYTE_TRANSMITTED));

    I2C_GenerateSTOP(I2Cx, ENABLE);
}

// I2C从指定寄存器读取1字节
u8 I2C_ReadByte(I2C_TypeDef* I2Cx, u8 addr, u8 reg) {
    u8 data;
    I2C_GenerateSTART(I2Cx, ENABLE);
    while(!I2C_CheckEvent(I2Cx, I2C_EVENT_MASTER_MODE_SELECT));

    I2C_Send7bitAddress(I2Cx, addr, I2C_Direction_Transmitter);
    while(!I2C_CheckEvent(I2Cx, I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED));

    I2C_SendData(I2Cx, reg);
    while(!I2C_CheckEvent(I2Cx, I2C_EVENT_MASTER_BYTE_TRANSMITTED));

    I2C_GenerateSTART(I2Cx, ENABLE);
    while(!I2C_CheckEvent(I2Cx, I2C_EVENT_MASTER_MODE_SELECT));

    I2C_Send7bitAddress(I2Cx, addr, I2C_Direction_Receiver);
    while(!I2C_CheckEvent(I2Cx, I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED));

    I2C_AcknowledgeConfig(I2Cx, DISABLE);
    I2C_GenerateSTOP(I2Cx, ENABLE);
    while(!I2C_CheckEvent(I2Cx, I2C_EVENT_MASTER_BYTE_RECEIVED));
    data = I2C_ReceiveData(I2Cx);

    I2C_AcknowledgeConfig(I2Cx, ENABLE);
    return data;
}

// I2C从指定寄存器连续读取多个字节
void I2C_ReadBytes(I2C_TypeDef* I2Cx, u8 addr, u8 reg, u8* data, u8 len) {
    if(len == 0) return;

    I2C_GenerateSTART(I2Cx, ENABLE);
    while(!I2C_CheckEvent(I2Cx, I2C_EVENT_MASTER_MODE_SELECT));

    I2C_Send7bitAddress(I2Cx, addr, I2C_Direction_Transmitter);
    while(!I2C_CheckEvent(I2Cx, I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED));

    I2C_SendData(I2Cx, reg);
    while(!I2C_CheckEvent(I2Cx, I2C_EVENT_MASTER_BYTE_TRANSMITTED));

    I2C_GenerateSTART(I2Cx, ENABLE);
    while(!I2C_CheckEvent(I2Cx, I2C_EVENT_MASTER_MODE_SELECT));

    I2C_Send7bitAddress(I2Cx, addr, I2C_Direction_Receiver);
    while(!I2C_CheckEvent(I2Cx, I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED));

    while(len > 1) 
    {
        while(!I2C_CheckEvent(I2Cx, I2C_EVENT_MASTER_BYTE_RECEIVED));
        *data++ = I2C_ReceiveData(I2Cx);
        I2C_AcknowledgeConfig(I2Cx, ENABLE);
        len--;
    }
    // 最后一个字节：关闭ACK + 发送停止位
    I2C_AcknowledgeConfig(I2Cx, DISABLE);
    I2C_GenerateSTOP(I2Cx, ENABLE);
    while(!I2C_CheckEvent(I2Cx, I2C_EVENT_MASTER_BYTE_RECEIVED));
    *data = I2C_ReceiveData(I2Cx);
		
    I2C_AcknowledgeConfig(I2Cx, ENABLE); // 恢复ACK使能
}