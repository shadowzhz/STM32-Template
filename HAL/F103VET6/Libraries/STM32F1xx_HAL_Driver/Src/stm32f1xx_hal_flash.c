/**
  ******************************************************************************
  * @file    stm32f1xx_hal_flash.c
  * @author  MCD Application Team
  * @brief   FLASH HAL 模块驱动源文件。
  *          本文件提供用于管理片上内部 FLASH 存储器以下功能的固件函数：
  *           + 编程（写入）操作函数
  *           + 存储器控制函数（加锁/解锁、选项字节访问）
  *           + 外设状态与错误查询函数
  *
  @verbatim
  ==============================================================================
                        ##### FLASH 外设硬件特性 #####
  ==============================================================================
  [..] Flash 存储器接口负责管理 CPU 通过 AHB 总线的 I-Code（取指）与 D-Code（取数）
       对内部 Flash 的访问，并实现擦除、编程及读写保护机制。

  [..] Flash 存储器接口内置指令预取指系统（Prefetch），用于加速 CPU 取指执行。

  [..] FLASH 主要特性如下：
      (+) Flash 存储器读取操作
      (+) Flash 存储器编程/擦除操作
      (+) 读保护（RDP）与写保护（WRP）
      (+) I-Code 指令预取指缓冲
      (+) 选项字节（Option Bytes）编程

                     ##### 驱动使用指南 #####
  ==============================================================================
  [..]
      本驱动提供适用于所有 STM32F1xx 型号的 FLASH 配置与编程函数及宏定义。

      (#) FLASH 主存储器 I/O 编程函数：包含擦除和编程主存储区所需的全部接口：
        (++) 对 FLASH 控制接口执行解锁与上锁
        (++) 擦除函数：按页擦除、整片（或整 Bank）擦除
        (++) 编程函数：半字（16 位）、字（32 位）与双字（64 位）写入
      (#) FLASH 选项字节编程函数：包含管理选项字节所需的全部接口：
        (++) 对选项字节控制寄存器执行解锁与上锁
        (++) 设置/解除指定页的写保护（WRP）
        (++) 设置读保护等级（RDP）
        (++) 编程用户选项字节（IWDG/STOP/STDBY/BOOT1）
        (++) 触发选项字节重载（系统复位）
        (++) 擦除选项字节
        (++) 编程数据选项字节（DATA0/DATA1）
        (++) 读取写保护状态
        (++) 读取用户选项字节配置

      (#) 中断与标志位管理函数：包含以下接口：
        (++) 处理 FLASH 全局中断请求
        (++) 轮询等待上一次 FLASH 操作完成
        (++) 获取错误码与标志状态

  [..] 除上述函数外，本驱动还提供以下宏以直接控制底层硬件：

      (+) 设置/获取访问等待周期（Latency）
      (+) 使能/禁用预取指缓冲区（Prefetch Buffer）
      (+) 使能/禁用半周期访问（Half Cycle Access）
      (+) 使能/禁用 FLASH 中断
      (+) 查询与清除 FLASH 状态标志位

  @endverbatim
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

/* 包含文件 ------------------------------------------------------------------*/
#include "stm32f1xx_hal.h"

/** @addtogroup STM32F1xx_HAL_Driver
  * @{
  */

#ifdef HAL_FLASH_MODULE_ENABLED

/** @defgroup FLASH FLASH
  * @brief FLASH HAL 模块驱动
  * @{
  */

/* 私有类型 ------------------------------------------------------------------*/
/* 私有常量 ------------------------------------------------------------------*/
/** @defgroup FLASH_Private_Constants FLASH 私有常量
  * @{
  */
/**
  * @}
  */

/* 私有宏 --------------------------------------------------------------------*/
/** @defgroup FLASH_Private_Macros FLASH 私有宏
  * @{
  */

/**
  * @}
  */

/* 私有变量 ------------------------------------------------------------------*/
/** @defgroup FLASH_Private_Variables FLASH 私有变量
  * @{
  */
/* 中断模式下擦写流程使用的内部上下文变量 */
FLASH_ProcessTypeDef pFlash = {.ProcedureOnGoing = FLASH_PROC_NONE,
                                .DataRemaining = 0U,
                                .Address = 0U,
                                .Data = 0U,
                                .Lock = HAL_UNLOCKED,
                                .ErrorCode = HAL_FLASH_ERROR_NONE};
/**
  * @}
  */

/* 私有函数声明 --------------------------------------------------------------*/
/** @defgroup FLASH_Private_Functions FLASH 私有函数
  * @{
  */
