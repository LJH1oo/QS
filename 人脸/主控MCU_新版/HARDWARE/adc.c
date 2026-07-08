#include "adc.h"
#include "dma.h"
#include "delay.h"

#define PM25_READ_TIMES	5  //PM2.5粉尘传感器ADC循环读取次数
__IO u16 ADC_ConvertedValue[6];  //传感器数据转换前
__IO u16 mappedValues[6];  //传感器数据转换后
/*******************************************************************************
* 函 数 名         : ADCx_Init
* 函数功能		       : ADC初始化	
* 输    入         : 无
* 输    出         : 无
*******************************************************************************/
void ADCx_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure; //定义结构体变量	
	ADC_CommonInitTypeDef ADC_CommonInitStructure;
	ADC_InitTypeDef       ADC_InitStructure;
	
	ADC_StructInit(&ADC_InitStructure); 
	
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1,ENABLE);
	
	
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_AN; //模拟输入模式
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_0|GPIO_Pin_1|GPIO_Pin_2|GPIO_Pin_4|GPIO_Pin_5|GPIO_Pin_6;//管脚设置
	GPIO_InitStructure.GPIO_PuPd=GPIO_PuPd_NOPULL;//浮空
	GPIO_Init(GPIOA,&GPIO_InitStructure); //初始化结构体
	
	DMAx_Init(DMA2_Stream0,DMA_Channel_0,(u32)&ADC1->DR,(u32)ADC_ConvertedValue,6);
	
	RCC_APB2PeriphResetCmd(RCC_APB2Periph_ADC1,ENABLE);	  //ADC1复位
	RCC_APB2PeriphResetCmd(RCC_APB2Periph_ADC1,DISABLE);	//复位结束
	
	ADC_CommonInitStructure.ADC_Mode = ADC_Mode_Independent;//独立模式
	ADC_CommonInitStructure.ADC_TwoSamplingDelay = ADC_TwoSamplingDelay_5Cycles;//两个采样阶段之间的延迟5个时钟
	ADC_CommonInitStructure.ADC_DMAAccessMode = ADC_DMAAccessMode_Disabled; //DMA失能
	ADC_CommonInitStructure.ADC_Prescaler = ADC_Prescaler_Div4;//预分频4分频。ADCCLK=PCLK2/4=84/4=21Mhz,ADC时钟最好不要超过36Mhz 
	ADC_CommonInit(&ADC_CommonInitStructure);//初始化
	
	ADC_InitStructure.ADC_Resolution = ADC_Resolution_12b;//12位模式
	ADC_InitStructure.ADC_ScanConvMode = ENABLE;//扫描模式	适用于多通道
	ADC_InitStructure.ADC_ContinuousConvMode = ENABLE;//开启连续转换
	ADC_InitStructure.ADC_ExternalTrigConvEdge = ADC_ExternalTrigConvEdge_None;//禁止触发检测，使用软件触发
	ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;//右对齐	
	ADC_InitStructure.ADC_NbrOfConversion = 6;//6个转换在规则序列中 也就是只转换规则序列1-6
	ADC_Init(ADC1, &ADC_InitStructure);//ADC初始化
	
	//ADC_Cmd(ADC1, ENABLE);//开启AD转换器

	//单通道采集--中断方式
	//设置指定ADC的规则组通道，一个序列，采样时间
	ADC_RegularChannelConfig(ADC1, ADC_Channel_0, 1, ADC_SampleTime_480Cycles);	//ADC0,ADC通道,480个周期,提高采样时间可以提高精确度		
	ADC_RegularChannelConfig(ADC1, ADC_Channel_1, 2, ADC_SampleTime_480Cycles);	//ADC1,ADC通道,480个周期,提高采样时间可以提高精确度			    
	ADC_RegularChannelConfig(ADC1, ADC_Channel_2, 3, ADC_SampleTime_480Cycles);	//ADC2,ADC通道,480个周期,提高采样时间可以提高精确度
