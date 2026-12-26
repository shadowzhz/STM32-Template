/**
  ******************************************************************************
  * @file    stm32f1xx_hal_conf.h
  * @brief   HAL 库配置文件（手工维护，不使用 CubeMX）。
  *          基于 Libraries/STM32F1xx_HAL_Driver/Inc/stm32f1xx_hal_conf_template.h
  *
  *          启用某个外设模块: 取消对应 HAL_XXX_MODULE_ENABLED 的注释即可,
  *          源文件已经在 Makefile 里全量编译, 不需要改动 Makefile。
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __STM32F1xx_HAL_CONF_H
#define __STM32F1xx_HAL_CONF_H

#ifdef __cplusplus
extern "C" {
#endif

/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/

/* ########################## Module Selection ############################## */
/**
  * @brief 模块使能开关：用到哪个外设就取消注释哪个宏；未启用的驱动模块会被链接器自动裁剪
  */
#define HAL_MODULE_ENABLED          /* 核心基础库 (必开，提供 SysTick 时基与底层延时) */
/* #define HAL_ADC_MODULE_ENABLED */ /* 模数转换：采集电位器、光敏/热敏电阻等模拟量电压 */
/* #define HAL_CAN_MODULE_ENABLED */ /* CAN 总线通信：车载通信、工业现场通信 */
/* #define HAL_CAN_LEGACY_MODULE_ENABLED */
/* #define HAL_CEC_MODULE_ENABLED */
#define HAL_CORTEX_MODULE_ENABLED   /* Cortex 内核驱动 (必开，NVIC 中断与 SysTick 控制) */
/* #define HAL_CRC_MODULE_ENABLED */ /* 硬件 CRC 校验计算 */
/* #define HAL_DAC_MODULE_ENABLED */ /* 数模转换：输出模拟电压波形（大容量 F103 芯片支持） */
#define HAL_DMA_MODULE_ENABLED      /* DMA 控制器 (必开，高速免 CPU 数据自动搬运) */
/* #define HAL_ETH_MODULE_ENABLED */ /* 以太网驱动（仅互联型 F107 支持） */
#define HAL_EXTI_MODULE_ENABLED     /* 外部中断线 (必开，按键中断、边沿触发唤醒) */
#define HAL_FLASH_MODULE_ENABLED    /* 片上 Flash 驱动 (必开，读写芯片内部 Flash 掉电存储) */
#define HAL_GPIO_MODULE_ENABLED     /* GPIO 通用输入输出 (必开，LED、按键、各种控制) */
/* #define HAL_HCD_MODULE_ENABLED */
/* #define HAL_I2C_MODULE_ENABLED */ /* I2C 总线：连接 OLED 屏、MPU6050 陀螺仪、AT24C02 EEPROM */
/* #define HAL_I2S_MODULE_ENABLED */ /* I2S 音频接口 */
/* #define HAL_IRDA_MODULE_ENABLED*/ /* 红外通信驱动 */
/* #define HAL_IWDG_MODULE_ENABLED*/ /* 独立看门狗：防止主程序死锁或跑飞 */
/* #define HAL_NAND_MODULE_ENABLED*/
/* #define HAL_NOR_MODULE_ENABLED */
/* #define HAL_PCCARD_MODULE_ENABLED */
/* #define HAL_PCD_MODULE_ENABLED */ /* USB 设备模式驱动（模拟虚拟串口、HID 鼠标键盘） */
/* #define HAL_PWR_MODULE_ENABLED */ /* 电源控制：进入低功耗休眠、解开备份域 BKP 写保护 */
#define HAL_RCC_MODULE_ENABLED      /* 时钟复位控制 (必开，PLL 72MHz 系统主频初始化) */
/* #define HAL_RTC_MODULE_ENABLED */ /* 实时时钟：掉电走时、日历与定时闹钟唤醒 */
/* #define HAL_SD_MODULE_ENABLED  */ /* SDIO 接口：读取 MicroSD 存储卡（大容量芯片支持） */
/* #define HAL_SMARTCARD_MODULE_ENABLED */
/* #define HAL_SPI_MODULE_ENABLED */ /* SPI 总线：高速驱动 TFT 彩屏、W25Q64 Flash、NRF24L01 无线 */
/* #define HAL_SRAM_MODULE_ENABLED*/
/* #define HAL_TIM_MODULE_ENABLED */ /* 定时器驱动：定时中断、PWM 调速/调光、输入捕获测量脉宽 */
#define HAL_UART_MODULE_ENABLED     /* 异步串口驱动：printf 日志打印、上位机通信、蓝牙通信 */
/* #define HAL_USART_MODULE_ENABLED */
/* #define HAL_WWDG_MODULE_ENABLED*/ /* 窗口看门狗 */
/* #define HAL_MMC_MODULE_ENABLED */

