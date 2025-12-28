#include "stm32f10x.h"
#include "LED.h"
#include "PWM.h"  // 引入PWM模块，关联亮度控制

/* 全局变量：兼容原有代码的模式变量 */
uint8_t LED1_Mode = 0;    // LED工作模式（0=关，1=闪烁，2=呼吸灯）
uint16_t LED1_Count = 0;  // 时序计数器（预留，实际由Timer.c控制）

/**
 * @brief  LED初始化函数
 * @note   PA8已由PWM模块配置为复用推挽输出，此处仅做时钟使能（避免重复配置）
 */
void LED_Init(void)
{
    /* 开启GPIOA时钟（PWM模块已开启，此处为冗余兼容） */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    
    /* PA8由PWM_Init()配置为TIM1_CH1复用输出，无需重复初始化 */
    PWM_SetCompare1(0); // 初始状态：LED灭（PWM占空比0%）
}

/**
 * @brief  设置LED工作模式
 * @note   兼容原有接口，实际将模式值同步到PWM子模式逻辑
 * @param  Mode: 0=关闭，1=闪烁，2=呼吸灯
 */
void LED1_SetMode(uint8_t Mode)
{
    if(Mode != LED1_Mode)
    {
        LED1_Mode = Mode;
        LED1_Count = 0; // 重置计数器
        
        /* 模式同步到PWM控制逻辑 */
        switch(Mode)
        {
            case 0: PWM_SetCompare1(0); break;        // 关闭：占空比0%
            case 1: PWM_SetCompare1(50); break;       // 闪烁：默认50%亮度（由Timer.c控制时序）
            case 2: PWM_SetCompare1(0); break;        // 呼吸灯：初始占空比0%（由Timer.c控制渐变）
        }
    }
}

/**
 * @brief  LED点亮函数（直接控制PA8引脚）
 * @note   绕过PWM，直接拉低PA8（仅用于硬件测试）
 */
void LED1_ON(void)
{
    GPIO_ResetBits(GPIOA, GPIO_Pin_8);
}

/**
 * @brief  LED熄灭函数（直接控制PA8引脚）
 * @note   绕过PWM，直接拉高PA8（仅用于硬件测试）
 */
void LED1_OFF(void)
{
    GPIO_SetBits(GPIOA, GPIO_Pin_8);
}

/**
 * @brief  LED时序处理函数
 * @note   预留接口，原有闪烁逻辑已迁移至Timer.c的PWM子模式，此处仅做兼容
 */
void LED_Tick(void)
{
    /* 原有闪烁逻辑已由PWM子模式实现，此处为空函数避免中断调用报错 */
    /* 若需保留原有逻辑，可删除PWM模块的闪烁/呼吸灯代码，恢复此处逻辑 */
}	