//  ADC_RegularChannelConfig(ADC1, ADC_Channel_3, 4, ADC_SampleTime_480Cycles);	//ADC3,ADC通道,480个周期,提高采样时间可以提高精确度			    
	ADC_RegularChannelConfig(ADC1, ADC_Channel_4, 4, ADC_SampleTime_480Cycles);	//ADC4,ADC通道,480个周期,提高采样时间可以提高精确度
  ADC_RegularChannelConfig(ADC1, ADC_Channel_5, 5, ADC_SampleTime_480Cycles);	//ADC5,ADC通道,480个周期,提高采样时间可以提高精确度		
  ADC_RegularChannelConfig(ADC1, ADC_Channel_6, 6, ADC_SampleTime_480Cycles);	//ADC6,ADC通道,480个周期,提高采样时间可以提高精确度		
	ADC_DMARequestAfterLastTransferCmd(ADC1, ENABLE);//使能DMA请求
	ADC_DMACmd(ADC1, ENABLE);
	
	ADC_Cmd(ADC1, ENABLE);//开启AD转换器
	
	ADC_SoftwareStartConv(ADC1);
}


static uint16_t water_zero_adc;
static uint16_t smoke_zero_adc;

#define ADC_ZERO_MARGIN  10

static uint16_t ADC_ReadChannel(uint8_t channel)
{
	ADC_RegularChannelConfig(ADC1, channel, 1, ADC_SampleTime_480Cycles);
	ADC_SoftwareStartConv(ADC1);
	while (ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC) == RESET);
	return ADC_GetConversionValue(ADC1);
}

static uint16_t ADC_AverageRead(uint8_t channel, uint8_t times)
{
	uint32_t sum = 0;
	uint8_t i;

	for (i = 0; i < times; i++)
	{
		sum += ADC_ReadChannel(channel);
		delay_ms(5);
	}

	return (uint16_t)(sum / times);
}

void ADC_PA01_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	ADC_CommonInitTypeDef ADC_CommonInitStructure;
	ADC_InitTypeDef ADC_InitStructure;

	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE);

	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AN;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	ADC_CommonInitStructure.ADC_Mode = ADC_Mode_Independent;
	ADC_CommonInitStructure.ADC_Prescaler = ADC_Prescaler_Div4;
	ADC_CommonInitStructure.ADC_DMAAccessMode = ADC_DMAAccessMode_Disabled;
	ADC_CommonInitStructure.ADC_TwoSamplingDelay = ADC_TwoSamplingDelay_5Cycles;
	ADC_CommonInit(&ADC_CommonInitStructure);

	ADC_InitStructure.ADC_Resolution = ADC_Resolution_12b;
	ADC_InitStructure.ADC_ScanConvMode = DISABLE;
	ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;
	ADC_InitStructure.ADC_ExternalTrigConvEdge = ADC_ExternalTrigConvEdge_None;
	ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;
	ADC_InitStructure.ADC_NbrOfConversion = 1;
	ADC_Init(ADC1, &ADC_InitStructure);

	ADC_Cmd(ADC1, ENABLE);

	delay_ms(200);
	water_zero_adc = ADC_AverageRead(ADC_Channel_0, 10);
	smoke_zero_adc = ADC_AverageRead(ADC_Channel_1, 10);
}

uint16_t ADC_GetValue_PA0(void)
{
	return ADC_ReadChannel(ADC_Channel_0);
}

uint16_t ADC_GetValue_PA1(void)
{
	return ADC_ReadChannel(ADC_Channel_1);
}

uint16_t ADC_GetWaterPercent_PA0(void)
{
	uint16_t adc;
	int32_t delta;
	uint32_t percent;

	adc = ADC_AverageRead(ADC_Channel_0, 3);
	delta = (int32_t)adc - (int32_t)water_zero_adc;

	if (delta > ADC_ZERO_MARGIN)
	{
		percent = (uint32_t)delta * 100U / (4095U - water_zero_adc);
	}
	else if (delta < -ADC_ZERO_MARGIN)
	{
		percent = (uint32_t)(-delta) * 100U / water_zero_adc;
	}
	else
	{
		return 0;
	}

	if (percent > 100U)
	{
		percent = 100U;
	}
	return (uint16_t)percent;
}

