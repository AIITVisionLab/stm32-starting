#include "stm32f10x.h"
#include "Delay.h"

uint8_t Key_Num = 0;  // 全局按键值（1=KEY1，2=KEY2，0=无按键）

/**
 * @brief  按键初始化
 * @note   PC13(KEY1)、PA2(KEY2)配置为上拉输入
 * @硬件   PC13 - 主模式切换键，PA2 - 子模式切换键
 */
void Key_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    /* 开启GPIOA、GPIOC时钟 */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOC, ENABLE);

    /* 配置PA2为上拉输入（KEY2） */
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;        // 上拉输入
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;            // PA2引脚
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;    // 50MHz速度
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    /* 配置PC13为上拉输入（KEY1） */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;           // PC13引脚
    GPIO_Init(GPIOC, &GPIO_InitStructure);
}

/**
 * @brief  读取按键实时状态
 * @retval 0=无按键，1=PC13(KEY1按下)，2=PA2(KEY2按下)
 */
static uint8_t Key_GetState(void)  // 静态函数，仅本文件调用
{
    if(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_2) == RESET)
    {
        return 2;  // PA2(KEY2)按下
    }
    if(GPIO_ReadInputDataBit(GPIOC, GPIO_Pin_13) == RESET)
    {
        return 1;  // PC13(KEY1)按下
    }
    return 0;      // 无按键
}

/**
 * @brief  按键消抖状态机（TIM2中断1ms调用）
 * @note   20ms消抖，检测按键释放沿触发
 */
void Key_Tick(void)
{
    static uint8_t Count = 0;      // 消抖计数器
    static uint8_t CurrState = 0;  // 当前按键状态
    static uint8_t PrevState = 0;  // 上一次按键状态

    Count++;
    if(Count >= 20)  // 每20ms检测一次按键状态
    {
        Count = 0;
        PrevState = CurrState;                  // 保存上一次状态
        CurrState = Key_GetState();             // 读取当前状态

        /* 按键释放沿触发：当前无按键，上一次有按键 */
        if(CurrState == 0 && PrevState != 0)
        {
            Key_Num = PrevState;  // 赋值按键值
        }
    }
}

/**
 * @brief  获取按键值
 * @retval 1=KEY1，2=KEY2，0=无按键（读取后清空）
 */
uint8_t Key_GetNum(void)
{
    uint8_t Temp = Key_Num;
    Key_Num = 0;  // 清空按键值，避免重复触发
    return Temp;
}
