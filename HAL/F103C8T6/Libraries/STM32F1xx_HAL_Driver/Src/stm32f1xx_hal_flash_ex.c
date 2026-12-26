/**
  ******************************************************************************
  * @file    stm32f1xx_hal_flash_ex.c
  * @author  MCD Application Team
  * @brief   FLASH HAL 扩展模块驱动源文件（擦除与选项字节管理）。
  *
  *          本文件提供用于管理 FLASH 外设以下扩展功能的固件函数：
  *           + 扩展 I/O 擦除操作函数（按页擦除 / 整片擦除）
  *           + 扩展选项字节控制函数（写保护、读保护、用户选项与用户数据）
  *
  @verbatim
  ==============================================================================
               ##### Flash 外设扩展功能 #####
  ==============================================================================

                      ##### 驱动使用指南 #####
  ==============================================================================
  [..] 本驱动提供适用于所有 STM32F1xxx 型号的 FLASH 擦除与选项字节配置函数，包含：

        (++) 开启/解除指定 Flash 页的写保护（WRP）
        (++) 编程用户选项字节（USER / DATA）
        (++) 设置与读取读保护等级（RDP）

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

/** @addtogroup FLASH
  * @{
  */
/** @addtogroup FLASH_Private_Variables
 * @{
 */
/* 中断模式下擦除页所使用的外部上下文变量 */
extern FLASH_ProcessTypeDef pFlash;
/**
  * @}
  */

/**
  * @}
  */

/** @defgroup FLASHEx FLASHEx
  * @brief FLASH HAL 扩展模块驱动
  * @{
  */

/* 私有类型 ------------------------------------------------------------------*/
/* 私有常量 ------------------------------------------------------------------*/
/** @defgroup FLASHEx_Private_Constants FLASHEx 私有常量
 * @{
 */
#define FLASH_POSITION_IWDGSW_BIT        FLASH_OBR_IWDG_SW_Pos
#define FLASH_POSITION_OB_USERDATA0_BIT  FLASH_OBR_DATA0_Pos
#define FLASH_POSITION_OB_USERDATA1_BIT  FLASH_OBR_DATA1_Pos
/**
  * @}
  */

/* 私有宏 --------------------------------------------------------------------*/
/** @defgroup FLASHEx_Private_Macros FLASHEx 私有宏
  * @{
  */
/**
  * @}
  */

/* 私有变量 ------------------------------------------------------------------*/
/* 私有函数声明 --------------------------------------------------------------*/
/** @defgroup FLASHEx_Private_Functions FLASHEx 私有函数
 * @{
 */
/* 擦除操作 */
static void              FLASH_MassErase(uint32_t Banks);
void    FLASH_PageErase(uint32_t PageAddress);

/* 选项字节控制 */
static HAL_StatusTypeDef FLASH_OB_EnableWRP(uint32_t WriteProtectPage);
static HAL_StatusTypeDef FLASH_OB_DisableWRP(uint32_t WriteProtectPage);
static HAL_StatusTypeDef FLASH_OB_RDP_LevelConfig(uint8_t ReadProtectLevel);
static HAL_StatusTypeDef FLASH_OB_UserConfig(uint8_t UserConfig);
static HAL_StatusTypeDef FLASH_OB_ProgramData(uint32_t Address, uint8_t Data);
static uint32_t          FLASH_OB_GetWRP(void);
static uint32_t          FLASH_OB_GetRDP(void);
static uint8_t           FLASH_OB_GetUser(void);

/**
  * @}
  */

/* 导出函数 ------------------------------------------------------------------*/
/** @defgroup FLASHEx_Exported_Functions FLASHEx 导出函数
  * @{
  */

/** @defgroup FLASHEx_Exported_Functions_Group1 FLASHEx 存储器擦除函数
 *  @brief   FLASH 存储器擦除函数
  *
@verbatim
  ==============================================================================
                ##### FLASH 擦除操作函数 #####
  ==============================================================================

    [..] FLASH 存储器擦除接口包含以下两个函数：
    (+) HAL_FLASHEx_Erase：阻塞式擦除，仅当擦除完成或失败后返回
    (+) HAL_FLASHEx_Erase_IT：中断式擦除，全部完成时触发
        HAL_FLASH_EndOfOperationCallback(0xFFFFFFFF)

    [..] 任何擦除操作都必须遵循以下标准步骤：
    (#) 调用 HAL_FLASH_Unlock() 解锁 Flash 控制寄存器。
    (#) 调用擦除函数擦除目标页（或整片）。
    (#) 调用 HAL_FLASH_Lock() 重新上锁（强烈建议，以防意外改写固件）。

@endverbatim
  * @{
  */


/**
  * @brief  阻塞式执行整片擦除或擦除指定的连续 FLASH 页
  * @note   调用前必须先调用 @ref HAL_FLASH_Unlock() 解锁；
  *         完成后应调用 @ref HAL_FLASH_Lock() 锁定 Flash 访问权限（防止误操作破坏代码）。
  * @param[in]  pEraseInit 指向 FLASH_EraseInitTypeDef 配置结构体的指针。
  *
  * @param[out]  PageError 指向错误页地址变量的指针；出错时填入故障页地址
  *              （若为 0xFFFFFFFF 表示全部目标页均已成功擦除）。
  *              @warning 按页擦除模式下 PageError 不可传 NULL。
  *
  * @retval HAL_StatusTypeDef HAL 状态
  */