/* ########################## 晶振参数适配 ####################*/
/**
  * @brief 配置应用程序使用的外部高速晶振 (HSE) 频率。
  *        当 HSE 直接或通过 PLL 作为系统时钟源时，RCC HAL 模块用此值计算系统频率。
  */
#if !defined  (HSE_VALUE)
#define HSE_VALUE    8000000U /*!< 外部高速晶振频率(Hz)。淘宝常见 BluePill 核心板固定为 8MHz (8000000U) */
#endif /* HSE_VALUE */

#if !defined  (HSE_STARTUP_TIMEOUT)
#define HSE_STARTUP_TIMEOUT    100U      /*!< HSE 外部晶振起振超时时限（毫秒） */
#endif /* HSE_STARTUP_TIMEOUT */

/**
  * @brief 内部高速振荡器 (HSI) 频率值。
  *        当 HSI 直接或通过 PLL 作为系统时钟源时，RCC HAL 模块用此值计算系统频率。
  */
#if !defined  (HSI_VALUE)
#define HSI_VALUE              8000000U  /*!< 内部高速振荡器频率 (Hz) */
#endif /* HSI_VALUE */

/**
  * @brief 内部低速振荡器 (LSI) 典型频率值。
  */
#if !defined  (LSI_VALUE)
#define LSI_VALUE               40000U     /*!< LSI 典型频率 (Hz) */
#endif /* LSI_VALUE */                     /*!< 内部低速振荡器频率 (Hz)，实际值可能随电压和温度变化而波动。 */
/**
  * @brief 外部低速晶振 (LSE) 频率值。
  *        UART、RTC HAL 模块用此值计算相关时钟频率。
  */
#if !defined  (LSE_VALUE)
#define LSE_VALUE               32768U    /*!< 外部低速晶振频率 (Hz) */
#endif /* LSE_VALUE */

#if !defined  (LSE_STARTUP_TIMEOUT)
#define LSE_STARTUP_TIMEOUT    5000U     /*!< LSE 外部低速晶振起振超时时限（毫秒） */
#endif /* LSE_STARTUP_TIMEOUT */

/* ########################### 系统基础配置 ######################### */
/**
  * @brief HAL 系统级配置项
  */
#define  VDD_VALUE                    3300U /*!< 芯片供电电压（mV） */
#define  TICK_INT_PRIORITY            0x0FU /*!< SysTick 滴答时基中断优先级（固定设为 15，即最低优先级）。注意：严禁在其他中断中调用 HAL_Delay()！ */
#define  USE_RTOS                     0U    /*!< 是否使用 RTOS（0：裸机，1：启用 RTOS 支持） */
#define  PREFETCH_ENABLE              1U    /*!< 使能 Flash 预取缓冲区（72MHz 主频下建议开启以提升取指效率） */

