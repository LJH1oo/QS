#ifndef _adc_H
#define _adc_H

#include "sys.h"


extern __IO u16 ADC_ConvertedValue[6];
extern __IO u16 mappedValues[6];

void ADCx_Init(void);

void ADC_PA01_Init(void);
uint16_t ADC_GetValue_PA0(void);
uint16_t ADC_GetValue_PA1(void);
uint16_t ADC_GetWaterPercent_PA0(void);
uint16_t ADC_GetSmokePercent_PA1(void);

u16 Light_Reverse(void);  
u16 Rain_Reverse(void);
u16 Soil_Reverse(void);
u16 Fire_Reverse(void);
u16 Fumes_Revere(void);
u16 Get_PM25_Average_Data(void);

uint16_t PM25_ADC_Read(void);
void Map_ADC_Values(u16* mappedValues);
void Get_Mapped_ADC_Values(u16* outputValues);


#endif