HAL_StatusTypeDef HAL_FLASHEx_Erase(FLASH_EraseInitTypeDef *pEraseInit, uint32_t *PageError)
{
  HAL_StatusTypeDef status = HAL_ERROR;
  uint32_t address = 0U;

  /* 句柄加锁 */
  __HAL_LOCK(&pFlash);

  /* 参数合法性检查 */
  assert_param(IS_FLASH_TYPEERASE(pEraseInit->TypeErase));

  if (pEraseInit->TypeErase == FLASH_TYPEERASE_MASSERASE)
  {
#if defined(FLASH_BANK2_END)
    if (pEraseInit->Banks == FLASH_BANK_BOTH)
    {
      /* 请求同时整片擦除 Bank1 与 Bank2 */
      /* 等待两个 Bank 上一次操作均完成 */
      if ((FLASH_WaitForLastOperation((uint32_t)FLASH_TIMEOUT_VALUE) == HAL_OK) && \
          (FLASH_WaitForLastOperationBank2((uint32_t)FLASH_TIMEOUT_VALUE) == HAL_OK))
      {
        /* 执行双 Bank 整片擦除 */
        FLASH_MassErase(FLASH_BANK_BOTH);

        /* 等待双 Bank 擦除完成 */
        if ((FLASH_WaitForLastOperation((uint32_t)FLASH_TIMEOUT_VALUE) == HAL_OK) && \
            (FLASH_WaitForLastOperationBank2((uint32_t)FLASH_TIMEOUT_VALUE) == HAL_OK))
        {
          status = HAL_OK;
        }

        /* 擦除完成后清除 MER 整片擦除使能位 */
        CLEAR_BIT(FLASH->CR, FLASH_CR_MER);
        CLEAR_BIT(FLASH->CR2, FLASH_CR2_MER);
      }
    }
    else if (pEraseInit->Banks == FLASH_BANK_2)
    {
      /* 请求整片擦除 Bank2 */
      /* 等待 Bank2 上一次操作完成 */
      if (FLASH_WaitForLastOperationBank2((uint32_t)FLASH_TIMEOUT_VALUE) == HAL_OK)
      {
        /* 执行 Bank2 整片擦除 */
        FLASH_MassErase(FLASH_BANK_2);

        /* 等待 Bank2 擦除完成 */
        status = FLASH_WaitForLastOperationBank2((uint32_t)FLASH_TIMEOUT_VALUE);

        /* 擦除完成后清除 Bank2 MER 位 */
        CLEAR_BIT(FLASH->CR2, FLASH_CR2_MER);
      }
    }
    else
#endif /* FLASH_BANK2_END */
    {
      /* 请求整片擦除 Bank1 */
      /* 等待 Bank1 上一次操作完成 */
      if (FLASH_WaitForLastOperation((uint32_t)FLASH_TIMEOUT_VALUE) == HAL_OK)
      {
        /* 执行 Bank1 整片擦除 */
        FLASH_MassErase(FLASH_BANK_1);

        /* 等待 Bank1 擦除完成 */
        status = FLASH_WaitForLastOperation((uint32_t)FLASH_TIMEOUT_VALUE);

        /* 擦除完成后清除 MER 位 */
        CLEAR_BIT(FLASH->CR, FLASH_CR_MER);
      }
    }
  }
  else
  {
    /* 请求按页擦除 */
    /* 参数合法性检查 */
    assert_param(IS_FLASH_PROGRAM_ADDRESS(pEraseInit->PageAddress));
    assert_param(IS_FLASH_NB_PAGES(pEraseInit->PageAddress, pEraseInit->NbPages));

#if defined(FLASH_BANK2_END)
    /* 目标页地址位于 Bank2 */
    if(pEraseInit->PageAddress > FLASH_BANK1_END)
    {
      /* 等待 Bank2 上一次操作完成 */
      if (FLASH_WaitForLastOperationBank2((uint32_t)FLASH_TIMEOUT_VALUE) == HAL_OK)
      {
        /* 初始化 PageError 为全部成功标志 */
        *PageError = 0xFFFFFFFFU;

        /* 逐页循环擦除 */
        for(address = pEraseInit->PageAddress;
            address < (pEraseInit->PageAddress + (pEraseInit->NbPages)*FLASH_PAGE_SIZE);
            address += FLASH_PAGE_SIZE)
        {
          FLASH_PageErase(address);

          /* 等待当前页擦除完成 */
          status = FLASH_WaitForLastOperationBank2((uint32_t)FLASH_TIMEOUT_VALUE);

          /* 单页擦除完成后清除 Bank2 PER 位 */
          CLEAR_BIT(FLASH->CR2, FLASH_CR2_PER);

          if (status != HAL_OK)
          {
            /* 发生错误时终止擦除并返回出错页地址 */
            *PageError = address;
            break;
          }
        }
      }
    }
    else
#endif /* FLASH_BANK2_END */
   {
      /* 目标页地址位于 Bank1 */
      /* 等待 Bank1 上一次操作完成 */
      if (FLASH_WaitForLastOperation((uint32_t)FLASH_TIMEOUT_VALUE) == HAL_OK)
      {
        /* 初始化 PageError 为全部成功标志 */
        *PageError = 0xFFFFFFFFU;

        /* 逐页循环擦除 */
        for(address = pEraseInit->PageAddress;
            address < ((pEraseInit->NbPages * FLASH_PAGE_SIZE) + pEraseInit->PageAddress);
            address += FLASH_PAGE_SIZE)
        {
          FLASH_PageErase(address);

          /* 等待当前页擦除完成 */
          status = FLASH_WaitForLastOperation((uint32_t)FLASH_TIMEOUT_VALUE);

          /* 单页擦除完成后清除 PER 位 */
          CLEAR_BIT(FLASH->CR, FLASH_CR_PER);

          if (status != HAL_OK)
          {
            /* 发生错误时终止擦除并返回出错页地址 */
            *PageError = address;
            break;
          }
        }
      }
    }
  }

  /* 句柄解锁 */
  __HAL_UNLOCK(&pFlash);

  return status;
}

