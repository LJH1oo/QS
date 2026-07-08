#include "data.h" 


//
//¸øÆÁÄ»
//
void U3_Automatic(void)
{
	Serial3_TxPacket[0]=0x00;
	Serial3_TxPacket[1]=0x00;	
	Serial3_SendPacket();
}
void U3_Manual(void)
{
	Serial3_TxPacket[0]=0x00;
	Serial3_TxPacket[1]=0x11;	
	Serial3_SendPacket();
}

void U3_renshu(void)
{
	Serial3_TxPacket[0]=0x00;
	Serial3_TxPacket[1]=0x22;	
	Serial3_SendPacket();
}

void U3_Supple_light_OFF(void)
{
	Serial3_TxPacket[0]=0x11;
	Serial3_TxPacket[1]=0x00;
	Serial3_SendPacket();
}

void U3_Supple_light_ON(void)
{
	Serial3_TxPacket[0]=0x11;
	Serial3_TxPacket[1]=0x11;
	Serial3_SendPacket();
}

void U3_Warm_lights_OFF(void)
{
	Serial3_TxPacket[0]=0x22;
	Serial3_TxPacket[1]=0x00;
	Serial3_SendPacket();
}

void U3_Warm_lights_ON(void)
{
	Serial3_TxPacket[0]=0x22;
	Serial3_TxPacket[1]=0x11;
	Serial3_SendPacket();
}

void U3_shifeiji_OFF(void)
{
	Serial3_TxPacket[0]=0x33;
	Serial3_TxPacket[1]=0x00;
	Serial3_SendPacket();
}

void U3_shifeiji_ON(void)
{
	Serial3_TxPacket[0]=0x33;
	Serial3_TxPacket[1]=0x11;
	Serial3_SendPacket();
}

void U3_jiashiqi_OFF(void)
{
	Serial3_TxPacket[0]=0x44;
	Serial3_TxPacket[1]=0x00;
	Serial3_SendPacket();
}

void U3_jiashiqi_ON(void)
{
	Serial3_TxPacket[0]=0x44;
	Serial3_TxPacket[1]=0x11;
	Serial3_SendPacket();
}

void U3_Cooling_device_OFF(void)
{
	Serial3_TxPacket[0]=0x55;
	Serial3_TxPacket[1]=0x00;
	Serial3_SendPacket();
}

void U3_Cooling_device_ON(void)
{
	Serial3_TxPacket[0]=0x55;
	Serial3_TxPacket[1]=0x11;
	Serial3_SendPacket();
}

void U3_Heating_device_OFF(void)
{
	Serial3_TxPacket[0]=0x66;
	Serial3_TxPacket[1]=0x00;
	Serial3_SendPacket();
}
   
void U3_Heating_device_ON(void)
{
	Serial3_TxPacket[0]=0x66;
	Serial3_TxPacket[1]=0x11;
	Serial3_SendPacket();
}

void U3_Sunshade_OFF(void)
{
	Serial3_TxPacket[0]=0x77;
	Serial3_TxPacket[1]=0x00;
	Serial3_SendPacket();
}

void U3_Sunshade_First(void)
{
	Serial3_TxPacket[0]=0x77;
	Serial3_TxPacket[1]=0x1E;
	Serial3_SendPacket();
}
   
void U3_Sunshade_Second(void)
{
	Serial3_TxPacket[0]=0x77;
	Serial3_TxPacket[1]=0x3C;
	Serial3_SendPacket();
}

void U3_Sunshade_Three(void)
{
	Serial3_TxPacket[0]=0x77;
	Serial3_TxPacket[1]=0x64;
	Serial3_SendPacket();
}

void U3_Fan_OFF(void)
{
	Serial3_TxPacket[0]=0x88;
	Serial3_TxPacket[1]=0x00;
	Serial3_SendPacket();
}

void U3_Fan_First(void)
{
	Serial3_TxPacket[0]=0x88;
	Serial3_TxPacket[1]=0x1E;
	Serial3_SendPacket();
}
   
void U3_Fan_Second(void)
{
	Serial3_TxPacket[0]=0x88;
	Serial3_TxPacket[1]=0x3C;
	Serial3_SendPacket();
}

void U3_Fan_Three(void)
{
	Serial3_TxPacket[0]=0x88;
	Serial3_TxPacket[1]=0x64;
	Serial3_SendPacket();
}

void U3_Pump_OFF(void)
{
	Serial3_TxPacket[0]=0xAA;
	Serial3_TxPacket[1]=0x00;
	Serial3_SendPacket();
}

void U3_Pump_First(void)
{
	Serial3_TxPacket[0]=0xAA;
	Serial3_TxPacket[1]=0x1E;
	Serial3_SendPacket();
}
   
void U3_Pump_Second(void)
{
	Serial3_TxPacket[0]=0xAA;
	Serial3_TxPacket[1]=0x3C;
	Serial3_SendPacket();
}

void U3_Pump_Three(void)
{
	Serial3_TxPacket[0]=0xAA;
	Serial3_TxPacket[1]=0x64;
	Serial3_SendPacket();
}

void U3_Fire_Alarm(void)
{
	Serial3_TxPacket[0]=0x00;
	Serial3_TxPacket[1]=0x31;
	Serial3_SendPacket();
}

