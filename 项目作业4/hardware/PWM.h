#ifndef __PWM_H
#define __PWM_H

#include "stm32f10x.h"

/**
 * @brief  TIM1 PWM初始化函数声明
 * @param  无
 * @retval 无
 */
void PWM_Init(void);

/**
 * @brief  设置TIM1_CH1的PWM占空比
 * @param  Compare: 占空比数值（0~99）
 * @retval 无
 */
void PWM_SetCompare1(uint16_t Compare);

/**
 * @brief  读取TIM1_CH1当前的PWM占空比
 * @param  无
 * @retval 当前占空比数值（0~99）
 */
uint16_t PWM_GetCompare1(void);

#endif /* __PWM_H */
