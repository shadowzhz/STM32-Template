/**
  ******************************************************************************
  * @file    stm32f10x_conf.h
  * @brief   STM32F10x 标准外设库 (SPL) 配置文件。
  *          集中包含各外设驱动头文件并配置 assert_param 参数断言宏。
  ******************************************************************************
  */

#ifndef __STM32F10x_CONF_H
#define __STM32F10x_CONF_H

/* 外设驱动头文件包含（按需注释可减少编译耗时） */
#include "stm32f10x_adc.h"      /* 模数转换器 (ADC) */
#include "stm32f10x_bkp.h"      /* 备份寄存器 (BKP) */
#include "stm32f10x_can.h"      /* CAN 总线控制器 */
#include "stm32f10x_cec.h"      /* HDMI-CEC 总线接口 */
#include "stm32f10x_crc.h"      /* 硬件 CRC 校验单元 */
#include "stm32f10x_dac.h"      /* 数模转换器 (DAC) */
#include "stm32f10x_dbgmcu.h"   /* 调试 MCU 支持模块 */
#include "stm32f10x_dma.h"      /* DMA 控制器 */
#include "stm32f10x_exti.h"     /* 外部中断/事件控制器 (EXTI) */
#include "stm32f10x_flash.h"    /* 片上 Flash 存储器控制 */
#include "stm32f10x_fsmc.h"     /* 灵活静态存储控制器 (FSMC) */
#include "stm32f10x_gpio.h"     /* 通用输入输出端口 (GPIO) */
#include "stm32f10x_i2c.h"      /* I2C 总线接口 */
#include "stm32f10x_iwdg.h"     /* 独立看门狗 (IWDG) */
#include "stm32f10x_pwr.h"      /* 电源控制 (PWR) */
#include "stm32f10x_rcc.h"      /* 复位和时钟控制 (RCC) */
#include "stm32f10x_rtc.h"      /* 实时时钟 (RTC) */
#include "stm32f10x_sdio.h"     /* SDIO 接口 */
#include "stm32f10x_spi.h"      /* SPI 总线接口 */
#include "stm32f10x_tim.h"      /* 定时器 (TIM) */
#include "stm32f10x_usart.h"    /* 通用同步异步收发器 (USART) */
#include "stm32f10x_wwdg.h"     /* 窗口看门狗 (WWDG) */
#include "misc.h"               /* NVIC 与 SysTick 等内核杂项函数 */

/**
  * @brief  参数断言检查宏（当前默认关闭，展开为空操作）。
  *         如需启用，请改为调用 assert_failed((uint8_t *)__FILE__, __LINE__) 并实现该函数。
  */
#define assert_param(expr) ((void)0U)

#endif