/**
  * @brief  使能中断以非阻塞方式执行整片擦除或按页擦除
  * @note   调用前必须先调用 @ref HAL_FLASH_Unlock() 解锁；
  *         全部擦除完成后应在回调中调用 @ref HAL_FLASH_Lock() 重新上锁。
  * @param  pEraseInit 指向 FLASH_EraseInitTypeDef 配置结构体的指针。
  *
  * @retval HAL_StatusTypeDef HAL 状态
  */
HAL_StatusTypeDef HAL_FLASHEx_Erase_IT(FLASH_EraseInitTypeDef *pEraseInit)
{
  HAL_StatusTypeDef status = HAL_OK;

  /* 若已有异步流程正在执行，拒绝本次新请求 */
  if (pFlash.ProcedureOnGoing != FLASH_PROC_NONE)
  {
    return HAL_ERROR;
  }

  /* 参数合法性检查 */
  assert_param(IS_FLASH_TYPEERASE(pEraseInit->TypeErase));

  /* 使能 Bank1 操作结束与错误中断 */
  __HAL_FLASH_ENABLE_IT(FLASH_IT_EOP | FLASH_IT_ERR);

#if defined(FLASH_BANK2_END)
  /* 使能 Bank2 操作结束与错误中断 */
  __HAL_FLASH_ENABLE_IT(FLASH_IT_EOP_BANK2 | FLASH_IT_ERR_BANK2);

#endif
  if (pEraseInit->TypeErase == FLASH_TYPEERASE_MASSERASE)
  {
    /* 启动整片擦除流程 */
    pFlash.ProcedureOnGoing = FLASH_PROC_MASSERASE;
        FLASH_MassErase(pEraseInit->Banks);
  }
  else
  {
    /* 按页擦除流程 */

    /* 参数合法性检查 */
    assert_param(IS_FLASH_PROGRAM_ADDRESS(pEraseInit->PageAddress));
    assert_param(IS_FLASH_NB_PAGES(pEraseInit->PageAddress, pEraseInit->NbPages));

    pFlash.ProcedureOnGoing = FLASH_PROC_PAGEERASE;
    pFlash.DataRemaining = pEraseInit->NbPages;
    pFlash.Address = pEraseInit->PageAddress;

    /* 启动第 1 页擦除，后续页在中断服务程序中依次推进 */
    FLASH_PageErase(pEraseInit->PageAddress);
  }

  return status;
}

/**
  * @}
  */

/** @defgroup FLASHEx_Exported_Functions_Group2 选项字节编程函数
 *  @brief   选项字节编程函数
  *
@verbatim
  ==============================================================================
                ##### 选项字节编程函数 #####
  ==============================================================================
    [..]
    本子组函数用于擦除、编程与读取 FLASH 选项字节（Option Bytes）。

@endverbatim
  * @{
  */

/**
  * @brief  擦除 FLASH 选项字节。
  * @note   本函数会擦除除读保护（RDP）以外的所有选项字节（执行后自动恢复原 RDP 值）。
  *         调用前必须先调用 @ref HAL_FLASH_Unlock() 解锁主 Flash 接口，
  *         再调用 @ref HAL_FLASH_OB_Unlock() 解锁选项字节接口；
  *         操作结束后必须调用 @ref HAL_FLASH_OB_Launch() 触发系统复位以重新加载选项字节。
  * @retval HAL 状态
  */

HAL_StatusTypeDef HAL_FLASHEx_OBErase(void)
{
  uint8_t rdptmp = OB_RDP_LEVEL_0;
  HAL_StatusTypeDef status = HAL_ERROR;

  /* 备份当前读保护选项字节值 */
  rdptmp = FLASH_OB_GetRDP();

  /* 等待上一次操作完成 */
  status = FLASH_WaitForLastOperation((uint32_t)FLASH_TIMEOUT_VALUE);

  if(status == HAL_OK)
  {
    /* 清除错误上下文 */
    pFlash.ErrorCode = HAL_FLASH_ERROR_NONE;

    /* 置位 OPTER 与 STRT，启动选项字节擦除 */
    SET_BIT(FLASH->CR, FLASH_CR_OPTER);
    SET_BIT(FLASH->CR, FLASH_CR_STRT);

    /* 等待选项字节擦除完成 */
    status = FLASH_WaitForLastOperation((uint32_t)FLASH_TIMEOUT_VALUE);

    /* 擦除完成后清除 OPTER 位 */
    CLEAR_BIT(FLASH->CR, FLASH_CR_OPTER);

    if(status == HAL_OK)
    {
      /* 恢复此前备份的读保护等级 */
      status = FLASH_OB_RDP_LevelConfig(rdptmp);
    }
  }

  /* 返回擦除结果状态 */
  return status;
}

/**
  * @brief  编程 FLASH 选项字节
  * @note   调用前必须先调用 @ref HAL_FLASH_Unlock() 解锁主 Flash 接口，
  *         再调用 @ref HAL_FLASH_OB_Unlock() 解锁选项字节接口；
  *         操作结束后必须调用 @ref HAL_FLASH_OB_Launch() 触发系统复位以使配置生效。
  *
  * @param  pOBInit 指向 FLASH_OBProgramInitTypeDef 配置结构体的指针。
  *
  * @retval HAL_StatusTypeDef HAL 状态
  */