uint16_t ADC_GetSmokePercent_PA1(void)
{
	uint16_t adc;
	uint32_t percent;

	adc = ADC_AverageRead(ADC_Channel_1, 3);
	if (adc <= smoke_zero_adc + ADC_ZERO_MARGIN)
	{
		return 0;
	}

	percent = (uint32_t)(adc - smoke_zero_adc) * 100U / (4095U - smoke_zero_adc);
	if (percent > 100U)
	{
		percent = 100U;
	}
	return (uint16_t)percent;
}


u16 Light_Reverse(void)   //光敏传感器
{
	u16 LightValue = mappedValues[1];
	u16 LightValue_Reverse = 100 - LightValue;
	 return LightValue_Reverse; 
}

u16 Rain_Reverse(void)  //雨滴传感器
{
	u16 Rain_Value = mappedValues[2];
	u16 RainValue_Reverse = 100 - Rain_Value;
	return RainValue_Reverse; 
}


u16 Soil_Reverse(void)  //土壤湿度传感器
{
	u16 Soil_Value = mappedValues[3];
	u16 SoilValue_Reverse = 100 - Soil_Value;
	return SoilValue_Reverse; 
}


u16 Fire_Reverse(void)   //火焰传感器
{
	u16 Fire_Value = mappedValues[4];
	u16 FireValue_Reverse = 100 - Fire_Value;
	return FireValue_Reverse; 
}

u16  Fumes_Revere(void) //烟雾传感器
{
	u16 Fumes_Value = mappedValues[5];
	u16 FumesValue_Reverse = Fumes_Value;
	return FumesValue_Reverse;
}

/*PM2.5数据来源*/
uint16_t PM25_ADC_Read(void)
{
	u16 PM25_Value = mappedValues[0];
	u16 PM25Value_Reverse = PM25_Value + 5;
	return PM25Value_Reverse*3;
}


/**
  * @brief  PM25 ADC数据读取
  * @param  无
  * @retval 返回转换后的PM25模拟信号数值
  */
	
u16 PM25_GetData(void)
{
	uint16_t ADCVal;
	int dustVal = 0;
	float Voltage;


	delay_us(280); 	// 开启LED后的280us的等待时间
	ADCVal = PM25_ADC_Read();  //PA1 采样，读取AD值
	delay_us(19);			  //延时19us，因为这里AD采样的周期为239.5，所以AD转换一次需耗时21us，19加21再加280刚好是320us
	delay_us(9680);			//需要脉宽比0.32ms/10ms的PWM信号驱动传感器中的LED
	
	Voltage = 3.3f * ADCVal / 4096.f * 2; //获得AO输出口的电压值
	
	dustVal = (0.17*Voltage-0.1)*1000;  //乘以1000单位换成ug/m3//

	if (dustVal < 0)
		dustVal = 0;            //限位//

	if (dustVal>500)        
		dustVal=500;

	return dustVal;
}

/**
  * @brief  平均值滤波法
  * @param  无
  * @retval 返回滤波后的数据
  */
u16 Get_PM25_Average_Data(void)
{
	u16 temp_val=0;
	u8 t;
	for(t=0;t<PM25_READ_TIMES;t++)	//#define PM25_READ_TIMES	20	定义读取次数,读这么多次,然后取平均值
 
	{
		temp_val+=PM25_GetData();	//读取ADC值
		delay_ms(5);
	}
	temp_val/=PM25_READ_TIMES;//得到平均值
    return (u16)temp_val+13;//返回算出的ADC平均值
}



/*******************************************************************************
* 函 数 名         : Map_ADC_Values
* 函数功能		   	   ：将多个ADC采集到的值映射到0-100范围	
* 输    入         : 无
* 输    出         : 映射后的值数组
*******************************************************************************/
void Map_ADC_Values(u16* mappedValues)
{
		int i=0;
    for ( i=0 ; i < 6; i++)
    {
        mappedValues[i] = (ADC_ConvertedValue[i] * 100) / 4095; // 映射 ADC 值
    }
}


/*******************************************************************************
* 函 数 名         : Get_Mapped_ADC_Values
* 函数功能		 	     : 获取所有通道的映射值    
* 输    入         : 无
* 输    出         : 无
*******************************************************************************/
void Get_Mapped_ADC_Values(u16* outputValues)
{
    Map_ADC_Values(outputValues); // 调用映射函数
}

