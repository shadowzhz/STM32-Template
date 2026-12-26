/**
  ******************************************************************************
  * @file    stm32f4xx_hal_conf_template.h
  * @author  MCD Application Team
  * @brief   HAL 库配置模板文件（STM32F4xx）。
  *          将此文件复制到应用目录并重命名为 stm32f4xx_hal_conf.h 使用。
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2017 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */ 

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __STM32F4xx_HAL_CONF_H
#define __STM32F4xx_HAL_CONF_H

#ifdef __cplusplus
 extern "C" {
#endif

/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/

/* ########################## Module Selection ############################## */
/**
  * @brief HAL 驱动中需要启用的外设模块列表（取消注释即可开启）
  */
#define HAL_MODULE_ENABLED
/* #define HAL_ADC_MODULE_ENABLED */        /* 模数转换器 (12-bit ADC) */
/* #define HAL_CAN_MODULE_ENABLED */        /* CAN 总线控制器 */
/* #define HAL_CAN_LEGACY_MODULE_ENABLED */
/* #define HAL_CRC_MODULE_ENABLED */        /* 硬件 CRC 校验 */
/* #define HAL_CEC_MODULE_ENABLED */
/* #define HAL_CRYP_MODULE_ENABLED */
/* #define HAL_DAC_MODULE_ENABLED */        /* 数模转换器 (12-bit DAC) */
/* #define HAL_DCMI_MODULE_ENABLED */       /* 数字摄像头接口 (DCMI) */
#define HAL_DMA_MODULE_ENABLED              /* DMA 控制器 (必开，高速免 CPU 数据自动搬运) */
/* #define HAL_DMA2D_MODULE_ENABLED */
/* #define HAL_ETH_MODULE_ENABLED */        /* 以太网 MAC (RMII/MII) */
/* #define HAL_ETH_LEGACY_MODULE_ENABLED */
#define HAL_FLASH_MODULE_ENABLED            /* 片上 Flash 驱动 (必开，含指令/数据缓存与等待周期配置) */
/* #define HAL_NAND_MODULE_ENABLED */
/* #define HAL_NOR_MODULE_ENABLED */
/* #define HAL_PCCARD_MODULE_ENABLED */
/* #define HAL_SRAM_MODULE_ENABLED */       /* FSMC 外部 SRAM / LCD 并口 */
/* #define HAL_SDRAM_MODULE_ENABLED */
/* #define HAL_HASH_MODULE_ENABLED */
#define HAL_GPIO_MODULE_ENABLED             /* GPIO 通用输入输出 (必开，LED、按键、各种控制) */
#define HAL_EXTI_MODULE_ENABLED             /* 外部中断线 (必开，按键中断、边沿触发唤醒) */
/* #define HAL_I2C_MODULE_ENABLED */        /* I2C 总线：OLED、MPU6050、EEPROM */
/* #define HAL_SMBUS_MODULE_ENABLED */
/* #define HAL_I2S_MODULE_ENABLED */        /* I2S 音频接口 */
/* #define HAL_IWDG_MODULE_ENABLED */       /* 独立看门狗 */
/* #define HAL_LTDC_MODULE_ENABLED */
/* #define HAL_DSI_MODULE_ENABLED */
#define HAL_PWR_MODULE_ENABLED              /* 电源控制 (F407 168MHz 需配置 Voltage Scale 1) */
/* #define HAL_QSPI_MODULE_ENABLED */
#define HAL_RCC_MODULE_ENABLED              /* 时钟复位控制 (必开，PLL 168MHz 系统主频初始化) */
/* #define HAL_RNG_MODULE_ENABLED */        /* 硬件真随机数发生器 (RNG) */
/* #define HAL_RTC_MODULE_ENABLED */        /* 实时时钟 (RTC) */
/* #define HAL_SAI_MODULE_ENABLED */
/* #define HAL_SD_MODULE_ENABLED */         /* SDIO 接口：读取 MicroSD 存储卡 */
/* #define HAL_SPI_MODULE_ENABLED */        /* SPI 总线：TFT 彩屏、W25Qxx Flash、无线模块 */
/* #define HAL_TIM_MODULE_ENABLED */        /* 定时器驱动：定时中断、PWM、编码器、输入捕获 */
#define HAL_UART_MODULE_ENABLED             /* 异步串口驱动：printf 日志打印、上位机通信 */
/* #define HAL_USART_MODULE_ENABLED */
/* #define HAL_IRDA_MODULE_ENABLED */
/* #define HAL_SMARTCARD_MODULE_ENABLED */
/* #define HAL_WWDG_MODULE_ENABLED */       /* 窗口看门狗 */
#define HAL_CORTEX_MODULE_ENABLED           /* Cortex-M4 内核驱动 (必开，NVIC 中断优先级、SysTick) */
/* #define HAL_PCD_MODULE_ENABLED */        /* USB OTG 设备模式驱动 (CDC 虚拟串口 / HID) */
/* #define HAL_HCD_MODULE_ENABLED */        /* USB OTG 主机模式驱动 */
/* #define HAL_FMPI2C_MODULE_ENABLED */
/* #define HAL_FMPSMBUS_MODULE_ENABLED */
/* #define HAL_SPDIFRX_MODULE_ENABLED */
/* #define HAL_DFSDM_MODULE_ENABLED */
/* #define HAL_LPTIM_MODULE_ENABLED */
/* #define HAL_MMC_MODULE_ENABLED */

/* ########################## HSE/HSI 晶振参数适配 ##################### */
/**
  * @brief 配置应用程序使用的外部高速晶振 (HSE) 频率。
  *        当 HSE 直接或通过 PLL 作为系统时钟源时，RCC HAL 模块用此值计算系统频率。
  */
#if !defined  (HSE_VALUE)
  #define HSE_VALUE              8000000U  /*!< 外部高速晶振频率(Hz)。常见 F407VET6 核心板为 8MHz；若板载 25MHz 请改此处与 PLL_M */
#endif /* HSE_VALUE */

#if !defined  (HSE_STARTUP_TIMEOUT)
  #define HSE_STARTUP_TIMEOUT    100U      /*!< HSE 外部晶振起振超时时限（毫秒） */
#endif /* HSE_STARTUP_TIMEOUT */

/**
  * @brief 内部高速振荡器 (HSI) 频率值。
  *        当 HSI 直接或通过 PLL 作为系统时钟源时，RCC HAL 模块用此值计算系统频率。
  */
#if !defined  (HSI_VALUE)
  #define HSI_VALUE              16000000U /*!< 内部高速振荡器频率 (Hz) */
#endif /* HSI_VALUE */

/**
  * @brief 内部低速振荡器 (LSI) 典型频率值。
  */
#if !defined  (LSI_VALUE)
 #define LSI_VALUE               32000U    /*!< LSI 典型频率 (Hz) */
#endif /* LSI_VALUE */                     /*!< 内部低速振荡器频率 (Hz)，实际值可能随电压和温度变化而波动。 */
/**
  * @brief 外部低速晶振 (LSE) 频率值。
  */
#if !defined  (LSE_VALUE)
 #define LSE_VALUE               32768U    /*!< 外部低速晶振频率 (Hz) */
#endif /* LSE_VALUE */

#if !defined  (LSE_STARTUP_TIMEOUT)
  #define LSE_STARTUP_TIMEOUT    5000U     /*!< LSE 外部低速晶振起振超时时限（毫秒） */
#endif /* LSE_STARTUP_TIMEOUT */

/**
  * @brief I2S 外设的外部时钟源频率。
  *        I2S HAL 模块用此值计算 I2S 时钟源频率，该时钟直接从 I2S_CKIN 引脚输入。
  */
#if !defined  (EXTERNAL_CLOCK_VALUE)
  #define EXTERNAL_CLOCK_VALUE     12288000U /*!< 外部 I2S 时钟源频率 (Hz) */
#endif /* EXTERNAL_CLOCK_VALUE */

/* 提示：为避免每次更换不同频率 HSE 都修改本文件，可在编译器预处理器宏中直接定义 HSE_VALUE。 */

/* ########################### 系统基础配置 ######################### */
/**
  * @brief HAL 系统级配置项
  */
#define  VDD_VALUE                    3300U /*!< 芯片供电电压（mV） */
#define  TICK_INT_PRIORITY            0x0FU /*!< SysTick 滴答时基中断优先级（默认设为 15，最低优先级） */
#define  USE_RTOS                     0U    /*!< 是否使用 RTOS（0：裸机，1：启用 RTOS 支持） */
#define  PREFETCH_ENABLE              1U    /*!< Flash 预取缓冲使能（F407 运行于 168MHz 需 5WS 等待周期，开启预取可显著降低取指延迟） */
#define  INSTRUCTION_CACHE_ENABLE     1U    /*!< Flash 指令缓存 I-Cache 使能（168MHz 下强烈建议开启以提升代码执行效率） */
#define  DATA_CACHE_ENABLE            1U    /*!< Flash 数据缓存 D-Cache 使能（168MHz 下强烈建议开启以加速常量表与数据读取） */

#define  USE_HAL_ADC_REGISTER_CALLBACKS         0U /* ADC 动态回调注册禁用       */
#define  USE_HAL_CAN_REGISTER_CALLBACKS         0U /* CAN 动态回调注册禁用       */
#define  USE_HAL_CEC_REGISTER_CALLBACKS         0U /* CEC 动态回调注册禁用       */
#define  USE_HAL_CRYP_REGISTER_CALLBACKS        0U /* CRYP 动态回调注册禁用      */
#define  USE_HAL_DAC_REGISTER_CALLBACKS         0U /* DAC 动态回调注册禁用       */
#define  USE_HAL_DCMI_REGISTER_CALLBACKS        0U /* DCMI 动态回调注册禁用      */
#define  USE_HAL_DFSDM_REGISTER_CALLBACKS       0U /* DFSDM 动态回调注册禁用     */
#define  USE_HAL_DMA2D_REGISTER_CALLBACKS       0U /* DMA2D 动态回调注册禁用     */
#define  USE_HAL_DSI_REGISTER_CALLBACKS         0U /* DSI 动态回调注册禁用       */
#define  USE_HAL_ETH_REGISTER_CALLBACKS         0U /* ETH 动态回调注册禁用       */
#define  USE_HAL_HASH_REGISTER_CALLBACKS        0U /* HASH 动态回调注册禁用      */
#define  USE_HAL_HCD_REGISTER_CALLBACKS         0U /* HCD 动态回调注册禁用       */
#define  USE_HAL_I2C_REGISTER_CALLBACKS         0U /* I2C 动态回调注册禁用       */
#define  USE_HAL_FMPI2C_REGISTER_CALLBACKS      0U /* FMPI2C 动态回调注册禁用    */
#define  USE_HAL_FMPSMBUS_REGISTER_CALLBACKS    0U /* FMPSMBUS 动态回调注册禁用  */
#define  USE_HAL_I2S_REGISTER_CALLBACKS         0U /* I2S 动态回调注册禁用       */
#define  USE_HAL_IRDA_REGISTER_CALLBACKS        0U /* IRDA 动态回调注册禁用      */
#define  USE_HAL_LPTIM_REGISTER_CALLBACKS       0U /* LPTIM 动态回调注册禁用     */
#define  USE_HAL_LTDC_REGISTER_CALLBACKS        0U /* LTDC 动态回调注册禁用      */
#define  USE_HAL_MMC_REGISTER_CALLBACKS         0U /* MMC 动态回调注册禁用       */
#define  USE_HAL_NAND_REGISTER_CALLBACKS        0U /* NAND 动态回调注册禁用      */
#define  USE_HAL_NOR_REGISTER_CALLBACKS         0U /* NOR 动态回调注册禁用       */
#define  USE_HAL_PCCARD_REGISTER_CALLBACKS      0U /* PCCARD 动态回调注册禁用    */
#define  USE_HAL_PCD_REGISTER_CALLBACKS         0U /* PCD 动态回调注册禁用       */
#define  USE_HAL_QSPI_REGISTER_CALLBACKS        0U /* QSPI 动态回调注册禁用      */
#define  USE_HAL_RNG_REGISTER_CALLBACKS         0U /* RNG 动态回调注册禁用       */
#define  USE_HAL_RTC_REGISTER_CALLBACKS         0U /* RTC 动态回调注册禁用       */
#define  USE_HAL_SAI_REGISTER_CALLBACKS         0U /* SAI 动态回调注册禁用       */
#define  USE_HAL_SD_REGISTER_CALLBACKS          0U /* SD 动态回调注册禁用        */
#define  USE_HAL_SMARTCARD_REGISTER_CALLBACKS   0U /* SMARTCARD 动态回调注册禁用 */
#define  USE_HAL_SDRAM_REGISTER_CALLBACKS       0U /* SDRAM 动态回调注册禁用     */
#define  USE_HAL_SRAM_REGISTER_CALLBACKS        0U /* SRAM 动态回调注册禁用      */
#define  USE_HAL_SPDIFRX_REGISTER_CALLBACKS     0U /* SPDIFRX 动态回调注册禁用   */
#define  USE_HAL_SMBUS_REGISTER_CALLBACKS       0U /* SMBUS 动态回调注册禁用     */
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

/* ################## 以太网外设配置 ##################### */

/* 第 1 部分：以太网外设配置 */

/* MAC 地址：MAC_ADDR0:MAC_ADDR1:MAC_ADDR2:MAC_ADDR3:MAC_ADDR4:MAC_ADDR5 */
#define MAC_ADDR0   2U
#define MAC_ADDR1   0U
#define MAC_ADDR2   0U
#define MAC_ADDR3   0U
#define MAC_ADDR4   0U
#define MAC_ADDR5   0U

/* 以太网驱动收发缓冲区大小与数量定义 */
#define ETH_RX_BUF_SIZE                1528U               /* 以太网接收缓冲区最大字节数 */
#define ETH_TX_BUF_SIZE                1528U               /* 以太网发送缓冲区最大字节数 */
#define ETH_RXBUFNB                    4U                  /* 4 个大小为 ETH_RX_BUF_SIZE 的接收缓冲区 */
#define ETH_TXBUFNB                    4U                  /* 4 个大小为 ETH_TX_BUF_SIZE 的发送缓冲区 */

/* 第 2 部分：PHY 芯片配置 */

/* DP83848 PHY 地址 */
#define DP83848_PHY_ADDRESS             0x01U
/* PHY 复位延时（基于 1 ms SysTick 中断） */
#define PHY_RESET_DELAY                 0x000000FFU
/* PHY 配置延时 */
#define PHY_CONFIG_DELAY                0x00000FFFU

#define PHY_READ_TO                     0x0000FFFFU        /* PHY 读寄存器超时计数 */
#define PHY_WRITE_TO                    0x0000FFFFU        /* PHY 写寄存器超时计数 */

/* 第 3 部分：通用 PHY 寄存器 */

#define PHY_BCR                         ((uint16_t)0x0000)  /*!< 收发器基本控制寄存器 */
#define PHY_BSR                         ((uint16_t)0x0001)  /*!< 收发器基本状态寄存器 */

#define PHY_RESET                       ((uint16_t)0x8000)  /*!< PHY 复位 */
#define PHY_LOOPBACK                    ((uint16_t)0x4000)  /*!< 选择回环模式 */
#define PHY_FULLDUPLEX_100M             ((uint16_t)0x2100)  /*!< 设置为 100 Mb/s 全双工模式 */
#define PHY_HALFDUPLEX_100M             ((uint16_t)0x2000)  /*!< 设置为 100 Mb/s 半双工模式 */
#define PHY_FULLDUPLEX_10M              ((uint16_t)0x0100)  /*!< 设置为 10 Mb/s 全双工模式 */
#define PHY_HALFDUPLEX_10M              ((uint16_t)0x0000)  /*!< 设置为 10 Mb/s 半双工模式 */
#define PHY_AUTONEGOTIATION             ((uint16_t)0x1000)  /*!< 使能自动协商功能 */
#define PHY_RESTART_AUTONEGOTIATION     ((uint16_t)0x0200)  /*!< 重启自动协商功能 */
#define PHY_POWERDOWN                   ((uint16_t)0x0800)  /*!< 选择掉电模式 */
#define PHY_ISOLATE                     ((uint16_t)0x0400)  /*!< 将 PHY 与 MII 接口隔离 */

#define PHY_AUTONEGO_COMPLETE           ((uint16_t)0x0020)  /*!< 自动协商过程完成 */
#define PHY_LINKED_STATUS               ((uint16_t)0x0004)  /*!< 已建立有效链路连接 */
#define PHY_JABBER_DETECTION            ((uint16_t)0x0002)  /*!< 检测到 Jabber 异常状态 */

/* 第 4 部分：扩展 PHY 寄存器 */

#define PHY_SR                          ((uint16_t)0x0010)  /*!< PHY 状态寄存器偏移地址 */
#define PHY_MICR                        ((uint16_t)0x0011)  /*!< MII 中断控制寄存器 */
#define PHY_MISR                        ((uint16_t)0x0012)  /*!< MII 中断状态与杂项控制寄存器 */

#define PHY_LINK_STATUS                 ((uint16_t)0x0001)  /*!< PHY 链路状态掩码 */
#define PHY_SPEED_STATUS                ((uint16_t)0x0002)  /*!< PHY 速率状态掩码 */
#define PHY_DUPLEX_STATUS               ((uint16_t)0x0004)  /*!< PHY 双工状态掩码 */

#define PHY_MICR_INT_EN                 ((uint16_t)0x0002)  /*!< 使能 PHY 中断 */
#define PHY_MICR_INT_OE                 ((uint16_t)0x0001)  /*!< 使能 PHY 输出中断事件 */

#define PHY_MISR_LINK_INT_EN            ((uint16_t)0x0020)  /*!< 链路状态变化时使能中断 */
#define PHY_LINK_INTERRUPT              ((uint16_t)0x2000)  /*!< PHY 链路状态中断掩码 */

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
  #include "stm32f4xx_hal_rcc.h"
#endif /* HAL_RCC_MODULE_ENABLED */

#ifdef HAL_GPIO_MODULE_ENABLED
  #include "stm32f4xx_hal_gpio.h"
#endif /* HAL_GPIO_MODULE_ENABLED */

#ifdef HAL_EXTI_MODULE_ENABLED
  #include "stm32f4xx_hal_exti.h"
#endif /* HAL_EXTI_MODULE_ENABLED */

#ifdef HAL_DMA_MODULE_ENABLED
  #include "stm32f4xx_hal_dma.h"
#endif /* HAL_DMA_MODULE_ENABLED */
   
#ifdef HAL_CORTEX_MODULE_ENABLED
  #include "stm32f4xx_hal_cortex.h"
#endif /* HAL_CORTEX_MODULE_ENABLED */

#ifdef HAL_ADC_MODULE_ENABLED
  #include "stm32f4xx_hal_adc.h"
#endif /* HAL_ADC_MODULE_ENABLED */

#ifdef HAL_CAN_MODULE_ENABLED
  #include "stm32f4xx_hal_can.h"
#endif /* HAL_CAN_MODULE_ENABLED */

#ifdef HAL_CAN_LEGACY_MODULE_ENABLED
  #include "stm32f4xx_hal_can_legacy.h"
#endif /* HAL_CAN_LEGACY_MODULE_ENABLED */

#ifdef HAL_CRC_MODULE_ENABLED
  #include "stm32f4xx_hal_crc.h"
#endif /* HAL_CRC_MODULE_ENABLED */

#ifdef HAL_CRYP_MODULE_ENABLED
  #include "stm32f4xx_hal_cryp.h" 
#endif /* HAL_CRYP_MODULE_ENABLED */

#ifdef HAL_DMA2D_MODULE_ENABLED
  #include "stm32f4xx_hal_dma2d.h"
#endif /* HAL_DMA2D_MODULE_ENABLED */

#ifdef HAL_DAC_MODULE_ENABLED
  #include "stm32f4xx_hal_dac.h"
#endif /* HAL_DAC_MODULE_ENABLED */

#ifdef HAL_DCMI_MODULE_ENABLED
  #include "stm32f4xx_hal_dcmi.h"
#endif /* HAL_DCMI_MODULE_ENABLED */

#ifdef HAL_ETH_MODULE_ENABLED
  #include "stm32f4xx_hal_eth.h"
#endif /* HAL_ETH_MODULE_ENABLED */

#ifdef HAL_ETH_LEGACY_MODULE_ENABLED
  #include "stm32f4xx_hal_eth_legacy.h"
#endif /* HAL_ETH_LEGACY_MODULE_ENABLED */

#ifdef HAL_FLASH_MODULE_ENABLED
  #include "stm32f4xx_hal_flash.h"
#endif /* HAL_FLASH_MODULE_ENABLED */
 
#ifdef HAL_SRAM_MODULE_ENABLED
  #include "stm32f4xx_hal_sram.h"
#endif /* HAL_SRAM_MODULE_ENABLED */

#ifdef HAL_NOR_MODULE_ENABLED
  #include "stm32f4xx_hal_nor.h"
#endif /* HAL_NOR_MODULE_ENABLED */

#ifdef HAL_NAND_MODULE_ENABLED
  #include "stm32f4xx_hal_nand.h"
#endif /* HAL_NAND_MODULE_ENABLED */

#ifdef HAL_PCCARD_MODULE_ENABLED
  #include "stm32f4xx_hal_pccard.h"
#endif /* HAL_PCCARD_MODULE_ENABLED */ 
  
#ifdef HAL_SDRAM_MODULE_ENABLED
  #include "stm32f4xx_hal_sdram.h"
#endif /* HAL_SDRAM_MODULE_ENABLED */

#ifdef HAL_HASH_MODULE_ENABLED
 #include "stm32f4xx_hal_hash.h"
#endif /* HAL_HASH_MODULE_ENABLED */

#ifdef HAL_I2C_MODULE_ENABLED
 #include "stm32f4xx_hal_i2c.h"
#endif /* HAL_I2C_MODULE_ENABLED */

#ifdef HAL_SMBUS_MODULE_ENABLED
 #include "stm32f4xx_hal_smbus.h"
#endif /* HAL_SMBUS_MODULE_ENABLED */

#ifdef HAL_I2S_MODULE_ENABLED
 #include "stm32f4xx_hal_i2s.h"
#endif /* HAL_I2S_MODULE_ENABLED */

#ifdef HAL_IWDG_MODULE_ENABLED
 #include "stm32f4xx_hal_iwdg.h"
#endif /* HAL_IWDG_MODULE_ENABLED */

#ifdef HAL_LTDC_MODULE_ENABLED
 #include "stm32f4xx_hal_ltdc.h"
#endif /* HAL_LTDC_MODULE_ENABLED */

#ifdef HAL_PWR_MODULE_ENABLED
 #include "stm32f4xx_hal_pwr.h"
#endif /* HAL_PWR_MODULE_ENABLED */

#ifdef HAL_RNG_MODULE_ENABLED
 #include "stm32f4xx_hal_rng.h"
#endif /* HAL_RNG_MODULE_ENABLED */

#ifdef HAL_RTC_MODULE_ENABLED
 #include "stm32f4xx_hal_rtc.h"
#endif /* HAL_RTC_MODULE_ENABLED */

#ifdef HAL_SAI_MODULE_ENABLED
 #include "stm32f4xx_hal_sai.h"
#endif /* HAL_SAI_MODULE_ENABLED */

#ifdef HAL_SD_MODULE_ENABLED
 #include "stm32f4xx_hal_sd.h"
#endif /* HAL_SD_MODULE_ENABLED */

#ifdef HAL_SPI_MODULE_ENABLED
 #include "stm32f4xx_hal_spi.h"
#endif /* HAL_SPI_MODULE_ENABLED */

#ifdef HAL_TIM_MODULE_ENABLED
 #include "stm32f4xx_hal_tim.h"
#endif /* HAL_TIM_MODULE_ENABLED */

#ifdef HAL_UART_MODULE_ENABLED
 #include "stm32f4xx_hal_uart.h"
#endif /* HAL_UART_MODULE_ENABLED */

#ifdef HAL_USART_MODULE_ENABLED
 #include "stm32f4xx_hal_usart.h"
#endif /* HAL_USART_MODULE_ENABLED */

#ifdef HAL_IRDA_MODULE_ENABLED
 #include "stm32f4xx_hal_irda.h"
#endif /* HAL_IRDA_MODULE_ENABLED */

#ifdef HAL_SMARTCARD_MODULE_ENABLED
 #include "stm32f4xx_hal_smartcard.h"
#endif /* HAL_SMARTCARD_MODULE_ENABLED */

#ifdef HAL_WWDG_MODULE_ENABLED
 #include "stm32f4xx_hal_wwdg.h"
#endif /* HAL_WWDG_MODULE_ENABLED */

#ifdef HAL_PCD_MODULE_ENABLED
 #include "stm32f4xx_hal_pcd.h"
#endif /* HAL_PCD_MODULE_ENABLED */

#ifdef HAL_HCD_MODULE_ENABLED
 #include "stm32f4xx_hal_hcd.h"
#endif /* HAL_HCD_MODULE_ENABLED */
   
#ifdef HAL_DSI_MODULE_ENABLED
 #include "stm32f4xx_hal_dsi.h"
#endif /* HAL_DSI_MODULE_ENABLED */

#ifdef HAL_QSPI_MODULE_ENABLED
 #include "stm32f4xx_hal_qspi.h"
#endif /* HAL_QSPI_MODULE_ENABLED */

#ifdef HAL_CEC_MODULE_ENABLED
 #include "stm32f4xx_hal_cec.h"
#endif /* HAL_CEC_MODULE_ENABLED */

#ifdef HAL_FMPI2C_MODULE_ENABLED
 #include "stm32f4xx_hal_fmpi2c.h"
#endif /* HAL_FMPI2C_MODULE_ENABLED */

#ifdef HAL_FMPSMBUS_MODULE_ENABLED
 #include "stm32f4xx_hal_fmpsmbus.h"
#endif /* HAL_FMPSMBUS_MODULE_ENABLED */

#ifdef HAL_SPDIFRX_MODULE_ENABLED
 #include "stm32f4xx_hal_spdifrx.h"
#endif /* HAL_SPDIFRX_MODULE_ENABLED */

#ifdef HAL_DFSDM_MODULE_ENABLED
 #include "stm32f4xx_hal_dfsdm.h"
#endif /* HAL_DFSDM_MODULE_ENABLED */

#ifdef HAL_LPTIM_MODULE_ENABLED
 #include "stm32f4xx_hal_lptim.h"
#endif /* HAL_LPTIM_MODULE_ENABLED */

#ifdef HAL_MMC_MODULE_ENABLED
 #include "stm32f4xx_hal_mmc.h"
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

#endif /* __STM32F4xx_HAL_CONF_H */
 


