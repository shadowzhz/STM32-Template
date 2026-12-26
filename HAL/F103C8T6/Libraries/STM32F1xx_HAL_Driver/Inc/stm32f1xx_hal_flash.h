/**
  ******************************************************************************
  * @file    stm32f1xx_hal_flash.h
  * @author  MCD Application Team
  * @brief   Flash HAL 模块驱动头文件。
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2016 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file in
  * the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  ******************************************************************************
  */

/* 防止头文件递归包含 --------------------------------------------------------*/
#ifndef __STM32F1xx_HAL_FLASH_H
#define __STM32F1xx_HAL_FLASH_H

#ifdef __cplusplus
 extern "C" {
#endif

/* 包含文件 ------------------------------------------------------------------*/
#include "stm32f1xx_hal_def.h"

/** @addtogroup STM32F1xx_HAL_Driver
  * @{
  */

/** @addtogroup FLASH
  * @{
  */

/** @addtogroup FLASH_Private_Constants
  * @{
  */
/** @brief Flash 擦写操作等待超时时间（50000 ms，即 50 s） */
#define FLASH_TIMEOUT_VALUE              50000U
/**
  * @}
  */

/** @addtogroup FLASH_Private_Macros
  * @{
  */

/** @brief 校验 Flash 编程宽度类型参数是否合法 */
#define IS_FLASH_TYPEPROGRAM(VALUE)  (((VALUE) == FLASH_TYPEPROGRAM_HALFWORD) || \
                                      ((VALUE) == FLASH_TYPEPROGRAM_WORD)     || \
                                      ((VALUE) == FLASH_TYPEPROGRAM_DOUBLEWORD))

#if   defined(FLASH_ACR_LATENCY)
/** @brief 校验 Flash 等待周期参数是否合法 */
#define IS_FLASH_LATENCY(__LATENCY__) (((__LATENCY__) == FLASH_LATENCY_0) || \
                                       ((__LATENCY__) == FLASH_LATENCY_1) || \
                                       ((__LATENCY__) == FLASH_LATENCY_2))

#else
/** @brief 校验 Flash 等待周期参数是否合法（当前型号仅支持 0 等待周期） */
#define IS_FLASH_LATENCY(__LATENCY__)   ((__LATENCY__) == FLASH_LATENCY_0)
#endif /* FLASH_ACR_LATENCY */
/**
  * @}
  */

/* 导出类型 ------------------------------------------------------------------*/
/** @defgroup FLASH_Exported_Types FLASH 导出类型
  * @{
  */

/**
  * @brief  FLASH 异步操作流程枚举定义
  */
typedef enum
{
  FLASH_PROC_NONE              = 0U, /*!< 当前无正在进行的异步操作 */
  FLASH_PROC_PAGEERASE         = 1U, /*!< 正在执行按页擦除 */
  FLASH_PROC_MASSERASE         = 2U, /*!< 正在执行整片（或整 Bank）擦除 */
  FLASH_PROC_PROGRAMHALFWORD   = 3U, /*!< 正在执行半字（16 位）编程 */
  FLASH_PROC_PROGRAMWORD       = 4U, /*!< 正在执行字（32 位）编程 */
  FLASH_PROC_PROGRAMDOUBLEWORD = 5U  /*!< 正在执行双字（64 位）编程 */
} FLASH_ProcedureTypeDef;

/**
  * @brief  FLASH 句柄 / 内部处理上下文结构体定义
  */
typedef struct
{
  __IO FLASH_ProcedureTypeDef ProcedureOnGoing; /*!< 内部变量：指示中断模式下当前正在执行的操作流程 */

  __IO uint32_t               DataRemaining;    /*!< 内部变量：中断模式下保存剩余待擦除的页数或待编程的半字个数 */

  __IO uint32_t               Address;          /*!< 内部变量：保存当前选中用于编程或擦除的目标地址 */

  __IO uint64_t               Data;             /*!< 内部变量：保存待写入 Flash 的数据 */

  HAL_LockTypeDef             Lock;             /*!< FLASH 并发访问锁对象 */

  __IO uint32_t               ErrorCode;        /*!< FLASH 错误码，
                                                     取值见 @ref FLASH_Error_Codes */
} FLASH_ProcessTypeDef;

/**
  * @}
  */

