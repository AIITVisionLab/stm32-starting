#include "stm32f10x.h"

/**
 * @brief  TIM1 PWM初始化函数
 * @note   配置PA8(TIM1_CH1)为PWM输出，用于控制LED亮度
 * @param  无
 * @retval 无
 * @硬件   PA8 - TIM1_CH1 (PWM输出引脚)
 * @时序   PWM频率：1kHz (72MHz/720/100)，占空比分辨率：0~99%
 */
void PWM_Init(void)
{
    // 定义外设初始化结构体
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
    TIM_OCInitTypeDef TIM_OCInitStructure;
    GPIO_InitTypeDef GPIO_InitStructure;

    /* 1. 开启外设时钟 */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1 | RCC_APB2Periph_GPIOA, ENABLE);

    /* 2. 配置GPIO引脚：PA8为复用推挽输出 */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8;          // PWM输出引脚
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;    // 复用推挽模式
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;  // GPIO速度50MHz
    GPIO_Init(GPIOA, &GPIO_InitStructure);             // 初始化GPIOA

    /* 3. 配置TIM1时钟源为内部时钟 */
    TIM_InternalClockConfig(TIM1);

    /* 4. 配置TIM1时基单元 */
    TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;    // 时钟分频：1分频
    TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;// 计数模式：向上计数
    TIM_TimeBaseInitStructure.TIM_Period = 100 - 1;                // 自动重装值：99（占空比分母）
    TIM_TimeBaseInitStructure.TIM_Prescaler = 720 - 1;             // 预分频器：719（72MHz/720=100kHz）
    TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;           // 重复计数器：0（高级定时器专用）
    TIM_TimeBaseInit(TIM1, &TIM_TimeBaseInitStructure);            // 初始化时基单元

    /* 5. 配置TIM1_CH1输出比较（PWM模式） */
    TIM_OCStructInit(&TIM_OCInitStructure);                        // 初始化输出比较结构体
    TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;              // PWM模式1：CNT < CCR时输出有效电平
    TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;      // 输出极性：高电平有效
    TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;  // 输出使能
    TIM_OCInitStructure.TIM_Pulse = 0;                             // 初始占空比：0%（LED灭）
    TIM_OC1Init(TIM1, &TIM_OCInitStructure);                       // 初始化CH1通道

    /* 6. 使能PWM相关功能 */
    TIM_OC1PreloadConfig(TIM1, TIM_OCPreload_Enable);  // 使能CH1预装载寄存器（PWM必须）
    TIM_CtrlPWMOutputs(TIM1, ENABLE);                  // 使能高级定时器主输出（TIM1/TIM8专用）
    TIM_Cmd(TIM1, ENABLE);                             // 使能TIM1定时器
}

/**
 * @brief  设置TIM1_CH1的PWM占空比
 * @note   占空比范围被限制在0~99%，超出范围会自动修正
 * @param  Compare: 占空比数值（0~99）
 * @retval 无
 */
void PWM_SetCompare1(uint16_t Compare)
{
    if(Compare > 99)  // 占空比上限保护
    {
        Compare = 99;
    }
    TIM_SetCompare1(TIM1, Compare);  // 写入CCR1寄存器设置占空比
}

/**
 * @brief  读取TIM1_CH1当前的PWM占空比
 * @note   用于呼吸灯模式的亮度渐变判断
 * @param  无
 * @retval 当前占空比数值（0~99）
 */
uint16_t PWM_GetCompare1(void)
{
    return TIM_GetCapture1(TIM1);  // 读取CCR1寄存器值
}
