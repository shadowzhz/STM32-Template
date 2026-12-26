/**
  ******************************************************************************
  * @file    stm32f1xx_hal_def.h
  * @author  MCD Application Team
  * @brief   本文件包含 HAL 库的公共定义、枚举、宏和结构体定义。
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

/* 防止头文件递归包含 --------------------------------------------------------*/
#ifndef __STM32F1xx_HAL_DEF
#define __STM32F1xx_HAL_DEF

#ifdef __cplusplus
extern "C" {
#endif

/* 包含文件 ------------------------------------------------------------------*/
#include "stm32f1xx.h"
#include "Legacy/stm32_hal_legacy.h"
#include <stddef.h>

/* 导出类型 ------------------------------------------------------------------*/

/**
  * @brief  HAL 状态枚举定义
  */
typedef enum
{
  HAL_OK       = 0x00U, /*!< 操作成功完成 */
  HAL_ERROR    = 0x01U, /*!< 操作发生错误 */
  HAL_BUSY     = 0x02U, /*!< 外设或资源正忙 */
  HAL_TIMEOUT  = 0x03U  /*!< 操作等待超时 */
} HAL_StatusTypeDef;

/**
  * @brief  HAL 锁状态枚举定义
  */
typedef enum
{
  HAL_UNLOCKED = 0x00U, /*!< 未锁定（可访问） */
  HAL_LOCKED   = 0x01U  /*!< 已锁定（正在占用） */
} HAL_LockTypeDef;

/* 导出宏 --------------------------------------------------------------------*/
/** @brief HAL 阻塞式等待的最大超时值（永久等待） */
#define HAL_MAX_DELAY      0xFFFFFFFFU

/** @brief 判断寄存器 REG 中的指定位 BIT 是否已置位（为 1） */
#define HAL_IS_BIT_SET(REG, BIT)         (((REG) & (BIT)) != 0U)

/** @brief 判断寄存器 REG 中的指定位 BIT 是否已清零（为 0） */
#define HAL_IS_BIT_CLR(REG, BIT)         (((REG) & (BIT)) == 0U)

/** @brief 将外设句柄与 DMA 句柄进行双向绑定（建立 Parent 关联） */
#define __HAL_LINKDMA(__HANDLE__, __PPP_DMA_FIELD__, __DMA_HANDLE__)               \
                        do{                                                      \
                              (__HANDLE__)->__PPP_DMA_FIELD__ = &(__DMA_HANDLE__); \
                              (__DMA_HANDLE__).Parent = (__HANDLE__);             \
                          } while(0U)

#if !defined(UNUSED)
/** @brief 显式忽略未使用的参数或变量，避免 gcc/g++ 编译警告 */
#define UNUSED(X) (void)X
#endif /* UNUSED */

/** @brief 复位外设句柄的 State 状态字段。
  * @param __HANDLE__ 指定外设句柄指针。
  * @note  本宏适用于以下两种场景：
  *          - 当句柄作为局部变量声明时，在首次将其传给 HAL_PPP_Init() 之前，
  *            必须先调用本宏将句柄的 "State" 字段清零。
  *            否则 "State" 字段可能是随机栈值，导致首次调用 HAL_PPP_Init() 时
  *            跳过底层硬件初始化（即不会执行 HAL_PPP_MspInit()）。
  *          - 当需要重新配置底层硬件时：可调用本宏后再调用 HAL_PPP_Init()，
  *            无需先执行 HAL_PPP_DeInit() 再执行 HAL_PPP_Init()。
  *            由于 "State" 字段被置为 0，HAL_PPP_Init() 会重新执行 HAL_PPP_MspInit()
  *            以完成底层硬件的重配置。
  * @retval 无
  */
#define __HAL_RESET_HANDLE_STATE(__HANDLE__) ((__HANDLE__)->State = 0U)

#if (USE_RTOS == 1U)
/* 预留给未来版本使用 */
#error "USE_RTOS should be 0 in the current HAL release"
#else
/** @brief 尝试对 HAL 外设句柄加锁；若已锁定则立即返回 HAL_BUSY
  * @note  本锁机制非原子操作，切勿在主循环与中断中同时对同一句柄并发加锁。
  */
#define __HAL_LOCK(__HANDLE__)                                           \
                                do{                                        \
                                    if((__HANDLE__)->Lock == HAL_LOCKED)   \
                                    {                                      \
                                       return HAL_BUSY;                    \
                                    }                                      \
                                    else                                   \
                                    {                                      \
                                       (__HANDLE__)->Lock = HAL_LOCKED;    \
                                    }                                      \
                                  }while (0U)

/** @brief 释放 HAL 外设句柄锁 */
#define __HAL_UNLOCK(__HANDLE__)                                          \
                                  do{                                       \
                                      (__HANDLE__)->Lock = HAL_UNLOCKED;    \
                                    }while (0U)
#endif /* USE_RTOS */

#if defined (__ARMCC_VERSION) && (__ARMCC_VERSION >= 6010050) /* ARM 编译器 V6 */
#ifndef __weak
#define __weak  __attribute__((weak))
#endif
#ifndef __packed
#define __packed  __attribute__((packed))
#endif
#elif defined ( __GNUC__ ) && !defined (__CC_ARM) /* GNU 编译器 (GCC) */
#ifndef __weak
#define __weak   __attribute__((weak))
#endif /* __weak */
#ifndef __packed
#define __packed __attribute__((__packed__))
#endif /* __packed */
#endif /* __GNUC__ */


/* 变量 4 字节对齐宏；在 __ICCARM__ (IAR) 下需改用 "#pragma data_alignment=4" 指令 */
#if defined (__ARMCC_VERSION) && (__ARMCC_VERSION >= 6010050) /* ARM 编译器 V6 */
#ifndef __ALIGN_BEGIN
#define __ALIGN_BEGIN
#endif
#ifndef __ALIGN_END
#define __ALIGN_END      __attribute__ ((aligned (4)))
#endif
#elif defined ( __GNUC__ ) && !defined (__CC_ARM) /* GNU 编译器 (GCC) */
#ifndef __ALIGN_END
#define __ALIGN_END    __attribute__ ((aligned (4)))
#endif /* __ALIGN_END */
#ifndef __ALIGN_BEGIN
#define __ALIGN_BEGIN
#endif /* __ALIGN_BEGIN */
#else
#ifndef __ALIGN_END
#define __ALIGN_END
#endif /* __ALIGN_END */
#ifndef __ALIGN_BEGIN
#if defined   (__CC_ARM)      /* ARM 编译器 V5 */
#define __ALIGN_BEGIN    __align(4)
#elif defined (__ICCARM__)    /* IAR 编译器 */
#define __ALIGN_BEGIN
#endif /* __CC_ARM */
#endif /* __ALIGN_BEGIN */
#endif /* __GNUC__ */


/**
  * @brief  __RAM_FUNC 定义（指示函数放置到 RAM 中运行）
  */
#if defined ( __CC_ARM   ) || (defined (__ARMCC_VERSION) && (__ARMCC_VERSION >= 6010050))
/* ARM 编译器 V4/V5 与 V6
   ----------------------
   RAM 函数通过工具链工程选项进行定义。
   需要在 RAM 中执行的函数应放在独立的源文件中。
   在 'Options for File' 对话框中，将该模块的 'Code / Const' 区域修改为
   物理 RAM 所在的存储空间即可。
   可用的存储区域在 'Options for Target' 对话框的 'Target' 选项卡中声明。
*/
#define __RAM_FUNC

#elif defined ( __ICCARM__ )
/* ICCARM (IAR) 编译器
   -------------------
   RAM 函数通过工具链专用关键字 "__ramfunc" 进行定义。
*/
#define __RAM_FUNC __ramfunc

#elif defined   (  __GNUC__  )
/* GNU 编译器 (GCC)
   ----------------
   RAM 函数通过专用属性 "__attribute__((section(".RamFunc")))" 进行定义。
   @note 链接脚本 (.ld) 中必须包含 .RamFunc 段并将其拷贝至 RAM。
*/
#define __RAM_FUNC __attribute__((section(".RamFunc")))

#endif

/**
  * @brief  __NOINLINE 定义（禁止编译器内联优化指定函数）
  */
#if defined ( __CC_ARM   ) || (defined (__ARMCC_VERSION) && (__ARMCC_VERSION >= 6010050)) || defined   (  __GNUC__  )
/* ARM V4/V5、V6 及 GNU 编译器
   ----------------------------
*/
#define __NOINLINE __attribute__ ( (noinline) )

#elif defined ( __ICCARM__ )
/* ICCARM (IAR) 编译器
   -------------------
*/
#define __NOINLINE _Pragma("optimize = no_inline")

#endif

#ifdef __cplusplus
}
#endif

#endif /* ___STM32F1xx_HAL_DEF */