static  void   FLASH_Program_HalfWord(uint32_t Address, uint16_t Data);
static  void   FLASH_SetErrorCode(void);
extern void    FLASH_PageErase(uint32_t PageAddress);
/**
  * @}
  */

/* 导出函数 ------------------------------------------------------------------*/
/** @defgroup FLASH_Exported_Functions FLASH 导出函数
  * @{
  */

/** @defgroup FLASH_Exported_Functions_Group1 编程操作函数
  *  @brief   编程操作函数
  *
@verbatim
@endverbatim
  * @{
  */

/**
  * @brief  在指定 Flash 地址阻塞式编程半字（16 位）、字（32 位）或双字（64 位）
  * @note   调用前必须先调用 HAL_FLASH_Unlock() 解锁 FLASH 接口；
  *         操作完成后应立即调用 HAL_FLASH_Lock() 重新上锁以防止误改写。
  *
  * @note   若同时请求擦除与编程操作，硬件会先完成擦除再执行编程。
  *
  * @note   新写入前目标地址必须已被擦除为全 0xFFFF（唯一例外是写入 0x0000，
  *         因 Flash 物理特性仅允许将位从 1 写为 0）。
  *
  * @param  TypeProgram:  指定编程宽度类型，取值见 @ref FLASH_Type_Program
  * @param  Address:      目标 Flash 物理编程地址
  * @param  Data:         待写入的数据（按小端序逐半字写入）
  *
  * @retval HAL_StatusTypeDef HAL 状态
  */
HAL_StatusTypeDef HAL_FLASH_Program(uint32_t TypeProgram, uint32_t Address, uint64_t Data)
{
  HAL_StatusTypeDef status = HAL_ERROR;
  uint8_t index = 0;
  uint8_t nbiterations = 0;

  /* 句柄加锁 */
  __HAL_LOCK(&pFlash);

  /* 参数合法性检查 */
  assert_param(IS_FLASH_TYPEPROGRAM(TypeProgram));
  assert_param(IS_FLASH_PROGRAM_ADDRESS(Address));

#if defined(FLASH_BANK2_END)
  if(Address <= FLASH_BANK1_END)
  {
#endif /* FLASH_BANK2_END */
    /* 等待 Bank1 上一次操作完成 */
    status = FLASH_WaitForLastOperation(FLASH_TIMEOUT_VALUE);
#if defined(FLASH_BANK2_END)
  }
  else
  {
    /* 等待 Bank2 上一次操作完成 */
    status = FLASH_WaitForLastOperationBank2(FLASH_TIMEOUT_VALUE);
  }
#endif /* FLASH_BANK2_END */

  if(status == HAL_OK)
  {
    if(TypeProgram == FLASH_TYPEPROGRAM_HALFWORD)
    {
      /* 半字（16 位）：执行 1 次写入 */
      nbiterations = 1U;
    }
    else if(TypeProgram == FLASH_TYPEPROGRAM_WORD)
    {
      /* 字（32 位 = 2 × 16 位）：执行 2 次半字写入 */
      nbiterations = 2U;
    }
    else
    {
      /* 双字（64 位 = 4 × 16 位）：执行 4 次半字写入 */
      nbiterations = 4U;
    }

    for (index = 0U; index < nbiterations; index++)
    {
      FLASH_Program_HalfWord((Address + (2U*index)), (uint16_t)(Data >> (16U*index)));

#if defined(FLASH_BANK2_END)
      if(Address <= FLASH_BANK1_END)
      {
#endif /* FLASH_BANK2_END */
        /* 等待 Bank1 本次半字写入完成 */
        status = FLASH_WaitForLastOperation(FLASH_TIMEOUT_VALUE);

        /* 写入完成后清除 PG 编程使能位 */
        CLEAR_BIT(FLASH->CR, FLASH_CR_PG);
#if defined(FLASH_BANK2_END)
      }
      else
      {
        /* 等待 Bank2 本次半字写入完成 */
        status = FLASH_WaitForLastOperationBank2(FLASH_TIMEOUT_VALUE);

        /* 写入完成后清除 Bank2 PG 编程使能位 */
        CLEAR_BIT(FLASH->CR2, FLASH_CR2_PG);
      }
#endif /* FLASH_BANK2_END */
      /* 发生错误时立即终止后续写入流程 */
      if (status != HAL_OK)
      {
        break;
      }
    }
  }

  /* 句柄解锁 */
  __HAL_UNLOCK(&pFlash);

  return status;
}

