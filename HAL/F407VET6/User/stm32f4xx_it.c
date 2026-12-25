#include "stm32f4xx_it.h"

extern void HAL_IncTick(void);

/******************************************************************************/
/* Cortex-M4 处理器异常                                                       */
/******************************************************************************/

void NMI_Handler(void)
{
}

/**
  * @brief  硬件故障异常（HardFault）处理程序
  * @note   常见排查方向：空指针/野指针、局部数组过大导致栈溢出、数组越界、访问未开时钟的外设或 CCMRAM 被 DMA 访问。
  */
void HardFault_Handler(void)
{
    while (1)
    {
    }
}

void MemManage_Handler(void)
{
    while (1)
    {
    }
}

void BusFault_Handler(void)
{
    while (1)
    {
    }
}

void UsageFault_Handler(void)
{
    while (1)
    {
    }
}

void SVC_Handler(void)
{
}

void DebugMon_Handler(void)
{
}

void PendSV_Handler(void)
{
}

/******************************************************************************/
/* 外设中断                                                                   */
/******************************************************************************/

/**
  * @brief  HAL 时基: HAL_Init() 默认把 SysTick 配成 1ms 中断,
  *         这里必须递增 uwTick, HAL_Delay() 才能工作
  */
void SysTick_Handler(void)
{
    HAL_IncTick();
}

/* 常用外设中断服务函数模板（需使用时取消注释）:
 *
 * extern UART_HandleTypeDef huart1;
 * void USART1_IRQHandler(void)
 * {
 *     HAL_UART_IRQHandler(&huart1);
 * }
 *
 * extern TIM_HandleTypeDef htim2;
 * void TIM2_IRQHandler(void)
 * {
 *     HAL_TIM_IRQHandler(&htim2);
 * }
 */
