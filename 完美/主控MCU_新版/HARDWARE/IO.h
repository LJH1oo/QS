#ifndef __IO_H
#define __IO_H

#include "sys.h"
#include "delay.h"


//LED端口定义
#define Beep            PEout(0)  //低电平出触发
#define Supple_light    PEout(1)  //高电平点亮
#define Warm_lights     PEout(2)  //高电平点亮
#define Relay1          PEout(3)  //高电平点亮   氮肥控制阀门
#define Relay2          PEout(4)  //高电平点亮   磷肥控制阀门
#define Relay3          PEout(5)  //高电平点亮   钾肥控制阀门
#define Relay4          PEout(6)  //高电平点亮   滴灌系统

void IO_Init(void);//初始化	
uint8_t Tilt_Sensor_Get(void);       //倾斜传感器返回函数 有信号输出高电平

#endif