/**
  * @brief  使能中断以非阻塞方式在指定地址编程半字、字或双字
  * @note   调用前必须先调用 HAL_FLASH_Unlock() 解锁 FLASH 接口；
  *         在操作完成回调中应调用 HAL_FLASH_Lock() 重新上锁。
  *
  * @note   若同时请求擦除与编程操作，硬件会先完成擦除再执行编程。
  *
  * @param  TypeProgram: 指定编程宽度类型，取值见 @ref FLASH_Type_Program
  * @param  Address:     目标 Flash 物理编程地址
  * @param  Data:        待写入的数据
  *
  * @retval HAL_StatusTypeDef HAL 状态
  */
HAL_StatusTypeDef HAL_FLASH_Program_IT(uint32_t TypeProgram, uint32_t Address, uint64_t Data)
{
  HAL_StatusTypeDef status = HAL_OK;

  /* 参数合法性检查 */
  assert_param(IS_FLASH_TYPEPROGRAM(TypeProgram));
  assert_param(IS_FLASH_PROGRAM_ADDRESS(Address));

#if defined(FLASH_BANK2_END)
  /* 若已有异步流程正在执行，拒绝本次新请求 */
  if (pFlash.ProcedureOnGoing != FLASH_PROC_NONE)
  {
    return HAL_ERROR;
  }

  if(Address <= FLASH_BANK1_END)
  {
    /* 使能 Bank1 操作完成中断与错误中断 */
    __HAL_FLASH_ENABLE_IT(FLASH_IT_EOP_BANK1 | FLASH_IT_ERR_BANK1);

  }else
  {
    /* 使能 Bank2 操作完成中断与错误中断 */
    __HAL_FLASH_ENABLE_IT(FLASH_IT_EOP_BANK2 | FLASH_IT_ERR_BANK2);
  }
#else
  /* 使能操作完成中断与错误中断 */
  __HAL_FLASH_ENABLE_IT(FLASH_IT_EOP | FLASH_IT_ERR);
#endif /* FLASH_BANK2_END */

  pFlash.Address = Address;
  pFlash.Data = Data;

  if(TypeProgram == FLASH_TYPEPROGRAM_HALFWORD)
  {
    pFlash.ProcedureOnGoing = FLASH_PROC_PROGRAMHALFWORD;
    /* 半字（16 位）：剩余 1 次写入 */
    pFlash.DataRemaining = 1U;
  }
  else if(TypeProgram == FLASH_TYPEPROGRAM_WORD)
  {
    pFlash.ProcedureOnGoing = FLASH_PROC_PROGRAMWORD;
    /* 字（32 位 = 2 × 16 位）：剩余 2 次半字写入 */
    pFlash.DataRemaining = 2U;
  }
  else
  {
    pFlash.ProcedureOnGoing = FLASH_PROC_PROGRAMDOUBLEWORD;
    /* 双字（64 位 = 4 × 16 位）：剩余 4 次半字写入 */
    pFlash.DataRemaining = 4U;
  }

  /* 写入首个半字（16 位），后续在中断中续传 */
  FLASH_Program_HalfWord(Address, (uint16_t)Data);

  return status;
}

/**
  * @brief  FLASH 全局中断请求处理函数。
  * @retval 无
  */
