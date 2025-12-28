#ifndef __AD_H
#define __AD_H

#include "stm32f10x.h"

/**
 * @brief  ADC初始化函数
 * @note   配置ADC1通道0(PA0)为单次转换模式，采集光敏传感器模拟信号
 * @param  无
 * @retval 无
 * @硬件   PA0 - 光敏传感器模拟输入引脚
 * @时序   ADC时钟=12MHz(72MHz/6)，采样时间=55.5个ADC时钟周期
 */
void AD_Init(void);

/**
 * @brief  获取ADC原始转换值
 * @note   软件触发单次转换，返回12位ADC原始数据
 * @param  无
 * @retval 转换值：范围0~4095（0对应0V，4095对应3.3V）
 */
uint16_t AD_GetValue(void);

/**
 * @brief  将ADC值转换为亮度百分比
 * @note   百分比与光敏传感器数值成正比（0%=最暗，100%=最亮）
 * @param  无
 * @retval 亮度百分比：范围0~100
 */
uint16_t AD_GetLightPercent(void);

#endif /* __AD_H */
