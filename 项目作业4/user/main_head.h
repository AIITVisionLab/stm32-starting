#ifndef __MAIN_HEAD_H
#define __MAIN_HEAD_H

/**
 * @brief  LED子模式枚举定义
 * @note   包含固定亮度、闪烁、呼吸灯三种子模式
 */
typedef enum 
{
    LED_SUB_FIXED = 0,    // LED固定亮度子模式
    LED_SUB_BLINK,        // LED闪烁子模式
    LED_SUB_BREATH        // LED呼吸灯子模式
} LedSubModeType;

/**
 * @brief  系统主模式枚举定义
 * @note   包含环境监测、LED控制两种主模式（已移除定时器模式）
 */
typedef enum 
{
    MAIN_MODE_ENV = 0,    // 环境监测主模式（读取光敏传感器）
    MAIN_MODE_LED         // LED控制主模式（子模式切换）
} MainModeType;

#endif /* __MAIN_HEAD_H */
