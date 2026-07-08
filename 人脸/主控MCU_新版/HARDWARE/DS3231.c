#include "ds3231.h"
#include "i2c.h"


// BCD转十进制，DS3231存储格式为BCD
static u8 BCD2DEC(u8 bcd) {
    return (bcd >> 4) * 10 + (bcd & 0x0F);
}

// 十进制转BCD
static u8 DEC2BCD(u8 dec) 
{
    return ((dec / 10) << 4) | (dec % 10);
}

// DS3231初始化
void DS3231_Init(void) 
{
    I2C2_Init(); // 初始化DS3231专用I2C2
    // 注意：不要在初始化时立即设置时间，避免DS3231未连接时卡住I2C总线
    // 如果需要设置初始时间，可以在确认DS3231连接后单独调用DS3231_SetTime()
//		DS3231_SetTime(13, 19, 00); // 初始时间设为12:00:00（可修改）
}

// 读取当前时/分
void DS3231_ReadTime(u8* hour, u8* min, u8* sec) {
    u8 buf[3];
    // 从0x00寄存器开始读3字节，秒、分、时
    I2C_ReadBytes(DS3231_I2Cx, DS3231_ADDR, 0x00, buf, 3);
		*sec = BCD2DEC(buf[0] & 0x7F); // 秒：屏蔽最高位CH（时钟暂停位）
    *min = BCD2DEC(buf[1] & 0x7F); // 分钟，去掉无关位
    *hour = BCD2DEC(buf[2] & 0x3F); // 小时，24小时制，去掉无关位
}

// 设置当前时间
void DS3231_SetTime(u8 hour, u8 min, u8 sec) 
{
    if(hour >= 24 || min >= 60 || sec >= 60) return; // 参数合法性检查

    I2C_SendByte(DS3231_I2Cx, DS3231_ADDR, 0x00, DEC2BCD(sec));
    I2C_SendByte(DS3231_I2Cx, DS3231_ADDR, 0x01, DEC2BCD(min));
    I2C_SendByte(DS3231_I2Cx, DS3231_ADDR, 0x02, DEC2BCD(hour) | 0x00); // 24小时制标志
}
