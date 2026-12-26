/**
  ******************************************************************************
  * @file    stm32f4xx_hal_flash.h
  * @author  MCD Application Team
  * @brief   FLASH HAL 驱动模块头文件。
  * @note    【STM32F407 Flash 特性与实战避坑】
  *          1. 非均匀扇区擦除：F407 按**扇区（Sector）**擦除，而非 F1 系列的 1KB/2KB 均匀页。
  *             F407VET6（512KB Flash）共 8 个扇区：Sector 0~3 各 16KB，Sector 4 为 64KB，
  *             Sector 5~7 各 128KB（具体地址范围详见 `stm32f4xx_hal_flash_ex.h`）。
  *          2. 等待周期与缓存：F407 运行在 **168MHz @ 3.3V** 时，必须配置为 `FLASH_LATENCY_5`
  *             （5 个等待周期），并建议同时使能 Prefetch、ICache 与 DCache 以发挥 ART 加速性能。
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2017 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file in
  * the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  ******************************************************************************
  */

/* 防止递归包含 ---------------------------------------------------------------*/
#ifndef __STM32F4xx_HAL_FLASH_H
#define __STM32F4xx_HAL_FLASH_H

#ifdef __cplusplus
extern "C" {
#endif

/* 包含文件 -------------------------------------------------------------------*/
#include "stm32f4xx_hal_def.h"

/** @addtogroup STM32F4xx_HAL_Driver
  * @{
  */

/** @addtogroup FLASH
  * @{
  */

/* 导出类型 -------------------------------------------------------------------*/
/** @defgroup FLASH_Exported_Types FLASH 导出类型
  * @{
  */

/**
  * @brief  FLASH 当前操作流程枚举定义
  */
typedef enum
{
  FLASH_PROC_NONE = 0U,      /*!< 无正在进行的 Flash 操作 */
  FLASH_PROC_SECTERASE,      /*!< 扇区擦除进行中          */
  FLASH_PROC_MASSERASE,      /*!< 整片/全 Bank 擦除进行中 */
  FLASH_PROC_PROGRAM         /*!< 编程写入进行中          */
} FLASH_ProcedureTypeDef;

/**
  * @brief  FLASH 句柄结构体定义
  */
typedef struct
{
  __IO FLASH_ProcedureTypeDef ProcedureOnGoing;   /*!< 内部变量：指示中断模式下当前正在执行的流程 */

  __IO uint32_t               NbSectorsToErase;   /*!< 内部变量：中断模式下剩余待擦除的扇区数     */

  __IO uint8_t                VoltageForErase;    /*!< 内部变量：中断擦除时用户选择的供电电压范围 */

  __IO uint32_t               Sector;             /*!< 内部变量：当前正在擦除的扇区编号           */

  __IO uint32_t               Bank;               /*!< 内部变量：全擦除时选中的 Bank              */

  __IO uint32_t               Address;            /*!< 内部变量：编程写入的目标地址               */

  HAL_LockTypeDef             Lock;               /*!< FLASH 互斥锁对象                           */

  __IO uint32_t               ErrorCode;          /*!< FLASH 错误码（@ref FLASH_Error_Code）      */

} FLASH_ProcessTypeDef;

/**
  * @}
  */

/* 导出常量 -------------------------------------------------------------------*/
/** @defgroup FLASH_Exported_Constants FLASH 导出常量
  * @{
  */
/** @defgroup FLASH_Error_Code FLASH 错误码
  * @brief    FLASH 错误码定义
  * @{
  */
/** @brief 无错误 */
#define HAL_FLASH_ERROR_NONE         0x00000000U
/** @brief 读保护错误（PCROP，F407 无此硬件标志） */
#define HAL_FLASH_ERROR_RD           0x00000001U
/** @brief 编程顺序错误（PGS） */
#define HAL_FLASH_ERROR_PGS          0x00000002U
/** @brief 编程并行度错误（PGP，位宽与供电电压范围不匹配） */
#define HAL_FLASH_ERROR_PGP          0x00000004U
/** @brief 编程对齐错误（PGA，写入地址未按数据宽度对齐） */
#define HAL_FLASH_ERROR_PGA          0x00000008U
/** @brief 写保护错误（WRP，目标扇区处于写保护状态） */
#define HAL_FLASH_ERROR_WRP          0x00000010U
/** @brief 操作错误 */
#define HAL_FLASH_ERROR_OPERATION    0x00000020U
/**
  * @}
  */

/** @defgroup FLASH_Type_Program FLASH 编程位宽类型
  * @{
  */
/** @brief 按字节（8 位）编程写入指定地址 */
#define FLASH_TYPEPROGRAM_BYTE        0x00000000U
/** @brief 按半字（16 位）编程写入指定地址（需 2 字节对齐，供电 >= 2.1V） */
#define FLASH_TYPEPROGRAM_HALFWORD    0x00000001U
/** @brief 按字（32 位）编程写入指定地址（需 4 字节对齐，供电 2.7V~3.6V） */
#define FLASH_TYPEPROGRAM_WORD        0x00000002U
/** @brief 按双字（64 位）编程写入指定地址（需 8 字节对齐，仅外部 Vpp 供电范围 4 可用） */
#define FLASH_TYPEPROGRAM_DOUBLEWORD  0x00000003U
/**
  * @}
  */

/** @defgroup FLASH_Flag_definition FLASH 状态标志位定义
  * @brief FLASH 状态寄存器（SR）标志位定义
  * @{
  */
/** @brief Flash 操作完成标志 */
#define FLASH_FLAG_EOP                 FLASH_SR_EOP
/** @brief Flash 操作错误标志 */
#define FLASH_FLAG_OPERR               FLASH_SR_SOP
/** @brief Flash 写保护错误标志 */
#define FLASH_FLAG_WRPERR              FLASH_SR_WRPERR
/** @brief Flash 编程对齐错误标志 */
#define FLASH_FLAG_PGAERR              FLASH_SR_PGAERR
/** @brief Flash 编程并行度错误标志 */
#define FLASH_FLAG_PGPERR              FLASH_SR_PGPERR
/** @brief Flash 编程顺序错误标志 */
#define FLASH_FLAG_PGSERR              FLASH_SR_PGSERR
#if defined(FLASH_SR_RDERR)
#define FLASH_FLAG_RDERR               FLASH_SR_RDERR          /*!< Read Protection error flag (PCROP)        */
#endif /* FLASH_SR_RDERR */
/** @brief Flash 忙标志（擦写期间置位，切勿重复发起操作） */
#define FLASH_FLAG_BSY                 FLASH_SR_BSY
/**
  * @}
  */

/** @defgroup FLASH_Interrupt_definition FLASH 中断定义
  * @brief FLASH 中断源定义
  * @{
  */
/** @brief Flash 操作完成中断源 */
#define FLASH_IT_EOP                   FLASH_CR_EOPIE
/** @brief Flash 错误中断源 */
#define FLASH_IT_ERR                   0x02000000U
/**
  * @}
  */

/** @defgroup FLASH_Program_Parallelism FLASH 编程并行度
  * @{
  */
#define FLASH_PSIZE_BYTE           0x00000000U
#define FLASH_PSIZE_HALF_WORD      0x00000100U
#define FLASH_PSIZE_WORD           0x00000200U
#define FLASH_PSIZE_DOUBLE_WORD    0x00000300U
#define CR_PSIZE_MASK              0xFFFFFCFFU
/**
  * @}
  */

/** @defgroup FLASH_Keys FLASH 解锁密钥
  * @{
  */
#define RDP_KEY                  ((uint16_t)0x00A5)
#define FLASH_KEY1               0x45670123U
#define FLASH_KEY2               0xCDEF89ABU
#define FLASH_OPT_KEY1           0x08192A3BU
#define FLASH_OPT_KEY2           0x4C5D6E7FU
/**
  * @}
  */

/**
  * @}
  */

/* 导出宏 ---------------------------------------------------------------------*/
/** @defgroup FLASH_Exported_Macros FLASH 导出宏
  * @{
  */
/**
  * @brief  设置 FLASH 访问等待周期（Latency）。
  * @param  __LATENCY__ FLASH 等待周期取值，取决于具体型号与主频/供电电压。
  *         @note F407 在 168MHz @ 3.3V 下必须设置为 `FLASH_LATENCY_5`（5WS）。
  * @retval 无
  */
#define __HAL_FLASH_SET_LATENCY(__LATENCY__) (*(__IO uint8_t *)ACR_BYTE0_ADDRESS = (uint8_t)(__LATENCY__))

/**
  * @brief  读取当前 FLASH 访问等待周期（Latency）。
  * @retval 当前配置的等待周期值。
  */
#define __HAL_FLASH_GET_LATENCY()     (READ_BIT((FLASH->ACR), FLASH_ACR_LATENCY))

/**
  * @brief  使能 FLASH 预取缓冲（Prefetch Buffer）。
  * @retval 无
  */
#define __HAL_FLASH_PREFETCH_BUFFER_ENABLE()  (FLASH->ACR |= FLASH_ACR_PRFTEN)

/**
  * @brief  禁用 FLASH 预取缓冲（Prefetch Buffer）。
  * @retval 无
  */
#define __HAL_FLASH_PREFETCH_BUFFER_DISABLE()   (FLASH->ACR &= (~FLASH_ACR_PRFTEN))

/**
  * @brief  使能 FLASH 指令缓存（Instruction Cache / ICache）。
  * @retval 无
  */
#define __HAL_FLASH_INSTRUCTION_CACHE_ENABLE()  (FLASH->ACR |= FLASH_ACR_ICEN)

/**
  * @brief  禁用 FLASH 指令缓存（Instruction Cache / ICache）。
  * @retval 无
  */
#define __HAL_FLASH_INSTRUCTION_CACHE_DISABLE()   (FLASH->ACR &= (~FLASH_ACR_ICEN))

/**
  * @brief  使能 FLASH 数据缓存（Data Cache / DCache）。
  * @retval 无
  */
#define __HAL_FLASH_DATA_CACHE_ENABLE()  (FLASH->ACR |= FLASH_ACR_DCEN)

/**
  * @brief  禁用 FLASH 数据缓存（Data Cache / DCache）。
  * @retval 无
  */
#define __HAL_FLASH_DATA_CACHE_DISABLE()   (FLASH->ACR &= (~FLASH_ACR_DCEN))

/**
  * @brief  复位 FLASH 指令缓存（ICache）。
  * @note   仅在指令缓存已禁用时调用本宏。
  * @retval 无
  */
#define __HAL_FLASH_INSTRUCTION_CACHE_RESET() do {FLASH->ACR |= FLASH_ACR_ICRST;  \
                                                   FLASH->ACR &= ~FLASH_ACR_ICRST; \
                                                 }while(0U)