/* 导出常量 ------------------------------------------------------------------*/
/** @defgroup FLASH_Exported_Constants FLASH 导出常量
  * @{
  */

/** @defgroup FLASH_Error_Codes FLASH 错误码
  * @{
  */

/** @brief 无错误 */
#define HAL_FLASH_ERROR_NONE      0x00U

/** @brief 编程错误（PGERR）：常见原因是目标地址未先擦除为 0xFFFF 就直接写入 */
#define HAL_FLASH_ERROR_PROG      0x01U

/** @brief 写保护错误（WRPRTERR）：尝试擦写受写保护选项字节锁定的页 */
#define HAL_FLASH_ERROR_WRP       0x02U

/** @brief 选项字节校验错误（OPTERR）：选项字节与其反码不匹配 */
#define HAL_FLASH_ERROR_OPTV      0x04U

/**
  * @}
  */

/** @defgroup FLASH_Type_Program FLASH 编程宽度类型
  * @{
  */
/** @brief 在指定地址编程一个半字（16 位），地址必须 2 字节对齐 */
#define FLASH_TYPEPROGRAM_HALFWORD             0x01U

/** @brief 在指定地址编程一个字（32 位，底层拆分为 2 次半字写入），地址建议 4 字节对齐 */
#define FLASH_TYPEPROGRAM_WORD                 0x02U

/** @brief 在指定地址编程一个双字（64 位，底层拆分为 4 次半字写入），地址建议 8 字节对齐 */
#define FLASH_TYPEPROGRAM_DOUBLEWORD           0x03U

/**
  * @}
  */

#if   defined(FLASH_ACR_LATENCY)
/** @defgroup FLASH_Latency FLASH 访问等待周期
  * @note  修改 SYSCLK 主频前必须先匹配对应的 LATENCY，否则 CPU 取指异常将触发 HardFault：
  *        - 0 < SYSCLK ≤ 24MHz  : FLASH_LATENCY_0
  *        - 24MHz < SYSCLK ≤ 48MHz : FLASH_LATENCY_1
  *        - 48MHz < SYSCLK ≤ 72MHz : FLASH_LATENCY_2
  * @{
  */
/** @brief FLASH 零等待周期（0 < SYSCLK ≤ 24MHz） */
#define FLASH_LATENCY_0            0x00000000U

/** @brief FLASH 一等待周期（24MHz < SYSCLK ≤ 48MHz） */
#define FLASH_LATENCY_1            FLASH_ACR_LATENCY_0

/** @brief FLASH 二等待周期（48MHz < SYSCLK ≤ 72MHz） */
#define FLASH_LATENCY_2            FLASH_ACR_LATENCY_1

/**
  * @}
  */

#else
/** @defgroup FLASH_Latency FLASH 访问等待周期
  * @{
  */
/** @brief FLASH 零等待周期 */
#define FLASH_LATENCY_0            0x00000000U

/**
  * @}
  */

#endif /* FLASH_ACR_LATENCY */
/**
  * @}
  */

/* 导出宏 --------------------------------------------------------------------*/

/** @defgroup FLASH_Exported_Macros FLASH 导出宏
 *  @brief 用于控制 FLASH 硬件特性的宏
 *  @{
 */

/** @defgroup FLASH_Half_Cycle FLASH 半周期访问
 *  @brief 用于控制 FLASH 半周期访问模式的宏
 * @{
 */

/**
  * @brief  使能 FLASH 半周期访问。
  * @note   半周期访问仅适用于系统时钟低于 8 MHz 的低频场景（时钟源可为 HSI 或 HSE，
  *         但不能使用 PLL 输出）。
  * @retval 无
  */
#define __HAL_FLASH_HALF_CYCLE_ACCESS_ENABLE()  (FLASH->ACR |= FLASH_ACR_HLFCYA)

/**
  * @brief  禁用 FLASH 半周期访问。
  * @note   半周期访问仅适用于系统时钟低于 8 MHz 的低频场景（时钟源可为 HSI 或 HSE，
  *         但不能使用 PLL 输出）。
  * @retval 无
  */
#define __HAL_FLASH_HALF_CYCLE_ACCESS_DISABLE() (FLASH->ACR &= (~FLASH_ACR_HLFCYA))

/**
  * @}
  */

#if defined(FLASH_ACR_LATENCY)
/** @defgroup FLASH_EM_Latency FLASH 等待周期操作宏
 *  @brief 用于设置和读取 FLASH 等待周期的宏
 * @{
 */