#define  USE_HAL_ADC_REGISTER_CALLBACKS         0U /* ADC 动态回调注册禁用       */
#define  USE_HAL_CAN_REGISTER_CALLBACKS         0U /* CAN 动态回调注册禁用       */
#define  USE_HAL_CEC_REGISTER_CALLBACKS         0U /* CEC 动态回调注册禁用       */
#define  USE_HAL_DAC_REGISTER_CALLBACKS         0U /* DAC 动态回调注册禁用       */
#define  USE_HAL_HCD_REGISTER_CALLBACKS         0U /* HCD 动态回调注册禁用       */
#define  USE_HAL_I2C_REGISTER_CALLBACKS         0U /* I2C 动态回调注册禁用       */
#define  USE_HAL_I2S_REGISTER_CALLBACKS         0U /* I2S 动态回调注册禁用       */
#define  USE_HAL_MMC_REGISTER_CALLBACKS         0U /* MMC 动态回调注册禁用       */
#define  USE_HAL_NAND_REGISTER_CALLBACKS        0U /* NAND 动态回调注册禁用      */
#define  USE_HAL_NOR_REGISTER_CALLBACKS         0U /* NOR 动态回调注册禁用       */
#define  USE_HAL_PCCARD_REGISTER_CALLBACKS      0U /* PCCARD 动态回调注册禁用    */
#define  USE_HAL_PCD_REGISTER_CALLBACKS         0U /* PCD 动态回调注册禁用       */
#define  USE_HAL_RTC_REGISTER_CALLBACKS         0U /* RTC 动态回调注册禁用       */
#define  USE_HAL_SD_REGISTER_CALLBACKS          0U /* SD 动态回调注册禁用        */
#define  USE_HAL_SMARTCARD_REGISTER_CALLBACKS   0U /* SMARTCARD 动态回调注册禁用 */
#define  USE_HAL_IRDA_REGISTER_CALLBACKS        0U /* IRDA 动态回调注册禁用      */
#define  USE_HAL_SRAM_REGISTER_CALLBACKS        0U /* SRAM 动态回调注册禁用      */
#define  USE_HAL_SPI_REGISTER_CALLBACKS         0U /* SPI 动态回调注册禁用       */
#define  USE_HAL_TIM_REGISTER_CALLBACKS         0U /* TIM 动态回调注册禁用       */
#define  USE_HAL_UART_REGISTER_CALLBACKS        0U /* UART 动态回调注册禁用      */
#define  USE_HAL_USART_REGISTER_CALLBACKS       0U /* USART 动态回调注册禁用     */
#define  USE_HAL_WWDG_REGISTER_CALLBACKS        0U /* WWDG 动态回调注册禁用      */

/* ########################## 断言开关选择 ############################## */
/**
  * @brief 取消下面这行注释即可展开 HAL 驱动代码中的 "assert_param" 参数检查宏
  */
/* #define USE_FULL_ASSERT    1U */

/* ################## SPI 外设配置 ########################## */

/* CRC 特性开关：用于在 HAL SPI 驱动内部启用或关闭 CRC 校验代码
 * 设为 1：驱动中包含 CRC 相关代码
 * 设为 0：从驱动中裁剪移除 CRC 相关代码
 */

#define USE_SPI_CRC                     1U

/* Includes ------------------------------------------------------------------*/
/**
  * @brief 按模块开关自动包含对应外设头文件
  */

#ifdef HAL_RCC_MODULE_ENABLED
#include "stm32f1xx_hal_rcc.h"
#endif /* HAL_RCC_MODULE_ENABLED */

#ifdef HAL_GPIO_MODULE_ENABLED
#include "stm32f1xx_hal_gpio.h"
#endif /* HAL_GPIO_MODULE_ENABLED */

#ifdef HAL_EXTI_MODULE_ENABLED
#include "stm32f1xx_hal_exti.h"
#endif /* HAL_EXTI_MODULE_ENABLED */

#ifdef HAL_DMA_MODULE_ENABLED
#include "stm32f1xx_hal_dma.h"
#endif /* HAL_DMA_MODULE_ENABLED */

#ifdef HAL_CAN_MODULE_ENABLED
#include "stm32f1xx_hal_can.h"
#endif /* HAL_CAN_MODULE_ENABLED */

#ifdef HAL_CAN_LEGACY_MODULE_ENABLED
  #include "Legacy/stm32f1xx_hal_can_legacy.h"
#endif /* HAL_CAN_LEGACY_MODULE_ENABLED */

#ifdef HAL_CEC_MODULE_ENABLED
#include "stm32f1xx_hal_cec.h"
#endif /* HAL_CEC_MODULE_ENABLED */

#ifdef HAL_CORTEX_MODULE_ENABLED
#include "stm32f1xx_hal_cortex.h"
#endif /* HAL_CORTEX_MODULE_ENABLED */

#ifdef HAL_ADC_MODULE_ENABLED
#include "stm32f1xx_hal_adc.h"
#endif /* HAL_ADC_MODULE_ENABLED */

#ifdef HAL_CRC_MODULE_ENABLED
#include "stm32f1xx_hal_crc.h"
#endif /* HAL_CRC_MODULE_ENABLED */

#ifdef HAL_DAC_MODULE_ENABLED
#include "stm32f1xx_hal_dac.h"
#endif /* HAL_DAC_MODULE_ENABLED */

#ifdef HAL_FLASH_MODULE_ENABLED
#include "stm32f1xx_hal_flash.h"
#endif /* HAL_FLASH_MODULE_ENABLED */

