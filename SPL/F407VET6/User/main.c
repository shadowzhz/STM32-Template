#include "stm32f4xx.h"
#include "stm32f4xx_it.h"

/* 常见 STM32F407VET6 核心板板载 LED 引脚（低电平点亮）:
 *   黑板(最常见): PA6 / PA7
 *   其他开发板:   PC13 / PE2 / PF9
 */
#define LED_GPIO_CLK  RCC_AHB1Periph_GPIOA
#define LED_GPIO_PORT GPIOA
#define LED_GPIO_PIN  GPIO_Pin_6

static void Delay(volatile uint32_t count)
{
    while (count--)
    {
    }
}

int main(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_AHB1PeriphClockCmd(LED_GPIO_CLK, ENABLE);

    GPIO_InitStructure.GPIO_Pin   = LED_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_NOPULL;

    GPIO_Init(LED_GPIO_PORT, &GPIO_InitStructure);

    GPIO_SetBits(LED_GPIO_PORT, LED_GPIO_PIN);  // LED灭(低电平点亮)

    while (1)
    {
        GPIO_ResetBits(LED_GPIO_PORT, LED_GPIO_PIN);  // LED亮
        Delay(10000000);

        GPIO_SetBits(LED_GPIO_PORT, LED_GPIO_PIN);    // LED灭
        Delay(10000000);
    }
}
