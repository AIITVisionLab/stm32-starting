#ifndef __KEY_H
#define __KEY_H

#include "stm32f10x.h"

/**
 * @brief  按键初始化函数（PC13=KEY1，PA2=KEY2）
 * @param  无
 * @retval 无
 */
void Key_Init(void);

/**
 * @brief  按键扫描状态机（由TIM2中断1ms调用，非阻塞消抖）
 * @param  无
 * @retval 无
 */
void Key_Tick(void);

/**
 * @brief  获取按键值（一次性读取，避免重复触发）
 * @param  无
 * @retval 按键值：1=PC13(KEY1)，2=PA2(KEY2)，0=无按键
 */
uint8_t Key_GetNum(void);

#endif /* __KEY_H */