/**
  * @brief  设置 FLASH 等待周期。
  * @param  __LATENCY__ FLASH 等待周期，取值见 @ref FLASH_Latency，
  *         具体可用值取决于同系列中的具体芯片型号。
  * @retval 无
  */
#define __HAL_FLASH_SET_LATENCY(__LATENCY__)    (FLASH->ACR = (FLASH->ACR&(~FLASH_ACR_LATENCY)) | (__LATENCY__))


/**
  * @brief  获取当前 FLASH 等待周期配置。
  * @retval FLASH 等待周期值，取值见 @ref FLASH_Latency。
  */
#define __HAL_FLASH_GET_LATENCY()     (READ_BIT((FLASH->ACR), FLASH_ACR_LATENCY))

/**
  * @}
  */

#endif /* FLASH_ACR_LATENCY */
/** @defgroup FLASH_Prefetch FLASH 预取指缓冲
 *  @brief 用于控制 FLASH 指令预取指缓冲区的宏
 * @{
 */
/**
  * @brief  使能 FLASH 预取指缓冲区。
  * @note   STM32F1 在 72MHz 主频运行下强烈建议保持开启，可显著提升代码执行效率。
  * @retval 无
  */
#define __HAL_FLASH_PREFETCH_BUFFER_ENABLE()    (FLASH->ACR |= FLASH_ACR_PRFTBE)

/**
  * @brief  禁用 FLASH 预取指缓冲区。
  * @retval 无
  */
#define __HAL_FLASH_PREFETCH_BUFFER_DISABLE()   (FLASH->ACR &= (~FLASH_ACR_PRFTBE))

/**
  * @}
  */

/**
  * @}
  */

/* 包含 FLASH HAL 扩展模块头文件 */
#include "stm32f1xx_hal_flash_ex.h"

/* 导出函数 ------------------------------------------------------------------*/
/** @addtogroup FLASH_Exported_Functions
  * @{
  */

/** @addtogroup FLASH_Exported_Functions_Group1
  * @{
  */
/* IO 操作函数 ****************************************************************/

/**
  * @brief  向片上指定 Flash 地址写入半字（16位）或双字数据（掉电存储参数）
  * @param  TypeProgram: 写入类型（FLASH_TYPEPROGRAM_HALFWORD、FLASH_TYPEPROGRAM_WORD 或 FLASH_TYPEPROGRAM_DOUBLEWORD）
  * @param  Address: 目标 Flash 物理地址（STM32F1 起始地址为 0x08000000）
  * @param  Data: 待写入的数据内容
  * @note   【掉电参数存储实战规范】
  *         1. 存储地址请选用 Flash 靠后的末尾页，严禁覆盖代码运行段：
  *            - 中容量 F103C8T6（64KB，1KB/页）：末页起始地址为 0x0800FC00
  *            - 大容量 F103VET6（512KB，2KB/页）：末页起始地址为 0x0807F800
  *         2. 写入前【必须先将目标扇区/页擦除为全 0xFFFF】！直接覆盖已写入非 0xFFFF 的区域会报 PGERR 编程错误。
  *         3. 标准三步走：
  *            @code
  *            HAL_FLASH_Unlock();
  *            // 必须先通过 HAL_FLASHEx_Erase 擦除对应页...
  *            HAL_FLASH_Program(FLASH_TYPEPROGRAM_HALFWORD, addr, data);
  *            HAL_FLASH_Lock(); // 务必重新上锁
  *            @endcode
  * @warning 写入期间 CPU 总线会被硬件暂时挂起（约几十微秒），在此期间无法执行 Flash 中的代码。
  * @retval HAL 状态
  */
HAL_StatusTypeDef HAL_FLASH_Program(uint32_t TypeProgram, uint32_t Address, uint64_t Data);

/**
  * @brief  以中断非阻塞方式向指定 Flash 地址写入半字、字或双字数据
  * @param  TypeProgram: 写入类型（取值见 @ref FLASH_Type_Program）
  * @param  Address: 目标 Flash 物理地址
  * @param  Data: 待写入的数据内容
  * @note   调用前必须先调用 HAL_FLASH_Unlock() 解锁，并在操作完成回调后调用 HAL_FLASH_Lock() 上锁；
  *         同时需在 NVIC 中使能 FLASH 全局中断。
  * @retval HAL 状态
  */