/**
  * @brief  复位 FLASH 数据缓存（DCache）。
  * @note   仅在数据缓存已禁用时调用本宏。
  * @retval 无
  */
#define __HAL_FLASH_DATA_CACHE_RESET() do {FLASH->ACR |= FLASH_ACR_DCRST;  \
                                            FLASH->ACR &= ~FLASH_ACR_DCRST; \
                                          }while(0U)
/**
  * @brief  使能指定的 FLASH 中断。
  * @param  __INTERRUPT__ FLASH 中断源，可为以下值的组合：
  *     @arg FLASH_IT_EOP：操作完成中断
  *     @arg FLASH_IT_ERR：错误中断
  * @retval 无
  */
#define __HAL_FLASH_ENABLE_IT(__INTERRUPT__)  (FLASH->CR |= (__INTERRUPT__))

/**
  * @brief  禁用指定的 FLASH 中断。
  * @param  __INTERRUPT__ FLASH 中断源，可为以下值的组合：
  *     @arg FLASH_IT_EOP：操作完成中断
  *     @arg FLASH_IT_ERR：错误中断
  * @retval 无
  */
#define __HAL_FLASH_DISABLE_IT(__INTERRUPT__)  (FLASH->CR &= ~(uint32_t)(__INTERRUPT__))