HAL_StatusTypeDef HAL_FLASHEx_OBProgram(FLASH_OBProgramInitTypeDef *pOBInit)
{
  HAL_StatusTypeDef status = HAL_ERROR;

  /* 句柄加锁 */
  __HAL_LOCK(&pFlash);

  /* 参数合法性检查 */
  assert_param(IS_OPTIONBYTE(pOBInit->OptionType));

  /* 写保护（WRP）配置 */
  if((pOBInit->OptionType & OPTIONBYTE_WRP) == OPTIONBYTE_WRP)
  {
    assert_param(IS_WRPSTATE(pOBInit->WRPState));
    if (pOBInit->WRPState == OB_WRPSTATE_ENABLE)
    {
      /* 使能所选页的写保护 */
      status = FLASH_OB_EnableWRP(pOBInit->WRPPage);
    }
    else
    {
      /* 禁用所选页的写保护 */
      status = FLASH_OB_DisableWRP(pOBInit->WRPPage);
    }
    if (status != HAL_OK)
    {
      /* 句柄解锁 */
      __HAL_UNLOCK(&pFlash);
      return status;
    }
  }

  /* 读保护（RDP）配置 */
  if((pOBInit->OptionType & OPTIONBYTE_RDP) == OPTIONBYTE_RDP)
  {
    status = FLASH_OB_RDP_LevelConfig(pOBInit->RDPLevel);
    if (status != HAL_OK)
    {
      /* 句柄解锁 */
      __HAL_UNLOCK(&pFlash);
      return status;
    }
  }

  /* 用户选项字节（USER）配置 */
  if((pOBInit->OptionType & OPTIONBYTE_USER) == OPTIONBYTE_USER)
  {
    status = FLASH_OB_UserConfig(pOBInit->USERConfig);
    if (status != HAL_OK)
    {
      /* 句柄解锁 */
      __HAL_UNLOCK(&pFlash);
      return status;
    }
  }

  /* 用户数据选项字节（DATA0/DATA1）配置 */
  if((pOBInit->OptionType & OPTIONBYTE_DATA) == OPTIONBYTE_DATA)
  {
    status = FLASH_OB_ProgramData(pOBInit->DATAAddress, pOBInit->DATAData);
    if (status != HAL_OK)
    {
      /* 句柄解锁 */
      __HAL_UNLOCK(&pFlash);
      return status;
    }
  }

  /* 句柄解锁 */
  __HAL_UNLOCK(&pFlash);

  return status;
}

/**
  * @brief  读取当前选项字节配置（WRP、RDP 与 USER）
  * @param  pOBInit 指向用于接收当前选项字节配置的结构体指针。
  *
  * @retval 无
  */
void HAL_FLASHEx_OBGetConfig(FLASH_OBProgramInitTypeDef *pOBInit)
{
  pOBInit->OptionType = OPTIONBYTE_WRP | OPTIONBYTE_RDP | OPTIONBYTE_USER;

  /* 读取写保护寄存器 WRPR */
  pOBInit->WRPPage = FLASH_OB_GetWRP();

  /* 读取读保护等级 RDP */
  pOBInit->RDPLevel = FLASH_OB_GetRDP();

  /* 读取用户选项字节 USER */
  pOBInit->USERConfig = FLASH_OB_GetUser();
}

/**
  * @brief  读取选项字节中的用户自定义数据（DATA0 或 DATA1）
  * @param  DATAAdress 数据选项字节地址，可为以下值之一：
  *            @arg @ref OB_DATA_ADDRESS_DATA0
  *            @arg @ref OB_DATA_ADDRESS_DATA1
  * @retval 对应的 8 位用户数据值
  */
uint32_t HAL_FLASHEx_OBGetUserData(uint32_t DATAAdress)
{
  uint32_t value = 0;

  if (DATAAdress == OB_DATA_ADDRESS_DATA0)
  {
    /* 读取选项字节用户数据 DATA0 */
    value = READ_BIT(FLASH->OBR, FLASH_OBR_DATA0) >> FLASH_POSITION_OB_USERDATA0_BIT;
  }
  else
  {
    /* 读取选项字节用户数据 DATA1 */
    value = READ_BIT(FLASH->OBR, FLASH_OBR_DATA1) >> FLASH_POSITION_OB_USERDATA1_BIT;
  }

  return value;
}

/**
  * @}
  */

/**
  * @}
  */

/** @addtogroup FLASHEx_Private_Functions
 * @{
 */

/**
  * @brief  执行指定 FLASH Bank 的整片擦除
  * @param  Banks 指定待擦除的 Bank，取值可为以下之一：
  *            @arg @ref FLASH_BANK_1    擦除 Bank1
  @if STM32F101xG
  *            @arg @ref FLASH_BANK_2    擦除 Bank2
  *            @arg @ref FLASH_BANK_BOTH 同时擦除 Bank1 与 Bank2
  @endif
  @if STM32F103xG
  *            @arg @ref FLASH_BANK_2    擦除 Bank2
  *            @arg @ref FLASH_BANK_BOTH 同时擦除 Bank1 与 Bank2
  @endif
  *
  * @retval 无
  */