#ifdef HAL_SRAM_MODULE_ENABLED
#include "stm32f1xx_hal_sram.h"
#endif /* HAL_SRAM_MODULE_ENABLED */

#ifdef HAL_NOR_MODULE_ENABLED
#include "stm32f1xx_hal_nor.h"
#endif /* HAL_NOR_MODULE_ENABLED */

#ifdef HAL_I2C_MODULE_ENABLED
#include "stm32f1xx_hal_i2c.h"
#endif /* HAL_I2C_MODULE_ENABLED */

#ifdef HAL_I2S_MODULE_ENABLED
#include "stm32f1xx_hal_i2s.h"
#endif /* HAL_I2S_MODULE_ENABLED */

#ifdef HAL_IWDG_MODULE_ENABLED
#include "stm32f1xx_hal_iwdg.h"
#endif /* HAL_IWDG_MODULE_ENABLED */

#ifdef HAL_PWR_MODULE_ENABLED
#include "stm32f1xx_hal_pwr.h"
#endif /* HAL_PWR_MODULE_ENABLED */

#ifdef HAL_RTC_MODULE_ENABLED
#include "stm32f1xx_hal_rtc.h"
#endif /* HAL_RTC_MODULE_ENABLED */

#ifdef HAL_PCCARD_MODULE_ENABLED
#include "stm32f1xx_hal_pccard.h"
#endif /* HAL_PCCARD_MODULE_ENABLED */

#ifdef HAL_SD_MODULE_ENABLED
#include "stm32f1xx_hal_sd.h"
#endif /* HAL_SD_MODULE_ENABLED */

#ifdef HAL_NAND_MODULE_ENABLED
#include "stm32f1xx_hal_nand.h"
#endif /* HAL_NAND_MODULE_ENABLED */

#ifdef HAL_SPI_MODULE_ENABLED
#include "stm32f1xx_hal_spi.h"
#endif /* HAL_SPI_MODULE_ENABLED */

#ifdef HAL_TIM_MODULE_ENABLED
#include "stm32f1xx_hal_tim.h"
#endif /* HAL_TIM_MODULE_ENABLED */

#ifdef HAL_UART_MODULE_ENABLED
#include "stm32f1xx_hal_uart.h"
#endif /* HAL_UART_MODULE_ENABLED */

#ifdef HAL_USART_MODULE_ENABLED
#include "stm32f1xx_hal_usart.h"
#endif /* HAL_USART_MODULE_ENABLED */

#ifdef HAL_IRDA_MODULE_ENABLED
#include "stm32f1xx_hal_irda.h"
#endif /* HAL_IRDA_MODULE_ENABLED */

#ifdef HAL_SMARTCARD_MODULE_ENABLED
#include "stm32f1xx_hal_smartcard.h"
#endif /* HAL_SMARTCARD_MODULE_ENABLED */

#ifdef HAL_WWDG_MODULE_ENABLED
#include "stm32f1xx_hal_wwdg.h"
#endif /* HAL_WWDG_MODULE_ENABLED */

#ifdef HAL_PCD_MODULE_ENABLED
#include "stm32f1xx_hal_pcd.h"
#endif /* HAL_PCD_MODULE_ENABLED */

#ifdef HAL_HCD_MODULE_ENABLED
#include "stm32f1xx_hal_hcd.h"
#endif /* HAL_HCD_MODULE_ENABLED */

#ifdef HAL_MMC_MODULE_ENABLED
#include "stm32f1xx_hal_mmc.h"
#endif /* HAL_MMC_MODULE_ENABLED */

/* Exported macro ------------------------------------------------------------*/
#ifdef  USE_FULL_ASSERT
/**
  * @brief  assert_param 宏用于函数参数合法性检查。
  * @param  expr 若 expr 为假，则调用 assert_failed 函数报告出错源文件名及行号；
  *         若 expr 为真，则无返回值且继续执行。
  * @retval None
  */
#define assert_param(expr) ((expr) ? (void)0U : assert_failed((uint8_t *)__FILE__, __LINE__))
/* Exported functions ------------------------------------------------------- */
void assert_failed(uint8_t* file, uint32_t line);
#else
#define assert_param(expr) ((void)0U)
#endif /* USE_FULL_ASSERT */


#ifdef __cplusplus
}
#endif

#endif /* __STM32F1xx_HAL_CONF_H */
