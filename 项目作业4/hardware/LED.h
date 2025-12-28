#ifndef __LED_H
#define __LED_H

#include "stm32f10x.h"

/**
 * @brief  LED初始化函数
 * @note   PA8配置为TIM1_CH1的PWM复用输出（由PWM模块初始化，此处仅做引脚冲突规避）
 * @param  无
 * @retval 无
 * @硬件   PA8 - LED灯（PWM亮度控制）
 */
void LED_Init(void);

/**
 * @brief  LED时序处理函数（由TIM2中断调用，预留接口）
 * @param  无
 * @retval 无
 */
void LED_Tick(void);

/**
 * @brief  设置LED工作模式（兼容原有接口，实际由PWM子模式控制）
 * @param  Mode: 模式值（0=关闭，1=闪烁，2=呼吸灯）
 * @retval 无
 */
void LED1_SetMode(uint8_t Mode);

/**
 * @brief  LED点亮函数（直接控制PA8，非PWM模式）
 * @note   仅用于测试，实际由PWM_SetCompare1()控制亮度
 * @param  无
 * @retval 无
 */
void LED1_ON(void);

/**
 * @brief  LED熄灭函数（直接控制PA8，非PWM模式）
 * @note   仅用于测试，实际由PWM_SetCompare1(0)实现
 * @param  无
 * @retval 无
 */
void LED1_OFF(void);

#endif /* __LED_H */