static void FLASH_MassErase(uint32_t Banks)
{
  /* 参数合法性检查 */
  assert_param(IS_FLASH_BANK(Banks));

  /* 清除错误上下文 */
  pFlash.ErrorCode = HAL_FLASH_ERROR_NONE;

#if defined(FLASH_BANK2_END)
  if(Banks == FLASH_BANK_BOTH)
  {
    /* 同时擦除 Bank1 与 Bank2 */
    SET_BIT(FLASH->CR, FLASH_CR_MER);
    SET_BIT(FLASH->CR2, FLASH_CR2_MER);
    SET_BIT(FLASH->CR, FLASH_CR_STRT);
    SET_BIT(FLASH->CR2, FLASH_CR2_STRT);
  }
  else if(Banks == FLASH_BANK_2)
  {
    /* 仅擦除 Bank2 */
    SET_BIT(FLASH->CR2, FLASH_CR2_MER);
    SET_BIT(FLASH->CR2, FLASH_CR2_STRT);
  }
  else
  {
#endif /* FLASH_BANK2_END */
#if !defined(FLASH_BANK2_END)
  /* 防止未使用参数触发编译警告 */
  UNUSED(Banks);
#endif /* FLASH_BANK2_END */
    /* 仅擦除 Bank1 */
    SET_BIT(FLASH->CR, FLASH_CR_MER);
    SET_BIT(FLASH->CR, FLASH_CR_STRT);
#if defined(FLASH_BANK2_END)
  }
#endif /* FLASH_BANK2_END */
}

/**
  * @brief  使能指定 Flash 页的写保护
  * @note   本函数内部会自动先执行一次选项字节擦除。
  * @note   当开启读保护（RDP level = 1）时，若调试器处于连接状态或代码从 RAM 启动运行，
  *         即使对应页的 nWRPi = 1，也无法对 Flash 页执行编程或擦除。
  *
  * @param  WriteProtectPage 指定要开启写保护的页位掩码（具体宏取决于芯片容量型号）
  * @retval HAL 状态
  */
static HAL_StatusTypeDef FLASH_OB_EnableWRP(uint32_t WriteProtectPage)
{
  HAL_StatusTypeDef status = HAL_OK;
  uint16_t WRP0_Data = 0xFFFF;
#if defined(FLASH_WRP1_WRP1)
  uint16_t WRP1_Data = 0xFFFF;
#endif /* FLASH_WRP1_WRP1 */
#if defined(FLASH_WRP2_WRP2)
  uint16_t WRP2_Data = 0xFFFF;
#endif /* FLASH_WRP2_WRP2 */
#if defined(FLASH_WRP3_WRP3)
  uint16_t WRP3_Data = 0xFFFF;
#endif /* FLASH_WRP3_WRP3 */

  /* 参数合法性检查 */
  assert_param(IS_OB_WRP(WriteProtectPage));

  /* 合并当前已写保护页与新增待保护页（WRPR 寄存器低电平 0 表示开启写保护） */
  WriteProtectPage = (uint32_t)(~((~FLASH_OB_GetWRP()) | WriteProtectPage));

#if defined(OB_WRP_PAGES0TO15MASK)
  WRP0_Data = (uint16_t)(WriteProtectPage & OB_WRP_PAGES0TO15MASK);
#elif defined(OB_WRP_PAGES0TO31MASK)
  WRP0_Data = (uint16_t)(WriteProtectPage & OB_WRP_PAGES0TO31MASK);
#endif /* OB_WRP_PAGES0TO31MASK */

#if defined(OB_WRP_PAGES16TO31MASK)
  WRP1_Data = (uint16_t)((WriteProtectPage & OB_WRP_PAGES16TO31MASK) >> 8U);
#elif defined(OB_WRP_PAGES32TO63MASK)
  WRP1_Data = (uint16_t)((WriteProtectPage & OB_WRP_PAGES32TO63MASK) >> 8U);
#endif /* OB_WRP_PAGES32TO63MASK */

#if defined(OB_WRP_PAGES64TO95MASK)
  WRP2_Data = (uint16_t)((WriteProtectPage & OB_WRP_PAGES64TO95MASK) >> 16U);
#endif /* OB_WRP_PAGES64TO95MASK */
#if defined(OB_WRP_PAGES32TO47MASK)
  WRP2_Data = (uint16_t)((WriteProtectPage & OB_WRP_PAGES32TO47MASK) >> 16U);
#endif /* OB_WRP_PAGES32TO47MASK */

#if defined(OB_WRP_PAGES96TO127MASK)
  WRP3_Data = (uint16_t)((WriteProtectPage & OB_WRP_PAGES96TO127MASK) >> 24U);
#elif defined(OB_WRP_PAGES48TO255MASK)
  WRP3_Data = (uint16_t)((WriteProtectPage & OB_WRP_PAGES48TO255MASK) >> 24U);
#elif defined(OB_WRP_PAGES48TO511MASK)
  WRP3_Data = (uint16_t)((WriteProtectPage & OB_WRP_PAGES48TO511MASK) >> 24U);
#elif defined(OB_WRP_PAGES48TO127MASK)
  WRP3_Data = (uint16_t)((WriteProtectPage & OB_WRP_PAGES48TO127MASK) >> 24U);
#endif /* OB_WRP_PAGES96TO127MASK */

  /* 等待上一次操作完成 */
  status = FLASH_WaitForLastOperation((uint32_t)FLASH_TIMEOUT_VALUE);

  if(status == HAL_OK)
  {
    /* 清除错误上下文 */
    pFlash.ErrorCode = HAL_FLASH_ERROR_NONE;

    /* 重新写入选项字节前必须先擦除选项字节 */
    status = HAL_FLASHEx_OBErase();
    if (status == HAL_OK)
    {
      /* 使能选项字节编程位 OPTPG */
      SET_BIT(FLASH->CR, FLASH_CR_OPTPG);

#if defined(FLASH_WRP0_WRP0)
      if(WRP0_Data != 0xFFU)
      {
        OB->WRP0 &= WRP0_Data;

        /* 等待写入完成 */
        status = FLASH_WaitForLastOperation((uint32_t)FLASH_TIMEOUT_VALUE);
      }
#endif /* FLASH_WRP0_WRP0 */

#if defined(FLASH_WRP1_WRP1)
      if((status == HAL_OK) && (WRP1_Data != 0xFFU))
      {
        OB->WRP1 &= WRP1_Data;

        /* 等待写入完成 */
        status = FLASH_WaitForLastOperation((uint32_t)FLASH_TIMEOUT_VALUE);
      }
#endif /* FLASH_WRP1_WRP1 */

#if defined(FLASH_WRP2_WRP2)
      if((status == HAL_OK) && (WRP2_Data != 0xFFU))
      {
        OB->WRP2 &= WRP2_Data;

        /* 等待写入完成 */
        status = FLASH_WaitForLastOperation((uint32_t)FLASH_TIMEOUT_VALUE);
      }
#endif /* FLASH_WRP2_WRP2 */

#if defined(FLASH_WRP3_WRP3)
      if((status == HAL_OK) && (WRP3_Data != 0xFFU))
      {
        OB->WRP3 &= WRP3_Data;

        /* 等待写入完成 */
        status = FLASH_WaitForLastOperation((uint32_t)FLASH_TIMEOUT_VALUE);
      }
#endif /* FLASH_WRP3_WRP3 */

      /* 编程完成后清除 OPTPG 位 */
      CLEAR_BIT(FLASH->CR, FLASH_CR_OPTPG);
    }
  }

  return status;
}

