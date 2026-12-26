/**
  ******************************************************************************
  * @file    stm32f4xx_hal_def.h
  * @author  MCD Application Team
  * @brief   本文件包含 HAL 公共定义、枚举、宏与结构体定义。
  ******************************************************************************
  * @attention
  *
  * 版权所有 (c) 2017 STMicroelectronics。
  * 保留所有权利。
  *
  * 本软件根据可在该软件组件根目录的 LICENSE 文件中找到的条款进行许可。
  * 若未随附 LICENSE 文件，则按原样提供。
  *
  ******************************************************************************
  */

/* 防止递归包含 -------------------------------------------------------------*/
#ifndef __STM32F4xx_HAL_DEF
#define __STM32F4xx_HAL_DEF

#ifdef __cplusplus
 extern "C" {
#endif

/* 头文件 --------------------------------------------------------------------*/
#include "stm32f4xx.h"
#include "Legacy/stm32_hal_legacy.h"
#include <stddef.h>

/* 导出类型 ------------------------------------------------------------------*/

/**
  * @brief  HAL 状态枚举定义
  */
typedef enum
{
  HAL_OK       = 0x00U, /*!< 操作成功 */
  HAL_ERROR    = 0x01U, /*!< 操作错误 */
  HAL_BUSY     = 0x02U, /*!< 外设忙或已被锁定 */
  HAL_TIMEOUT  = 0x03U  /*!< 操作超时 */
} HAL_StatusTypeDef;

/**
  * @brief  HAL 锁状态枚举定义
  */
typedef enum
{
  HAL_UNLOCKED = 0x00U, /*!< 未锁定 */
  HAL_LOCKED   = 0x01U  /*!< 已锁定 */
} HAL_LockTypeDef;

/* 导出宏 --------------------------------------------------------------------*/

#if !defined(UNUSED)
/** @brief 消除未使用的参数/变量产生的 gcc/g++ 编译警告 */
#define UNUSED(X) (void)X
#endif /* UNUSED */

/** @brief 最大延时值（阻塞等待不超时） */
#define HAL_MAX_DELAY      0xFFFFFFFFU

/** @brief 判断寄存器指定位是否全部置位 */
#define HAL_IS_BIT_SET(REG, BIT)         (((REG) & (BIT)) == (BIT))

/** @brief 判断寄存器指定位是否全部清零 */
#define HAL_IS_BIT_CLR(REG, BIT)         (((REG) & (BIT)) == 0U)

/** @brief 将外设句柄与 DMA 句柄双向关联 */
#define __HAL_LINKDMA(__HANDLE__, __PPP_DMA_FIELD__, __DMA_HANDLE__)               \
                        do{                                                      \
                              (__HANDLE__)->__PPP_DMA_FIELD__ = &(__DMA_HANDLE__); \
                              (__DMA_HANDLE__).Parent = (__HANDLE__);             \
                          } while(0U)

/** @brief 将外设句柄的 State 字段复位为 0
  * @param __HANDLE__ 外设句柄指针。
  * @note  此宏主要用于以下场景：
  *          - 当句柄作为局部变量声明时，在首次传给 HAL_PPP_Init() 前必须先调用此宏将
  *            句柄的 State 字段清零。否则 State 可能包含随机值，导致首次调用 HAL_PPP_Init()
  *            时跳过底层硬件初始化（即不会执行 HAL_PPP_MspInit()）。
  *          - 当需要重新配置底层硬件时，可直接调用此宏后再调用 HAL_PPP_Init()，
  *            无需先调用 HAL_PPP_DeInit()；State 为 0 时会重新执行 HAL_PPP_MspInit()。
  * @retval 无
  */
#define __HAL_RESET_HANDLE_STATE(__HANDLE__) ((__HANDLE__)->State = 0U)

#if (USE_RTOS == 1U)
  /* 预留给后续版本使用 */
  #error "USE_RTOS should be 0 in the current HAL release"
#else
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
#elif defined ( __GNUC__ ) && !defined (__CC_ARM) /* GNU 编译器 */
  #ifndef __weak
    #define __weak   __attribute__((weak))
  #endif /* __weak */
  #ifndef __packed
    #define __packed __attribute__((__packed__))
  #endif /* __packed */
#endif /* __GNUC__ */


/* 变量 4 字节对齐宏；使用 __ICCARM__ 时须改用 "#pragma data_alignment=4" 指令 */
#if defined (__ARMCC_VERSION) && (__ARMCC_VERSION >= 6010050) /* ARM 编译器 V6 */
  #ifndef __ALIGN_BEGIN
    #define __ALIGN_BEGIN
  #endif
  #ifndef __ALIGN_END
    #define __ALIGN_END      __attribute__ ((aligned (4)))
  #endif
#elif defined ( __GNUC__ ) && !defined (__CC_ARM) /* GNU 编译器 */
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
  * @brief  __RAM_FUNC 定义（指定函数在 RAM 中执行）
  */
#if defined ( __CC_ARM   ) || (defined (__ARMCC_VERSION) && (__ARMCC_VERSION >= 6010050))
/* ARM 编译器 V4/V5 与 V6
   --------------------------
   RAM 函数通过工具链选项定义。需要在 RAM 中执行的函数应放在独立源文件中，
   在 'Options for File' 对话框中将该模块的 'Code / Const' 区域改为物理 RAM 空间；
   可用内存区域在 'Options for Target' 对话框的 'Target' 选项卡中声明。
*/
#define __RAM_FUNC

#elif defined ( __ICCARM__ )
/* ICCARM 编译器
   ---------------
   RAM 函数通过专用关键字 "__ramfunc" 定义。
*/
#define __RAM_FUNC __ramfunc

#elif defined   (  __GNUC__  )
/* GNU 编译器
   ------------
   RAM 函数通过专用属性 "__attribute__((section(".RamFunc")))" 定义。
*/
#define __RAM_FUNC __attribute__((section(".RamFunc")))

#endif

/**
  * @brief  __NOINLINE 定义（禁止编译器内联该函数）
  */
#if defined ( __CC_ARM   ) || (defined (__ARMCC_VERSION) && (__ARMCC_VERSION >= 6010050)) || defined   (  __GNUC__  )
/* ARM V4/V5、V6 及 GNU 编译器
   -------------------------------
*/
#define __NOINLINE __attribute__ ( (noinline) )

#elif defined ( __ICCARM__ )
/* ICCARM 编译器
   ---------------
*/
#define __NOINLINE _Pragma("optimize = no_inline")

#endif

#ifdef __cplusplus
}
#endif

#endif /* ___STM32F4xx_HAL_DEF */


