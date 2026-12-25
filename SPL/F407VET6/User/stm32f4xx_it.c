#include "stm32f4xx_it.h"

/******************************************************************************/
/* Cortex-M4 处理器异常                                                       */
/******************************************************************************/

void NMI_Handler(void)
{
}

/**
  * @brief  硬件故障异常（HardFault）处理程序
  * @note   常见排查方向：空指针/野指针、栈溢出、数组越界、访问未开时钟的外设或 CCMRAM 被 DMA 访问。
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

void SysTick_Handler(void)
{
}

/******************************************************************************/
/* STM32F4xx 外设中断服务函数（需使用时取消注释）                              */
/******************************************************************************/

/*
void USART1_IRQHandler(void)
{
    if (USART_GetITStatus(USART1, USART_IT_RXNE) != RESET)
    {
        uint16_t ch = USART_ReceiveData(USART1);
        (void)ch;
        USART_ClearITPendingBit(USART1, USART_IT_RXNE);
    }
}
*/