/**
  * @brief  禁用指定 Flash 页的写保护
  * @note   本函数内部会自动先执行一次选项字节擦除。
  * @note   当开启读保护（RDP level = 1）时，若调试器处于连接状态或代码从 RAM 启动运行，
  *         即使对应页的 nWRPi = 1，也无法对 Flash 页执行编程或擦除。
  *
  * @param  WriteProtectPage 指定要解除写保护的页位掩码（具体宏取决于芯片容量型号）
  * @retval HAL 状态
  */
static HAL_StatusTypeDef FLASH_OB_DisableWRP(uint32_t WriteProtectPage)
{
  HAL_StatusTypeDef status = HAL_OK;
  uint16_t WRP0_Data = 0xFFFF;
#if defined(FLASH_WRP1_WRP1)
  uint16_t WRP1_Data = 0xFFFF;
#endif /* FLASH_WRP1_WRP1 */
#if defined(FLASH_WRP2_WRP2)
  uint16_t WRP2_Data = 0xFFFF;
#endif /* FLASH_WRP2_WRP2 */
#if defined(FLASH_WRP3_WRP3)
  uint16_t WRP3_Data = 0xFFFF;
#endif /* FLASH_WRP3_WRP3 */

  /* 参数合法性检查 */
  assert_param(IS_OB_WRP(WriteProtectPage));

  /* 将目标页对应位置 1 以解除写保护，同时保留其余页原有保护状态 */
  WriteProtectPage = (FLASH_OB_GetWRP() | WriteProtectPage);

#if defined(OB_WRP_PAGES0TO15MASK)
  WRP0_Data = (uint16_t)(WriteProtectPage & OB_WRP_PAGES0TO15MASK);
#elif defined(OB_WRP_PAGES0TO31MASK)
  WRP0_Data = (uint16_t)(WriteProtectPage & OB_WRP_PAGES0TO31MASK);
#endif /* OB_WRP_PAGES0TO31MASK */

#if defined(OB_WRP_PAGES16TO31MASK)
  WRP1_Data = (uint16_t)((WriteProtectPage & OB_WRP_PAGES16TO31MASK) >> 8U);
#elif defined(OB_WRP_PAGES32TO63MASK)
  WRP1_Data = (uint16_t)((WriteProtectPage & OB_WRP_PAGES32TO63MASK) >> 8U);
#endif /* OB_WRP_PAGES32TO63MASK */

#if defined(OB_WRP_PAGES64TO95MASK)
  WRP2_Data = (uint16_t)((WriteProtectPage & OB_WRP_PAGES64TO95MASK) >> 16U);
#endif /* OB_WRP_PAGES64TO95MASK */
#if defined(OB_WRP_PAGES32TO47MASK)
  WRP2_Data = (uint16_t)((WriteProtectPage & OB_WRP_PAGES32TO47MASK) >> 16U);
#endif /* OB_WRP_PAGES32TO47MASK */

#if defined(OB_WRP_PAGES96TO127MASK)
  WRP3_Data = (uint16_t)((WriteProtectPage & OB_WRP_PAGES96TO127MASK) >> 24U);
#elif defined(OB_WRP_PAGES48TO255MASK)
  WRP3_Data = (uint16_t)((WriteProtectPage & OB_WRP_PAGES48TO255MASK) >> 24U);
#elif defined(OB_WRP_PAGES48TO511MASK)
  WRP3_Data = (uint16_t)((WriteProtectPage & OB_WRP_PAGES48TO511MASK) >> 24U);
#elif defined(OB_WRP_PAGES48TO127MASK)
  WRP3_Data = (uint16_t)((WriteProtectPage & OB_WRP_PAGES48TO127MASK) >> 24U);
#endif /* OB_WRP_PAGES96TO127MASK */


  /* 等待上一次操作完成 */
  status = FLASH_WaitForLastOperation((uint32_t)FLASH_TIMEOUT_VALUE);

  if(status == HAL_OK)
  {
    /* 清除错误上下文 */
    pFlash.ErrorCode = HAL_FLASH_ERROR_NONE;

    /* 重新写入选项字节前必须先擦除选项字节 */
    status = HAL_FLASHEx_OBErase();
    if (status == HAL_OK)
    {
      SET_BIT(FLASH->CR, FLASH_CR_OPTPG);

#if defined(FLASH_WRP0_WRP0)
      if(WRP0_Data != 0xFFU)
      {
        OB->WRP0 = WRP0_Data;

        /* 等待写入完成 */
        status = FLASH_WaitForLastOperation((uint32_t)FLASH_TIMEOUT_VALUE);
      }
#endif /* FLASH_WRP0_WRP0 */

#if defined(FLASH_WRP1_WRP1)
      if((status == HAL_OK) && (WRP1_Data != 0xFFU))
      {
        OB->WRP1 = WRP1_Data;

        /* 等待写入完成 */
        status = FLASH_WaitForLastOperation((uint32_t)FLASH_TIMEOUT_VALUE);
      }
#endif /* FLASH_WRP1_WRP1 */

#if defined(FLASH_WRP2_WRP2)
      if((status == HAL_OK) && (WRP2_Data != 0xFFU))
      {
        OB->WRP2 = WRP2_Data;

        /* 等待写入完成 */
        status = FLASH_WaitForLastOperation((uint32_t)FLASH_TIMEOUT_VALUE);
      }
#endif /* FLASH_WRP2_WRP2 */

#if defined(FLASH_WRP3_WRP3)
      if((status == HAL_OK) && (WRP3_Data != 0xFFU))
      {
        OB->WRP3 = WRP3_Data;

        /* 等待写入完成 */
        status = FLASH_WaitForLastOperation((uint32_t)FLASH_TIMEOUT_VALUE);
      }
#endif /* FLASH_WRP3_WRP3 */

      /* 编程完成后清除 OPTPG 位 */
      CLEAR_BIT(FLASH->CR, FLASH_CR_OPTPG);
    }
  }
  return status;
}

