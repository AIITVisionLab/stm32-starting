#include "stm32f10x.h"
#include "AD.h"

/**
 * @brief  ADC初始化函数
 * @note   配置ADC1通道0(PA0)，单次转换、软件触发、右对齐
 */
void AD_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    ADC_InitTypeDef ADC_InitStructure;

    /* 1. 开启外设时钟 */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1 | RCC_APB2Periph_GPIOA, ENABLE);
    // RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1, ENABLE);

    /* 2. 配置ADC时钟分频（ADC时钟≤14MHz） */
    RCC_ADCCLKConfig(RCC_PCLK2_Div6);  // PCLK2=72MHz → ADCCLK=12MHz

    /* 3. 配置PA0为模拟输入（光敏传感器引脚） */
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;        // 模拟输入模式
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;            // PA0引脚
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;    // 速度无实际意义（模拟输入）
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    /* 4. 配置规则组通道（ADC1通道0） */
    ADC_RegularChannelConfig(ADC1, ADC_Channel_0, 1, ADC_SampleTime_55Cycles5);
    // 采样时间：55.5个ADC时钟周期，兼顾采样精度与速度

    /* 5. 配置ADC工作模式 */
    ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;          // 独立模式
    ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;       // 数据右对齐
    ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None; // 软件触发
    ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;          // 单次转换模式
    ADC_InitStructure.ADC_ScanConvMode = DISABLE;                // 非扫描模式（仅1个通道）
    ADC_InitStructure.ADC_NbrOfChannel = 1;                      // 通道数：1
    ADC_Init(ADC1, &ADC_InitStructure);

    /* 6. 使能ADC并完成校准（必须流程） */
    ADC_Cmd(ADC1, ENABLE);  // 使能ADC1

    ADC_ResetCalibration(ADC1);  // 重置校准寄存器
    while(ADC_GetResetCalibrationStatus(ADC1) == SET); // 等待重置完成

    ADC_StartCalibration(ADC1);  // 开始ADC校准
    while(ADC_GetCalibrationStatus(ADC1) == SET);     // 等待校准完成
}

/**
 * @brief  获取ADC原始转换值
 * @note   软件触发单次转换，返回12位原始数据
 * @retval 0~4095的ADC转换值
 */
uint16_t AD_GetValue(void)
{
    ADC_SoftwareStartConvCmd(ADC1, ENABLE);  // 软件触发ADC转换
    while(ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC) == RESET); // 等待转换完成（EOC置位）
    return ADC_GetConversionValue(ADC1);     // 读取转换结果寄存器
}

/**
 * @brief  转换为亮度百分比
 * @note   32位运算防止溢出
 * @retval 0~100的亮度百分比
 */
uint16_t AD_GetLightPercent(void)
{
    uint16_t adc_val = AD_GetValue();
    // 32位运算防止溢出：转换为0~100%
	//实际运算得，得取反向运算的值
    uint32_t percent = (uint32_t)(4095-adc_val)*100/(4095-0);
    return (uint16_t)percent;
}