/**
  * @brief  查询指定的 FLASH 状态标志位。
  * @param  __FLAG__ 待查询的标志位，可为以下值的组合：
  *            @arg FLASH_FLAG_EOP   ：操作完成标志
  *            @arg FLASH_FLAG_OPERR ：操作错误标志
  *            @arg FLASH_FLAG_WRPERR：写保护错误标志
  *            @arg FLASH_FLAG_PGAERR：编程对齐错误标志
  *            @arg FLASH_FLAG_PGPERR：编程并行度错误标志
  *            @arg FLASH_FLAG_PGSERR：编程顺序错误标志
  *            @arg FLASH_FLAG_RDERR ：读保护错误标志（PCROP）(*)
  *            @arg FLASH_FLAG_BSY   ：忙标志
  *           (*) FLASH_FLAG_RDERR 在 STM32F405xx/407xx/415xx/417xx 上不可用
  * @retval 对应标志位状态（非零表示 SET，0 表示 RESET）。
  */
#define __HAL_FLASH_GET_FLAG(__FLAG__)   ((FLASH->SR & (__FLAG__)))

/**
  * @brief  清除指定的 FLASH 状态标志位（写 1 清零）。
  * @param  __FLAG__ 待清除的标志位，可为以下值的组合：
  *            @arg FLASH_FLAG_EOP   ：操作完成标志
  *            @arg FLASH_FLAG_OPERR ：操作错误标志
  *            @arg FLASH_FLAG_WRPERR：写保护错误标志
  *            @arg FLASH_FLAG_PGAERR：编程对齐错误标志
  *            @arg FLASH_FLAG_PGPERR：编程并行度错误标志
  *            @arg FLASH_FLAG_PGSERR：编程顺序错误标志
  *            @arg FLASH_FLAG_RDERR ：读保护错误标志（PCROP）(*)
  *           (*) FLASH_FLAG_RDERR 在 STM32F405xx/407xx/415xx/417xx 上不可用
  * @retval 无
  */