/**
  * @brief  设置读保护等级（RDP）。
  * @param  ReadProtectLevel 指定读保护等级，可为以下值之一：
  *            @arg @ref OB_RDP_LEVEL_0 无保护
  *            @arg @ref OB_RDP_LEVEL_1 开启存储器读保护
  * @retval HAL 状态
  */
static HAL_StatusTypeDef FLASH_OB_RDP_LevelConfig(uint8_t ReadProtectLevel)
{
  HAL_StatusTypeDef status = HAL_OK;

  /* 参数合法性检查 */
  assert_param(IS_OB_RDP_LEVEL(ReadProtectLevel));

  /* 等待上一次操作完成 */
  status = FLASH_WaitForLastOperation((uint32_t)FLASH_TIMEOUT_VALUE);

  if(status == HAL_OK)
  {
    /* 清除错误上下文 */
    pFlash.ErrorCode = HAL_FLASH_ERROR_NONE;

    /* 置位 OPTER 与 STRT，启动选项字节擦除 */
    SET_BIT(FLASH->CR, FLASH_CR_OPTER);
    SET_BIT(FLASH->CR, FLASH_CR_STRT);

    /* 等待选项字节擦除完成 */
    status = FLASH_WaitForLastOperation((uint32_t)FLASH_TIMEOUT_VALUE);

    /* 擦除完成后清除 OPTER 位 */
    CLEAR_BIT(FLASH->CR, FLASH_CR_OPTER);

    if(status == HAL_OK)
    {
      /* 使能选项字节编程位 OPTPG */
      SET_BIT(FLASH->CR, FLASH_CR_OPTPG);

      WRITE_REG(OB->RDP, ReadProtectLevel);

      /* 等待写入完成 */
      status = FLASH_WaitForLastOperation((uint32_t)FLASH_TIMEOUT_VALUE);

      /* 编程完成后清除 OPTPG 位 */
      CLEAR_BIT(FLASH->CR, FLASH_CR_OPTPG);
    }
  }

  return status;
}

/**
  * @brief  编程 FLASH 用户选项字节（USER）。
  * @note   选项字节必须在擦除后才可编程，否则会触发 PGERR 错误。
  * @param  UserConfig 用户选项字节组合值：FLASH_OBR_IWDG_SW(Bit2)、
  *         FLASH_OBR_nRST_STOP(Bit3)、FLASH_OBR_nRST_STDBY(Bit4)；
  *         以及 STM32F101xG/STM32F103xG 上的 BFB2(Bit5)。
  * @retval HAL 状态
  */
static HAL_StatusTypeDef FLASH_OB_UserConfig(uint8_t UserConfig)
{
  HAL_StatusTypeDef status = HAL_OK;

  /* 参数合法性检查 */
  assert_param(IS_OB_IWDG_SOURCE((UserConfig&OB_IWDG_SW)));
  assert_param(IS_OB_STOP_SOURCE((UserConfig&OB_STOP_NO_RST)));
  assert_param(IS_OB_STDBY_SOURCE((UserConfig&OB_STDBY_NO_RST)));
#if defined(FLASH_BANK2_END)
  assert_param(IS_OB_BOOT1((UserConfig&OB_BOOT1_SET)));
#endif /* FLASH_BANK2_END */

  /* 等待上一次操作完成 */
  status = FLASH_WaitForLastOperation((uint32_t)FLASH_TIMEOUT_VALUE);

  if(status == HAL_OK)
  {
    /* 清除错误上下文 */
    pFlash.ErrorCode = HAL_FLASH_ERROR_NONE;

    /* 使能选项字节编程位 OPTPG */
    SET_BIT(FLASH->CR, FLASH_CR_OPTPG);

#if defined(FLASH_BANK2_END)
    OB->USER = (UserConfig | 0xF0U);
#else
    OB->USER = (UserConfig | 0x88U);
#endif /* FLASH_BANK2_END */

    /* 等待写入完成 */
    status = FLASH_WaitForLastOperation((uint32_t)FLASH_TIMEOUT_VALUE);

    /* 编程完成后清除 OPTPG 位 */
    CLEAR_BIT(FLASH->CR, FLASH_CR_OPTPG);
  }

  return status;
}

