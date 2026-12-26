/**
  ******************************************************************************
  * @file    stm32f4xx_conf.h
  * @brief   STM32F4xx 标准外设库 (SPL) 配置文件。
  *          集中包含各外设驱动头文件并配置 assert_param 参数断言宏。
  ******************************************************************************
  */

#ifndef __STM32F4xx_CONF_H
#define __STM32F4xx_CONF_H

/* 外设驱动头文件包含（按需注释可减少编译耗时） */
#include "stm32f4xx_adc.h"      /* 模数转换器 (ADC) */
#include "stm32f4xx_can.h"      /* CAN 总线控制器 */
#include "stm32f4xx_crc.h"      /* 硬件 CRC 校验单元 */
#include "stm32f4xx_cryp.h"     /* 硬件加密处理器 (CRYP) */
#include "stm32f4xx_dac.h"      /* 数模转换器 (DAC) */
#include "stm32f4xx_dbgmcu.h"   /* 调试 MCU 支持模块 */
#include "stm32f4xx_dcmi.h"     /* 数字摄像头接口 (DCMI) */
#include "stm32f4xx_dma.h"      /* DMA 控制器 */
#include "stm32f4xx_exti.h"     /* 外部中断/事件控制器 (EXTI) */
#include "stm32f4xx_flash.h"    /* 片上 Flash 存储器控制 */
#include "stm32f4xx_fsmc.h"     /* 灵活静态存储控制器 (FSMC) */
#include "stm32f4xx_gpio.h"     /* 通用输入输出端口 (GPIO) */
#include "stm32f4xx_hash.h"     /* 硬件哈希处理器 (HASH) */
#include "stm32f4xx_i2c.h"      /* I2C 总线接口 */
#include "stm32f4xx_iwdg.h"     /* 独立看门狗 (IWDG) */
#include "stm32f4xx_pwr.h"      /* 电源控制 (PWR) */
#include "stm32f4xx_rcc.h"      /* 复位和时钟控制 (RCC) */
#include "stm32f4xx_rng.h"      /* 真随机数发生器 (RNG) */
#include "stm32f4xx_rtc.h"      /* 实时时钟 (RTC) */
#include "stm32f4xx_sdio.h"     /* SDIO 接口 */
#include "stm32f4xx_spi.h"      /* SPI 总线接口 */
#include "stm32f4xx_syscfg.h"   /* 系统配置控制器 (SYSCFG) */
#include "stm32f4xx_tim.h"      /* 定时器 (TIM) */
#include "stm32f4xx_usart.h"    /* 通用同步异步收发器 (USART) */
#include "stm32f4xx_wwdg.h"     /* 窗口看门狗 (WWDG) */
#include "misc.h"               /* NVIC 与 SysTick 等内核杂项函数 */

/**
  * @brief  参数断言检查宏（受 USE_FULL_ASSERT 开关控制）。
  *         启用时，若 expr 为假则调用 assert_failed 报告出错源文件与行号；
  *         未启用时展开为空操作，零运行时开销。
  */
#ifdef USE_FULL_ASSERT
  #define assert_param(expr) ((expr) ? (void)0 : assert_failed((uint8_t *)__FILE__, __LINE__))
  void assert_failed(uint8_t* file, uint32_t line);
#else
  #define assert_param(expr) ((void)0)
#endif

#endif /* __STM32F4xx_CONF_H */