#define __HAL_FLASH_CLEAR_FLAG(__FLAG__)   (FLASH->SR = (__FLAG__))
/**
  * @}
  */

/* 包含 FLASH HAL 扩展模块 */
#include "stm32f4xx_hal_flash_ex.h"
#include "stm32f4xx_hal_flash_ramfunc.h"

/* 导出函数 -------------------------------------------------------------------*/
/** @addtogroup FLASH_Exported_Functions
  * @{
  */
/** @addtogroup FLASH_Exported_Functions_Group1
  * @{
  */
/* 编程操作与中断回调 **********************************************************/
HAL_StatusTypeDef HAL_FLASH_Program(uint32_t TypeProgram, uint32_t Address, uint64_t Data);
HAL_StatusTypeDef HAL_FLASH_Program_IT(uint32_t TypeProgram, uint32_t Address, uint64_t Data);
/* FLASH 中断处理函数 */
void HAL_FLASH_IRQHandler(void);
/* 非阻塞模式回调函数 */
void HAL_FLASH_EndOfOperationCallback(uint32_t ReturnValue);
void HAL_FLASH_OperationErrorCallback(uint32_t ReturnValue);
/**
  * @}
  */

/** @addtogroup FLASH_Exported_Functions_Group2
  * @{
  */
/* 外设控制函数（解锁/加锁/选项字节加载） ************************************/
HAL_StatusTypeDef HAL_FLASH_Unlock(void);
HAL_StatusTypeDef HAL_FLASH_Lock(void);
HAL_StatusTypeDef HAL_FLASH_OB_Unlock(void);
HAL_StatusTypeDef HAL_FLASH_OB_Lock(void);
/* 选项字节加载 */
HAL_StatusTypeDef HAL_FLASH_OB_Launch(void);
/**
  * @}
  */

/** @addtogroup FLASH_Exported_Functions_Group3
  * @{
  */
/* 外设状态查询与等待函数 ******************************************************/
uint32_t HAL_FLASH_GetError(void);
HAL_StatusTypeDef FLASH_WaitForLastOperation(uint32_t Timeout);
/**
  * @}
  */

/**
  * @}
  */
/* 私有类型 -------------------------------------------------------------------*/
/* 私有变量 -------------------------------------------------------------------*/
/** @defgroup FLASH_Private_Variables FLASH 私有变量
  * @{
  */

/**
  * @}
  */
/* 私有常量 -------------------------------------------------------------------*/
/** @defgroup FLASH_Private_Constants FLASH 私有常量
  * @{
  */

/**
  * @brief   ACR 寄存器字节 0（Bits[7:0]）基地址
  */
#define ACR_BYTE0_ADDRESS           0x40023C00U
/**
  * @brief   OPTCR 寄存器字节 0（Bits[7:0]）基地址
  */
#define OPTCR_BYTE0_ADDRESS         0x40023C14U
/**
  * @brief   OPTCR 寄存器字节 1（Bits[15:8]）基地址
  */
#define OPTCR_BYTE1_ADDRESS         0x40023C15U
/**
  * @brief   OPTCR 寄存器字节 2（Bits[23:16]）基地址
  */
#define OPTCR_BYTE2_ADDRESS         0x40023C16U
/**
  * @brief   OPTCR 寄存器字节 3（Bits[31:24]）基地址
  */
#define OPTCR_BYTE3_ADDRESS         0x40023C17U

/**
  * @}
  */

/* 私有宏 ---------------------------------------------------------------------*/
/** @defgroup FLASH_Private_Macros FLASH 私有宏
  * @{
  */

/** @defgroup FLASH_IS_FLASH_Definitions FLASH 输入参数断言检查私有宏
  * @{
  */
#define IS_FLASH_TYPEPROGRAM(VALUE)(((VALUE) == FLASH_TYPEPROGRAM_BYTE) || \
                                    ((VALUE) == FLASH_TYPEPROGRAM_HALFWORD) || \
                                    ((VALUE) == FLASH_TYPEPROGRAM_WORD) || \
                                    ((VALUE) == FLASH_TYPEPROGRAM_DOUBLEWORD))
/**
  * @}
  */

/**
  * @}
  */

/* 私有函数 -------------------------------------------------------------------*/
/** @defgroup FLASH_Private_Functions FLASH 私有函数
  * @{
  */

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

#endif /* __STM32F4xx_HAL_FLASH_H */