void U3_Tilt_Alarm(void)
{
	Serial3_TxPacket[0]=0x00;
	Serial3_TxPacket[1]=0x41;
	Serial3_SendPacket();
}


//
//¸øÓïÒô
//

void U4_Automatic(void)
{
	Serial4_TxPacket[0]=0x00;
	Serial4_TxPacket[1]=0x00;	
	Serial4_SendPacket();
}

void U4_Manual(void)
{
	Serial4_TxPacket[0]=0x00;
	Serial4_TxPacket[1]=0x11;	
	Serial4_SendPacket();
}

void U4_Supple_light_OFF(void)
{
	Serial4_TxPacket[0]=0x11;
	Serial4_TxPacket[1]=0x00;
	Serial4_SendPacket();
}

void U4_Supple_light_ON(void)
{
	Serial4_TxPacket[0]=0x11;
	Serial4_TxPacket[1]=0x11;
	Serial4_SendPacket();
}

void U4_Warm_lights_OFF(void)
{
	Serial4_TxPacket[0]=0x22;
	Serial4_TxPacket[1]=0x00;
	Serial4_SendPacket();
}

void U4_Warm_lights_ON(void)
{
	Serial4_TxPacket[0]=0x22;
	Serial4_TxPacket[1]=0x11;
	Serial4_SendPacket();
}

void U4_shifeiji_OFF(void)
{
	Serial4_TxPacket[0]=0x33;
	Serial4_TxPacket[1]=0x00;
	Serial4_SendPacket();
}

void U4_shifeiji_ON(void)
{
	Serial4_TxPacket[0]=0x33;
	Serial4_TxPacket[1]=0x11;
	Serial4_SendPacket();
}

void U4_jiashiqi_OFF(void)
{
	Serial4_TxPacket[0]=0x44;
	Serial4_TxPacket[1]=0x00;
	Serial4_SendPacket();
}

void U4_jiashiqi_ON(void)
{
	Serial4_TxPacket[0]=0x44;
	Serial4_TxPacket[1]=0x11;
	Serial4_SendPacket();
}

void U4_Cooling_device_OFF(void)
{
	Serial4_TxPacket[0]=0x55;
	Serial4_TxPacket[1]=0x00;
	Serial4_SendPacket();
}

void U4_Cooling_device_ON(void)
{
	Serial4_TxPacket[0]=0x55;
	Serial4_TxPacket[1]=0x11;
	Serial4_SendPacket();
}

void U4_Heating_device_OFF(void)
{
	Serial4_TxPacket[0]=0x66;
	Serial4_TxPacket[1]=0x00;
	Serial4_SendPacket();
}
   
void U4_Heating_device_ON(void)
{
	Serial4_TxPacket[0]=0x66;
	Serial4_TxPacket[1]=0x11;
	Serial4_SendPacket();
}

void U4_Sunshade_OFF(void)
{
	Serial4_TxPacket[0]=0x77;
	Serial4_TxPacket[1]=0x00;
	Serial4_SendPacket();
}

void U4_Sunshade_First(void)
{
	Serial4_TxPacket[0]=0x77;
	Serial4_TxPacket[1]=0x1E;
	Serial4_SendPacket();
}
   
void U4_Sunshade_Second(void)
{
	Serial4_TxPacket[0]=0x77;
	Serial4_TxPacket[1]=0x3C;
	Serial4_SendPacket();
}

void U4_Sunshade_Three(void)
{
	Serial4_TxPacket[0]=0x77;
	Serial4_TxPacket[1]=0x64;
	Serial4_SendPacket();
}

void U4_Fan_OFF(void)
{
	Serial4_TxPacket[0]=0x88;
	Serial4_TxPacket[1]=0x00;
	Serial4_SendPacket();
}

void U4_Fan_First(void)
{
	Serial4_TxPacket[0]=0x88;
	Serial4_TxPacket[1]=0x1E;
	Serial4_SendPacket();
}
   
void U4_Fan_Second(void)
{
	Serial4_TxPacket[0]=0x88;
	Serial4_TxPacket[1]=0x3C;
	Serial4_SendPacket();
}

void U4_Fan_Three(void)
{
	Serial4_TxPacket[0]=0x88;
	Serial4_TxPacket[1]=0x64;
	Serial4_SendPacket();
}

void U4_Pump_OFF(void)
{
	Serial4_TxPacket[0]=0xAA;
	Serial4_TxPacket[1]=0x00;
	Serial4_SendPacket();
}

void U4_Pump_First(void)
{
	Serial4_TxPacket[0]=0xAA;
	Serial4_TxPacket[1]=0x1E;
	Serial4_SendPacket();
}
   
void U4_Pump_Second(void)
{
	Serial4_TxPacket[0]=0xAA;
	Serial4_TxPacket[1]=0x3C;
	Serial4_SendPacket();
}

void U4_Pump_Three(void)
{
	Serial4_TxPacket[0]=0xAA;
	Serial4_TxPacket[1]=0x64;
	Serial4_SendPacket();
}

void U4_Fire_Alarm(void)
{
	Serial4_TxPacket[0]=0x00;
	Serial4_TxPacket[1]=0x31;
	Serial4_SendPacket();
}

void U4_Tilt_Alarm(void)
{
	Serial4_TxPacket[0]=0x00;
	Serial4_TxPacket[1]=0x41;
	Serial4_SendPacket();
}
