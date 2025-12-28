#include "stm32f10x.h"
#include "Key.h"
#include "LED.h"
#include "PWM.h"
#include "main_head.h"

// 声明外部全局变量（来自main.c）
extern LedSubModeType g_CurLedSubMode;  // 当前LED子模式
extern uint16_t g_LedBrightness;        // LED固定亮度值（0~99）
extern uint16_t s_BreathCount;          // 呼吸灯计时计数器
extern uint8_t s_BreathDir;             // 呼吸灯亮度变化方向
extern uint16_t s_BlinkCount;           // 闪烁模式计时计数器

/**
 * @brief  TIM2定时器初始化函数
 * @note   配置1ms定时中断，用于驱动按键扫描、LED时序控制
 * @param  无
 * @retval 无
 * @时序   72MHz / 72 = 1MHz计数时钟，1000个计数周期 = 1ms中断
 * @中断   TIM2_IRQn，抢占优先级1，子优先级1
 */
void Timer_Init(void)
{
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    /* 1. 开启TIM2时钟 */
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);

    /* 2. 配置TIM2时钟源为内部时钟 */
    TIM_InternalClockConfig(TIM2);

    /* 3. 配置TIM2时基单元 */
    TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;    // 时钟分频：1分频
    TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;// 计数模式：向上计数
    TIM_TimeBaseInitStructure.TIM_Period = 1000 - 1;                // 自动重装值：999（1ms中断）
    TIM_TimeBaseInitStructure.TIM_Prescaler = 72 - 1;               // 预分频器：71（72MHz/72=1MHz）
    TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;           // 重复计数器：0（通用定时器无）
    TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStructure);            // 初始化时基单元

    /* 4. 清除更新标志并使能更新中断 */
    TIM_ClearFlag(TIM2, TIM_FLAG_Update);
    TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);

    /* 5. 配置NVIC中断分组与优先级 */
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);  // 中断分组2：2位抢占优先级，2位子优先级
    NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn;  // 中断通道：TIM2_IRQn
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;  // 抢占优先级：1
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;         // 子优先级：1
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;            // 使能中断通道
    NVIC_Init(&NVIC_InitStructure);

    /* 6. 使能TIM2定时器 */
    TIM_Cmd(TIM2, ENABLE);
}

/**
 * @brief  TIM2中断服务函数
 * @note   1ms执行一次，处理按键扫描、LED子模式时序控制
 * @param  无
 * @retval 无
 */
void TIM2_IRQHandler(void)
{
    if(TIM_GetITStatus(TIM2, TIM_IT_Update) == SET)  // 判断是否为更新中断
    {
        /* 1. 按键扫描（非阻塞消抖） */
        Key_Tick();

        /* 2. LED基础时序处理（预留） */
        LED_Tick();

        /* 3. 呼吸灯子模式时序控制 */
        if(g_CurLedSubMode == LED_SUB_BREATH)
        {
            if(++s_BreathCount >= 20)  // 每20ms更新一次亮度（呼吸灯渐变速度）
            {
                s_BreathCount = 0;
                uint16_t curVal = PWM_GetCompare1();  // 获取当前占空比

                if(s_BreathDir == 0)  // 渐亮阶段：占空比递增
                {
                    if(curVal < 99)
                    {
                        PWM_SetCompare1(curVal + 1);
                    }
                    else
                    {
                        s_BreathDir = 1;  // 切换为渐灭方向
                    }
                }
                else  // 渐灭阶段：占空比递减
                {
                    if(curVal > 0)
                    {
                        PWM_SetCompare1(curVal - 1);
                    }
                    else
                    {
                        s_BreathDir = 0;  // 切换为渐亮方向
                    }
                }
            }
        }

        /* 4. 闪烁子模式时序控制 */
        if(g_CurLedSubMode == LED_SUB_BLINK)
        {
            if(++s_BlinkCount >= 500)  // 每500ms切换一次亮度（闪烁频率）
            {
                s_BlinkCount = 0;
                // 占空比为0时设置为固定亮度，否则置0
                if(PWM_GetCompare1() == 0)
                {
                    PWM_SetCompare1(g_LedBrightness);
                }
                else
                {
                    PWM_SetCompare1(0);
                }
            }
        }

        TIM_ClearITPendingBit(TIM2, TIM_IT_Update);  // 清除中断挂起位
    }
}