/**
  * @brief  在指定的选项字节用户数据地址编程一个半字（低 8 位为数据，硬件自动写入反码）。
  * @note   调用前必须先调用 @ref HAL_FLASH_Unlock() 解锁主 Flash 接口，
  *         再调用 @ref HAL_FLASH_OB_Unlock() 解锁选项字节接口；
  *         操作结束后必须调用 @ref HAL_FLASH_OB_Launch() 复位以重新加载选项字节。
  *         选项字节必须在擦除后才可编程，否则会触发 PGERR 错误。
  * @param  Address 指定目标数据选项字节地址，取值为 0x1FFFF804 或 0x1FFFF806。
  * @param  Data    指定待写入的 8 位用户数据。
  * @retval HAL 状态
  */
static HAL_StatusTypeDef FLASH_OB_ProgramData(uint32_t Address, uint8_t Data)
{
  HAL_StatusTypeDef status = HAL_ERROR;

  /* 参数合法性检查 */
  assert_param(IS_OB_DATA_ADDRESS(Address));

  /* 等待上一次操作完成 */
  status = FLASH_WaitForLastOperation((uint32_t)FLASH_TIMEOUT_VALUE);

  if(status == HAL_OK)
  {
    /* 清除错误上下文 */
    pFlash.ErrorCode = HAL_FLASH_ERROR_NONE;

    /* 使能选项字节编程位 OPTPG 并写入目标地址 */
    SET_BIT(FLASH->CR, FLASH_CR_OPTPG);
    *(__IO uint16_t*)Address = Data;

    /* 等待写入完成 */
    status = FLASH_WaitForLastOperation((uint32_t)FLASH_TIMEOUT_VALUE);

    /* 编程完成后清除 OPTPG 位 */
    CLEAR_BIT(FLASH->CR, FLASH_CR_OPTPG);
  }
  /* 返回数据选项字节编程状态 */
  return status;
}

/**
  * @brief  读取 FLASH 写保护选项字节寄存器值。
  * @retval FLASH 写保护寄存器 WRPR 当前值（低电平位表示对应页组已开启写保护）
  */
static uint32_t FLASH_OB_GetWRP(void)
{
  /* 返回 FLASH 写保护寄存器 WRPR 的值 */
  return (uint32_t)(READ_REG(FLASH->WRPR));
}

/**
  * @brief  读取 FLASH 读保护（RDP）等级。
  * @retval FLASH RDP 等级，可为以下值之一：
  *            @arg @ref OB_RDP_LEVEL_0 无保护
  *            @arg @ref OB_RDP_LEVEL_1 开启存储器读保护
  */
static uint32_t FLASH_OB_GetRDP(void)
{
  uint32_t readstatus = OB_RDP_LEVEL_0;
  uint32_t tmp_reg = 0U;

  /* 读取 OBR 寄存器中的读保护标志位 RDPRT */
  tmp_reg = READ_BIT(FLASH->OBR, FLASH_OBR_RDPRT);

  if (tmp_reg == FLASH_OBR_RDPRT)
  {
    readstatus = OB_RDP_LEVEL_1;
  }
  else
  {
    readstatus = OB_RDP_LEVEL_0;
  }

  return readstatus;
}

/**
  * @brief  读取 FLASH 用户选项字节（USER）值。
  * @retval 用户选项字节位：FLASH_OBR_IWDG_SW(Bit2)、
  *         FLASH_OBR_nRST_STOP(Bit3)、FLASH_OBR_nRST_STDBY(Bit4)；
  *         以及 STM32F101xG/STM32F103xG 上的 FLASH_OBR_BFB2(Bit5)。
  */
static uint8_t FLASH_OB_GetUser(void)
{
  /* 返回右移对齐后的用户选项字节 */
  return (uint8_t)((READ_REG(FLASH->OBR) & FLASH_OBR_USER) >> FLASH_POSITION_IWDGSW_BIT);
}

/**
  * @}
  */

/**
  * @}
  */

/** @addtogroup FLASH
  * @{
  */

/** @addtogroup FLASH_Private_Functions
 * @{
 */

/**
  * @brief  擦除指定的单个 FLASH 存储器页
  * @param  PageAddress 待擦除的 Flash 页起始地址（必须按 FLASH_PAGE_SIZE 对齐）
  *
  * @retval 无
  */
void FLASH_PageErase(uint32_t PageAddress)
{
  /* 清除错误上下文 */
  pFlash.ErrorCode = HAL_FLASH_ERROR_NONE;

#if defined(FLASH_BANK2_END)
  if(PageAddress > FLASH_BANK1_END)
  {
    /* 在 Bank2 上置位 PER、写入页地址并置位 STRT 启动擦除 */
    SET_BIT(FLASH->CR2, FLASH_CR2_PER);
    WRITE_REG(FLASH->AR2, PageAddress);
    SET_BIT(FLASH->CR2, FLASH_CR2_STRT);
  }
  else
  {
#endif /* FLASH_BANK2_END */
    /* 在 Bank1 上置位 PER、写入页地址并置位 STRT 启动擦除 */
    SET_BIT(FLASH->CR, FLASH_CR_PER);
    WRITE_REG(FLASH->AR, PageAddress);
    SET_BIT(FLASH->CR, FLASH_CR_STRT);
#if defined(FLASH_BANK2_END)
  }
#endif /* FLASH_BANK2_END */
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