HAL_StatusTypeDef HAL_FLASH_Program_IT(uint32_t TypeProgram, uint32_t Address, uint64_t Data);

/* FLASH 中断服务函数 */
/**
  * @brief  FLASH 全局中断请求处理函数（在 FLASH_IRQHandler 中调用）
  * @retval 无
  */
void       HAL_FLASH_IRQHandler(void);

/* 非阻塞模式下的用户回调函数 */
/**
  * @brief  FLASH 操作完成中断回调函数（弱定义，用户可在应用层重写）
  * @param  ReturnValue: 页擦除完成时为已擦除页地址（全部完成为 0xFFFFFFFF），编程完成时为目标地址，整片擦除时为 0
  * @retval 无
  */
void       HAL_FLASH_EndOfOperationCallback(uint32_t ReturnValue);

/**
  * @brief  FLASH 操作错误中断回调函数（弱定义，用户可在应用层重写）
  * @param  ReturnValue: 发生错误时的目标地址
  * @retval 无
  */
void       HAL_FLASH_OperationErrorCallback(uint32_t ReturnValue);

/**
  * @}
  */

/** @addtogroup FLASH_Exported_Functions_Group2
  * @{
  */
/* 外设控制函数 ***************************************************************/

/**
  * @brief  解锁 Flash 控制寄存器访问权限
  * @note   复位后 Flash 控制寄存器默认处于写保护状态以防止程序跑飞误改写代码。
  *         写入擦除或编程 Flash 前必须先调用本函数。
  * @retval HAL 状态
  */
HAL_StatusTypeDef HAL_FLASH_Unlock(void);

/**
  * @brief  重新对 Flash 控制寄存器上锁（使能写保护）
  * @note   完成 Flash 擦写后【强烈建议必须立即调用本函数】，防止野指针或异常断电误损坏固件代码。
  * @retval HAL 状态
  */
HAL_StatusTypeDef HAL_FLASH_Lock(void);

/**
  * @brief  解锁 Flash 选项字节控制寄存器（OPTWRE）访问权限
  * @note   修改写保护（WRP）、读保护（RDP）或用户选项字节前，必须先调用 HAL_FLASH_Unlock()，
  *         再调用本函数。
  * @retval HAL 状态
  */
HAL_StatusTypeDef HAL_FLASH_OB_Unlock(void);

/**
  * @brief  锁定 Flash 选项字节控制寄存器访问权限
  * @retval HAL 状态
  */
HAL_StatusTypeDef HAL_FLASH_OB_Lock(void);

/**
  * @brief  触发选项字节重载（内部通过软件复位 MCU 实现）
  * @warning 调用本函数将立即引发系统复位，修改后的选项字节在复位后才会正式生效。
  * @retval 无
  */
void HAL_FLASH_OB_Launch(void);

/**
  * @}
  */

/** @addtogroup FLASH_Exported_Functions_Group3
  * @{
  */
/* 外设状态与错误函数 *********************************************************/
/**
  * @brief  获取最近一次发生的 FLASH 错误码
  * @retval 错误码位掩码，取值见 @ref FLASH_Error_Codes
  */
uint32_t HAL_FLASH_GetError(void);

/**
  * @}
  */

/**
  * @}
  */

/* 私有函数 ------------------------------------------------------------------*/
/** @addtogroup FLASH_Private_Functions
 * @{
 */
/**
  * @brief  轮询等待 Bank1 上一次 FLASH 操作完成
  * @param  Timeout: 超时时间（单位 ms，或 HAL_MAX_DELAY 表示永久等待）
  * @retval HAL 状态
  */
HAL_StatusTypeDef       FLASH_WaitForLastOperation(uint32_t Timeout);
#if defined(FLASH_BANK2_END)
/**
  * @brief  轮询等待 Bank2 上一次 FLASH 操作完成（仅双 Bank 大容量/XL 型号支持）
  * @param  Timeout: 超时时间（单位 ms，或 HAL_MAX_DELAY 表示永久等待）
  * @retval HAL 状态
  */
HAL_StatusTypeDef       FLASH_WaitForLastOperationBank2(uint32_t Timeout);
#endif /* FLASH_BANK2_END */

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

#ifdef __cplusplus
}
#endif

#endif /* __STM32F1xx_HAL_FLASH_H */