void HAL_FLASH_IRQHandler(void)
{
  uint32_t addresstmp = 0U;

  /* 检查 FLASH 操作错误标志（写保护错误 / 编程错误） */
#if defined(FLASH_BANK2_END)
  if(__HAL_FLASH_GET_FLAG(FLASH_FLAG_WRPERR_BANK1) || __HAL_FLASH_GET_FLAG(FLASH_FLAG_PGERR_BANK1) || \
    (__HAL_FLASH_GET_FLAG(FLASH_FLAG_WRPERR_BANK2) || __HAL_FLASH_GET_FLAG(FLASH_FLAG_PGERR_BANK2)))
#else
  if(__HAL_FLASH_GET_FLAG(FLASH_FLAG_WRPERR) ||__HAL_FLASH_GET_FLAG(FLASH_FLAG_PGERR))
#endif /* FLASH_BANK2_END */
  {
    /* 保存出错地址并重置上下文地址 */
    addresstmp = pFlash.Address;
    /* 复位地址 */
    pFlash.Address = 0xFFFFFFFFU;

    /* 记录并清除底层错误标志 */
    FLASH_SetErrorCode();

    /* 调用用户操作错误回调函数 */
    HAL_FLASH_OperationErrorCallback(addresstmp);

    /* 终止当前正在进行的异步流程 */
    pFlash.ProcedureOnGoing = FLASH_PROC_NONE;
  }

  /* 检查 FLASH 操作结束标志（Bank1 或单 Bank） */
#if defined(FLASH_BANK2_END)
  if(__HAL_FLASH_GET_FLAG(FLASH_FLAG_EOP_BANK1))
  {
    /* 清除 Bank1 操作结束挂起位 */
    __HAL_FLASH_CLEAR_FLAG(FLASH_FLAG_EOP_BANK1);
#else
  if(__HAL_FLASH_GET_FLAG(FLASH_FLAG_EOP))
  {
    /* 清除操作结束挂起位 */
    __HAL_FLASH_CLEAR_FLAG(FLASH_FLAG_EOP);
#endif /* FLASH_BANK2_END */

    /* 仅在未发生错误且存在进行中流程时继续推进状态机 */
    if(pFlash.ProcedureOnGoing != FLASH_PROC_NONE)
    {
      if(pFlash.ProcedureOnGoing == FLASH_PROC_PAGEERASE)
      {
        /* 剩余待擦除页数减 1 */
        pFlash.DataRemaining--;

        /* 判断是否还有下一页需要擦除 */
        if(pFlash.DataRemaining != 0U)
        {
          addresstmp = pFlash.Address;
          /* 通知用户当前已擦除完成的页地址 */
          HAL_FLASH_EndOfOperationCallback(addresstmp);

          /* 地址递增到下一页 */
          addresstmp = pFlash.Address + FLASH_PAGE_SIZE;
          pFlash.Address = addresstmp;

          /* 单页擦除完成后先清除 PER 位，再启动下一页擦除 */
          CLEAR_BIT(FLASH->CR, FLASH_CR_PER);

          FLASH_PageErase(addresstmp);
        }
        else
        {
          /* 全部页擦除完成：复位地址、清空流程状态并回调通知（0xFFFFFFFF） */
          pFlash.Address = addresstmp = 0xFFFFFFFFU;
          pFlash.ProcedureOnGoing = FLASH_PROC_NONE;
          /* 调用用户操作完成回调函数 */
          HAL_FLASH_EndOfOperationCallback(addresstmp);
        }
      }
      else if(pFlash.ProcedureOnGoing == FLASH_PROC_MASSERASE)
      {
        /* 整片擦除完成，清除 MER 位 */
        CLEAR_BIT(FLASH->CR, FLASH_CR_MER);

#if defined(FLASH_BANK2_END)
        /* 若另一个 Bank 没有挂起的整片擦除，则结束整片擦除流程 */
        if (HAL_IS_BIT_CLR(FLASH->CR2, FLASH_CR2_MER))
        {
#endif /* FLASH_BANK2_END */
          /* 整片擦除结束，调用用户操作完成回调 */
          HAL_FLASH_EndOfOperationCallback(0U);

          /* 结束整片擦除流程 */
          pFlash.ProcedureOnGoing = FLASH_PROC_NONE;
        }
#if defined(FLASH_BANK2_END)
      }
#endif /* FLASH_BANK2_END */
      else
      {
        /* 剩余待编程半字计数减 1 */
        pFlash.DataRemaining--;

        /* 判断是否还有下一个 16 位半字需要写入 */
        if(pFlash.DataRemaining != 0U)
        {
          /* 目标地址步进 2 字节 */
          pFlash.Address += 2U;
          addresstmp = pFlash.Address;

          /* 数据右移 16 位准备下一个半字 */
          pFlash.Data = (pFlash.Data >> 16U);

          /* 单次半字写入完成后清除 PG 位 */
          CLEAR_BIT(FLASH->CR, FLASH_CR_PG);

          /* 继续编程下一个半字（16 位） */
          FLASH_Program_HalfWord(addresstmp, (uint16_t)pFlash.Data);
        }
        else
        {
          /* 编程流程全部结束，按写入宽度还原起始地址并回调通知 */
          if (pFlash.ProcedureOnGoing == FLASH_PROC_PROGRAMHALFWORD)
          {
            HAL_FLASH_EndOfOperationCallback(pFlash.Address);
          }
          else if (pFlash.ProcedureOnGoing == FLASH_PROC_PROGRAMWORD)
          {
            HAL_FLASH_EndOfOperationCallback(pFlash.Address - 2U);
          }
          else
          {
            HAL_FLASH_EndOfOperationCallback(pFlash.Address - 6U);
          }

          /* 复位地址并结束编程流程 */
          pFlash.Address = 0xFFFFFFFFU;
          pFlash.ProcedureOnGoing = FLASH_PROC_NONE;
        }
      }
    }
  }

#if defined(FLASH_BANK2_END)
  /* 检查 FLASH Bank2 操作结束标志 */
  if(__HAL_FLASH_GET_FLAG( FLASH_FLAG_EOP_BANK2))
  {
    /* 清除 Bank2 操作结束挂起位 */
    __HAL_FLASH_CLEAR_FLAG(FLASH_FLAG_EOP_BANK2);

    /* 仅在未发生错误且存在进行中流程时继续推进状态机 */
    if(pFlash.ProcedureOnGoing != FLASH_PROC_NONE)
    {
      if(pFlash.ProcedureOnGoing == FLASH_PROC_PAGEERASE)
      {
        /* 剩余待擦除页数减 1 */
        pFlash.DataRemaining--;

        /* 判断是否还有下一页需要擦除 */
        if(pFlash.DataRemaining != 0U)
        {
          /* 通知用户当前已擦除完成的页地址 */
          HAL_FLASH_EndOfOperationCallback(pFlash.Address);

          /* 地址递增到下一页 */
          pFlash.Address += FLASH_PAGE_SIZE;
          addresstmp = pFlash.Address;

          /* 单页擦除完成后先清除 Bank2 PER 位，再启动下一页擦除 */
          CLEAR_BIT(FLASH->CR2, FLASH_CR2_PER);

          FLASH_PageErase(addresstmp);
        }
        else
        {
          /* 全部页擦除完成：复位地址并终止流程 */
          pFlash.Address = 0xFFFFFFFFU;
          pFlash.ProcedureOnGoing = FLASH_PROC_NONE;

          /* 调用用户操作完成回调函数 */
          HAL_FLASH_EndOfOperationCallback(pFlash.Address);
        }
      }
      else if(pFlash.ProcedureOnGoing == FLASH_PROC_MASSERASE)
      {
        /* 整片擦除完成，清除 Bank2 MER 位 */
        CLEAR_BIT(FLASH->CR2, FLASH_CR2_MER);

        if (HAL_IS_BIT_CLR(FLASH->CR, FLASH_CR_MER))
        {
          /* 两个 Bank 的整片擦除均已结束，回调通知用户 */
          HAL_FLASH_EndOfOperationCallback(0U);

          pFlash.ProcedureOnGoing = FLASH_PROC_NONE;
        }
      }
      else
      {
        /* 剩余待编程半字计数减 1 */
        pFlash.DataRemaining--;

        /* 判断是否还有下一个 16 位半字需要写入 */
        if(pFlash.DataRemaining != 0U)
        {
          /* 目标地址步进 2 字节 */
          pFlash.Address += 2U;
          addresstmp = pFlash.Address;

          /* 数据右移 16 位准备下一个半字 */
          pFlash.Data = (pFlash.Data >> 16U);

          /* 单次半字写入完成后清除 Bank2 PG 位 */
          CLEAR_BIT(FLASH->CR2, FLASH_CR2_PG);

          /* 继续编程下一个半字（16 位） */
          FLASH_Program_HalfWord(addresstmp, (uint16_t)pFlash.Data);
        }
        else
        {
          /* 编程流程全部结束，按写入宽度还原起始地址并回调通知 */
          if (pFlash.ProcedureOnGoing == FLASH_PROC_PROGRAMHALFWORD)
          {
            HAL_FLASH_EndOfOperationCallback(pFlash.Address);
          }
          else if (pFlash.ProcedureOnGoing == FLASH_PROC_PROGRAMWORD)
          {
            HAL_FLASH_EndOfOperationCallback(pFlash.Address-2U);
          }
          else
          {
            HAL_FLASH_EndOfOperationCallback(pFlash.Address-6U);
          }

          /* 复位地址并结束编程流程 */
          pFlash.Address = 0xFFFFFFFFU;
          pFlash.ProcedureOnGoing = FLASH_PROC_NONE;
        }
      }
    }
  }
#endif

  if(pFlash.ProcedureOnGoing == FLASH_PROC_NONE)
  {
#if defined(FLASH_BANK2_END)
    /* 所有操作完成，清除两个 Bank 的 PG、PER 与 MER 控制位 */
    CLEAR_BIT(FLASH->CR, (FLASH_CR_PG | FLASH_CR_PER | FLASH_CR_MER));
    CLEAR_BIT(FLASH->CR2, (FLASH_CR2_PG | FLASH_CR2_PER | FLASH_CR2_MER));

    /* 关闭两个 Bank 的操作结束与错误中断 */
    __HAL_FLASH_DISABLE_IT(FLASH_IT_EOP_BANK1 | FLASH_IT_ERR_BANK1 | FLASH_IT_EOP_BANK2 | FLASH_IT_ERR_BANK2);
#else
    /* 所有操作完成，清除 PG、PER 与 MER 控制位 */
    CLEAR_BIT(FLASH->CR, (FLASH_CR_PG | FLASH_CR_PER | FLASH_CR_MER));

    /* 关闭操作结束与错误中断 */
    __HAL_FLASH_DISABLE_IT(FLASH_IT_EOP | FLASH_IT_ERR);
#endif /* FLASH_BANK2_END */

  }
}

/**
  * @brief  FLASH 操作完成中断回调函数
  * @param  ReturnValue: 含义取决于当前执行的异步流程：
  *                 - 整片擦除（Mass Erase）：无有效地址（固定为 0）
  *                 - 按页擦除（Pages Erase）：刚刚擦除完成的页地址
  *                   （若为 0xFFFFFFFF，表示所有选定页均已擦除完成）
  *                 - 编程写入（Program）：完成写入的目标起始地址
  * @retval 无
  */
__weak void HAL_FLASH_EndOfOperationCallback(uint32_t ReturnValue)
{
  /* 防止未使用参数触发编译警告 */
  UNUSED(ReturnValue);

  /* 注意：不应直接修改本弱函数实现；如需回调通知，请在用户文件中重新实现
           HAL_FLASH_EndOfOperationCallback()。
   */
}

/**
  * @brief  FLASH 操作错误中断回调函数
  * @param  ReturnValue: 含义取决于当前执行的异步流程：
  *                 - 整片擦除（Mass Erase）：无有效返回值
  *                 - 按页擦除（Pages Erase）：发生错误的页地址
  *                 - 编程写入（Program）：发生错误的目标编程地址
  * @retval 无
  */
__weak void HAL_FLASH_OperationErrorCallback(uint32_t ReturnValue)
{
  /* 防止未使用参数触发编译警告 */
  UNUSED(ReturnValue);

  /* 注意：不应直接修改本弱函数实现；如需错误处理，请在用户文件中重新实现
           HAL_FLASH_OperationErrorCallback()。
   */
}

/**
  * @}
  */

/** @defgroup FLASH_Exported_Functions_Group2 外设控制函数
 *  @brief   控制与加解锁管理函数
 *
@verbatim
 ===============================================================================
                      ##### 外设控制函数 #####
 ===============================================================================
    [..]
    本子组函数用于控制 FLASH 存储器的写保护锁与选项字节锁。

@endverbatim
  * @{
  */

/**
  * @brief  解锁 FLASH 控制寄存器访问权限
  * @retval HAL 状态
  */
HAL_StatusTypeDef HAL_FLASH_Unlock(void)
{
  HAL_StatusTypeDef status = HAL_OK;

  if(READ_BIT(FLASH->CR, FLASH_CR_LOCK) != RESET)
  {
    /* 依次写入硬件密钥序列以解锁 Bank1 FLASH 寄存器 */
    WRITE_REG(FLASH->KEYR, FLASH_KEY1);
    WRITE_REG(FLASH->KEYR, FLASH_KEY2);

    /* 校验是否已成功解锁 */
    if(READ_BIT(FLASH->CR, FLASH_CR_LOCK) != RESET)
    {
      status = HAL_ERROR;
    }
  }
#if defined(FLASH_BANK2_END)
  if(READ_BIT(FLASH->CR2, FLASH_CR2_LOCK) != RESET)
  {
    /* 依次写入硬件密钥序列以解锁 Bank2 FLASH 寄存器 */
    WRITE_REG(FLASH->KEYR2, FLASH_KEY1);
    WRITE_REG(FLASH->KEYR2, FLASH_KEY2);

    /* 校验 Bank2 是否已成功解锁 */
    if(READ_BIT(FLASH->CR2, FLASH_CR2_LOCK) != RESET)
    {
      status = HAL_ERROR;
    }
  }
#endif /* FLASH_BANK2_END */

  return status;
}

/**
  * @brief  锁定 FLASH 控制寄存器访问权限
  * @retval HAL 状态
  */
HAL_StatusTypeDef HAL_FLASH_Lock(void)
{
  /* 置位 LOCK 位以锁定 Bank1 FLASH 寄存器 */
  SET_BIT(FLASH->CR, FLASH_CR_LOCK);

#if defined(FLASH_BANK2_END)
  /* 置位 Bank2 LOCK 位以锁定 Bank2 FLASH 寄存器 */
  SET_BIT(FLASH->CR2, FLASH_CR2_LOCK);

#endif /* FLASH_BANK2_END */
  return HAL_OK;
}

/**
  * @brief  解锁 FLASH 选项字节控制寄存器访问权限。
  * @retval HAL 状态
  */
HAL_StatusTypeDef HAL_FLASH_OB_Unlock(void)
{
  if (HAL_IS_BIT_CLR(FLASH->CR, FLASH_CR_OPTWRE))
  {
    /* 写入选项字节密钥序列以允许选项字节编程 */
    WRITE_REG(FLASH->OPTKEYR, FLASH_OPTKEY1);
    WRITE_REG(FLASH->OPTKEYR, FLASH_OPTKEY2);
  }
  else
  {
    return HAL_ERROR;
  }

  return HAL_OK;
}

/**
  * @brief  锁定 FLASH 选项字节控制寄存器访问权限。
  * @retval HAL 状态
  */
HAL_StatusTypeDef HAL_FLASH_OB_Lock(void)
{
  /* 清除 OPTWRE 位以禁止对选项字节寄存器的写访问 */
  CLEAR_BIT(FLASH->CR, FLASH_CR_OPTWRE);

  return HAL_OK;
}

/**
  * @brief  触发选项字节重载。
  * @note   本函数会主动触发 MCU 系统复位，使新写入的选项字节生效。
  * @retval 无
  */
void HAL_FLASH_OB_Launch(void)
{
  /* 发起系统复位请求以重新加载选项字节 */
  HAL_NVIC_SystemReset();
}

/**
  * @}
  */

/** @defgroup FLASH_Exported_Functions_Group3 外设错误查询函数
 *  @brief    外设错误查询函数
 *
@verbatim
 ===============================================================================
                      ##### 外设错误查询函数 #####
 ===============================================================================
    [..]
    本子组函数用于在运行时获取 FLASH 外设发生的错误码。

@endverbatim
  * @{
  */

/**
  * @brief  获取最近一次记录的 FLASH 错误码。
  * @retval FLASH_ErrorCode 返回值为以下掩码的组合：
  *            @ref FLASH_Error_Codes
  */
uint32_t HAL_FLASH_GetError(void)
{
   return pFlash.ErrorCode;
}

/**
  * @}
  */

/**
  * @}
  */

/** @addtogroup FLASH_Private_Functions
 * @{
 */

/**
  * @brief  在指定 Flash 地址写入一个半字（16 位）。
  * @param  Address 指定待写入的目标地址。
  * @param  Data    指定待写入的 16 位数据。
  * @retval 无
  */
static void FLASH_Program_HalfWord(uint32_t Address, uint16_t Data)
{
  /* 清除错误上下文 */
  pFlash.ErrorCode = HAL_FLASH_ERROR_NONE;

#if defined(FLASH_BANK2_END)
  if(Address <= FLASH_BANK1_END)
  {
#endif /* FLASH_BANK2_END */
    /* 置位 Bank1 PG 位，准备写入新数据 */
    SET_BIT(FLASH->CR, FLASH_CR_PG);
#if defined(FLASH_BANK2_END)
  }
  else
  {
    /* 置位 Bank2 PG 位，准备写入新数据 */
    SET_BIT(FLASH->CR2, FLASH_CR2_PG);
  }
#endif /* FLASH_BANK2_END */

  /* 向目标地址写入 16 位半字数据（触发硬件编程） */
  *(__IO uint16_t*)Address = Data;
}

/**
  * @brief  轮询等待 Bank1 上一次 FLASH 操作完成。
  * @param  Timeout  操作最大超时时间（单位 ms，或 HAL_MAX_DELAY）
  * @retval HAL 状态
  */
HAL_StatusTypeDef FLASH_WaitForLastOperation(uint32_t Timeout)
{
  /* 通过轮询等待 BUSY 标志清零来判定 FLASH 操作完成。
     即使操作失败，硬件也会清除 BUSY 并置位相应的错误标志。 */

  uint32_t tickstart = HAL_GetTick();

  while(__HAL_FLASH_GET_FLAG(FLASH_FLAG_BSY))
  {
    if (Timeout != HAL_MAX_DELAY)
    {
      if((Timeout == 0U) || ((HAL_GetTick()-tickstart) > Timeout))
      {
        return HAL_TIMEOUT;
      }
    }
  }

  /* 检查 FLASH 操作结束标志 */
  if (__HAL_FLASH_GET_FLAG(FLASH_FLAG_EOP))
  {
    /* 清除操作结束挂起位（写 1 清零） */
    __HAL_FLASH_CLEAR_FLAG(FLASH_FLAG_EOP);
  }

  if(__HAL_FLASH_GET_FLAG(FLASH_FLAG_WRPERR)  ||
     __HAL_FLASH_GET_FLAG(FLASH_FLAG_OPTVERR) ||
     __HAL_FLASH_GET_FLAG(FLASH_FLAG_PGERR))
  {
    /* 保存错误码并清除硬件错误标志 */
    FLASH_SetErrorCode();
    return HAL_ERROR;
  }

  /* 未检测到任何错误标志，操作成功 */
  return HAL_OK;
}

#if defined(FLASH_BANK2_END)
/**
  * @brief  轮询等待 Bank2 上一次 FLASH 操作完成。
  * @param  Timeout 操作最大超时时间（单位 ms，或 HAL_MAX_DELAY）
  * @retval HAL_StatusTypeDef HAL 状态
  */
HAL_StatusTypeDef FLASH_WaitForLastOperationBank2(uint32_t Timeout)
{
  /* 通过轮询等待 Bank2 BUSY 标志清零来判定操作完成。
     即使操作失败，硬件也会清除 BUSY 并置位相应的错误标志。 */

  uint32_t tickstart = HAL_GetTick();

  while(__HAL_FLASH_GET_FLAG(FLASH_FLAG_BSY_BANK2))
  {
    if (Timeout != HAL_MAX_DELAY)
    {
      if((Timeout == 0U) || ((HAL_GetTick()-tickstart) > Timeout))
      {
        return HAL_TIMEOUT;
      }
    }
  }

  /* 检查 Bank2 操作结束标志 */
  if (__HAL_FLASH_GET_FLAG(FLASH_FLAG_EOP_BANK2))
  {
    /* 清除 Bank2 操作结束挂起位 */
    __HAL_FLASH_CLEAR_FLAG(FLASH_FLAG_EOP_BANK2);
  }

  if(__HAL_FLASH_GET_FLAG(FLASH_FLAG_WRPERR_BANK2) || __HAL_FLASH_GET_FLAG(FLASH_FLAG_PGERR_BANK2))
  {
    /* 保存错误码并清除硬件错误标志 */
    FLASH_SetErrorCode();
    return HAL_ERROR;
  }

  /* 未检测到错误标志，操作成功 */
  return HAL_OK;

}
#endif /* FLASH_BANK2_END */

/**
  * @brief  将硬件 FLASH 错误标志映射保存到 pFlash.ErrorCode 并清除挂起标志。
  * @retval 无
  */
static void FLASH_SetErrorCode(void)
{
  uint32_t flags = 0U;

#if defined(FLASH_BANK2_END)
  if(__HAL_FLASH_GET_FLAG(FLASH_FLAG_WRPERR) || __HAL_FLASH_GET_FLAG(FLASH_FLAG_WRPERR_BANK2))
#else
  if(__HAL_FLASH_GET_FLAG(FLASH_FLAG_WRPERR))
#endif /* FLASH_BANK2_END */
  {
    pFlash.ErrorCode |= HAL_FLASH_ERROR_WRP;
#if defined(FLASH_BANK2_END)
    flags |= FLASH_FLAG_WRPERR | FLASH_FLAG_WRPERR_BANK2;
#else
    flags |= FLASH_FLAG_WRPERR;
#endif /* FLASH_BANK2_END */
  }
#if defined(FLASH_BANK2_END)
  if(__HAL_FLASH_GET_FLAG(FLASH_FLAG_PGERR) || __HAL_FLASH_GET_FLAG(FLASH_FLAG_PGERR_BANK2))
#else
  if(__HAL_FLASH_GET_FLAG(FLASH_FLAG_PGERR))
#endif /* FLASH_BANK2_END */
  {
    pFlash.ErrorCode |= HAL_FLASH_ERROR_PROG;
#if defined(FLASH_BANK2_END)
    flags |= FLASH_FLAG_PGERR | FLASH_FLAG_PGERR_BANK2;
#else
    flags |= FLASH_FLAG_PGERR;
#endif /* FLASH_BANK2_END */
  }
  if(__HAL_FLASH_GET_FLAG(FLASH_FLAG_OPTVERR))
  {
    pFlash.ErrorCode |= HAL_FLASH_ERROR_OPTV;
  __HAL_FLASH_CLEAR_FLAG(FLASH_FLAG_OPTVERR);
  }

  /* 清除 FLASH 错误挂起标志位 */
  __HAL_FLASH_CLEAR_FLAG(flags);
}
/**
  * @}
  */

/**
  * @}
  */

#endif /* HAL_FLASH_MODULE_ENABLED */

/**
  * @}
  */
