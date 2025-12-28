#include "stm32f10x.h"
#include "OLED.h"
#include "AD.h"
#include "Key.h"
#include "PWM.h"
#include "LED.h"
#include "Timer.h"
#include "main_head.h"

/* 全局变量定义 */
MainModeType g_CurMainMode = MAIN_MODE_ENV;    // 当前系统主模式（默认环境监测）
LedSubModeType g_CurLedSubMode = LED_SUB_FIXED;// 当前LED子模式（默认固定亮度）
uint16_t g_LedBrightness = 50;                 // LED固定亮度值（默认50%）
uint16_t g_LightValue = 0;                     // 光敏传感器数值（0~100%）
uint16_t s_BreathCount = 0;                    // 呼吸灯计时计数器
uint8_t s_BreathDir = 0;                       // 呼吸灯方向：0=渐亮，1=渐灭
uint16_t s_BlinkCount = 0;                     // 闪烁模式计时计数器

/**
 * @brief  LED子模式处理函数
 * @note   由KEY2触发，切换LED子模式并更新OLED显示
 * @param  keyNum: 按键值（固定为2，KEY2）
 * @retval 无
 */
void SubMode_Process(uint8_t keyNum)
{
    switch(g_CurMainMode)
    {
        case MAIN_MODE_LED:
            // 循环切换LED子模式（0→1→2→0）
            g_CurLedSubMode = (LedSubModeType)((g_CurLedSubMode + 1) % 3);
            OLED_ShowString(2, 1, "                ");  // 清空OLED第二行

            if(g_CurLedSubMode == LED_SUB_FIXED)
            {
                PWM_SetCompare1(g_LedBrightness);        // 设置固定亮度
                OLED_ShowString(2, 1, "Bright: 50%");    // 显示固定亮度状态
            }
            else if(g_CurLedSubMode == LED_SUB_BLINK)
            {
                s_BlinkCount = 0;                        // 重置闪烁计数器
                OLED_ShowString(2, 1, "Mode: Blink");    // 显示闪烁模式状态
            }
            else if(g_CurLedSubMode == LED_SUB_BREATH)
            {
                s_BreathCount = 0;                       // 重置呼吸灯计数器
                s_BreathDir = 0;                         // 重置呼吸灯方向为渐亮
                OLED_ShowString(2, 1, "Mode: Breath");   // 显示呼吸灯模式状态
            }
            break;

        default:
            // 非LED主模式时，KEY2无操作
            break;
    }
}

/**
 * @brief  LED子模式功能执行函数
 * @note   根据当前子模式执行对应逻辑，主循环非阻塞调用
 * @param  无
 * @retval 无
 */
void LED_Func_Process(void)
{
    switch(g_CurLedSubMode)
    {
        case LED_SUB_FIXED:
            PWM_SetCompare1(g_LedBrightness);  // 固定亮度模式：设置默认50%占空比
            break;

        case LED_SUB_BLINK:
        case LED_SUB_BREATH:
            // 闪烁/呼吸灯模式由TIM2中断控制，主循环无需操作
            break;
    }
}

/**
 * @brief  系统主模式功能执行函数
 * @note   根据当前主模式执行对应业务逻辑，主循环核心函数
 * @param  无
 * @retval 无
 */
void CurrentMode_Func(void)
{
    switch(g_CurMainMode)
    {
        case MAIN_MODE_ENV:
            // 环境监测模式：读取光敏传感器数值并显示
            g_LightValue = AD_GetLightPercent();
            OLED_ShowString(2, 1, "Light:");
            OLED_ShowNum(2, 7, g_LightValue, 3);
            OLED_ShowChar(2, 10, '%');
            break;

        case MAIN_MODE_LED:
            // LED控制模式：执行子模式功能
            LED_Func_Process();
            break;
    }
}

/**
 * @brief  主函数（程序入口）
 * @note   初始化外设，处理按键事件，执行主模式逻辑
 * @param  无
 * @retval 无
 */
int main(void)
{
    /* 1. 外设初始化 */
    OLED_Init();        // OLED显示屏初始化
    AD_Init();          // 光敏传感器ADC初始化
    PWM_Init();         // PWM初始化（LED亮度控制）
    Key_Init();         // 按键初始化
    LED_Init();         // LED指示灯初始化
    Timer_Init();       // TIM2定时器初始化（1ms中断）
    PWM_SetCompare1(0); // 初始状态：LED灭

    /* 2. 初始OLED显示 */
    OLED_ShowString(1, 1, "Main: ENV");
    OLED_ShowString(2, 1, "Light: ---%");

    /* 3. 主循环（非阻塞） */
    while(1)
    {
        uint8_t keyNum = Key_GetNum();  // 读取按键值

        /* 3.1 KEY1：切换系统主模式 */
        if(keyNum == 1)
        {
            // 循环切换主模式（0→1→0）
            g_CurMainMode = (MainModeType)((g_CurMainMode + 1) % 2);
            OLED_Clear();  // 清空OLED屏幕

            switch(g_CurMainMode)
            {
                case MAIN_MODE_ENV:
                    OLED_ShowString(1, 1, "Main: ENV");
                    OLED_ShowString(2, 1, "Light: ---%");
                    break;

                case MAIN_MODE_LED:
                    OLED_ShowString(1, 1, "Main: LED");
                    OLED_ShowString(2, 1, "Bright: 50%");
                    break;
            }
        }
        /* 3.2 KEY2：切换LED子模式（仅LED主模式生效） */
        else if(keyNum == 2)
        {
            SubMode_Process(keyNum);
        }

        /* 3.3 执行当前主模式功能 */
        CurrentMode_Func();
    }
}
