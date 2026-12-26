/**
  ******************************************************************************
  * @file    stm32f1xx_hal_rtc_ex.c
  * @author  MCD Application Team
  * @brief   RTC 扩展 HAL 模块驱动。
  *          本文件提供用于管理实时时钟（RTC）扩展外设以下功能的固件函数：
  *           + RTC 侵入检测（Tamper）功能函数
  *           + RTC 秒中断功能函数
  *           + 扩展控制功能函数（备份寄存器 BKP 读写与平滑校准）
  *
  * @note    【F103 RTC 与 BKP 避坑提示】
  *          1. 访问任何 RTC 或 BKP 寄存器前，必须先开启 PWR 与 BKP 时钟
  *             （__HAL_RCC_PWR_CLK_ENABLE()、__HAL_RCC_BKP_CLK_ENABLE()），
  *             并调用 HAL_PWR_EnableBkUpAccess() 解锁备份域写保护。
  *          2. F103 RTC 硬件本质为 32 位秒计数器，日期由 HAL 库在 SRAM 的 DateToUpdate 中软件维护；
  *             主电源断电（仅靠 VBAT 维持）后若未将日期存入 BKP 备份寄存器，重启会丢失日期。
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2016 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

/* 包含头文件 ----------------------------------------------------------------*/
#include "stm32f1xx_hal.h"

/** @addtogroup STM32F1xx_HAL_Driver
  * @{
  */

#ifdef HAL_RTC_MODULE_ENABLED

/** @defgroup RTCEx RTCEx
  * @brief RTC 扩展 HAL 模块驱动
  * @{
  */

/* 私有类型定义 --------------------------------------------------------------*/
/* 私有常量定义 --------------------------------------------------------------*/
/* 私有宏 --------------------------------------------------------------------*/
/** @defgroup RTCEx_Private_Macros RTCEx 私有宏
  * @{
  */
/**
  * @}
  */

/* 私有变量 ------------------------------------------------------------------*/
/* 私有函数原型 --------------------------------------------------------------*/
/* 私有函数 ------------------------------------------------------------------*/

/** @defgroup RTCEx_Exported_Functions RTCEx 导出函数
  * @{
  */

/** @defgroup RTCEx_Exported_Functions_Group1 RTC 侵入检测函数
  * @brief    RTC 侵入检测功能函数
  *
@verbatim
 ===============================================================================
                 ##### RTC 侵入检测功能函数 #####
 ===============================================================================

 [..] 本节提供用于配置侵入检测（Tamper）功能的函数。

@endverbatim
  * @{
  */

/**
  * @brief  配置侵入检测功能（轮询模式）。
  * @note   调用本接口前需确保已开启 PWR/BKP 时钟并解锁备份域。
  *         注意：ST 原注释提示本 API 会禁用全部侵入检测中断，但下方代码并未清除 BKP_CSR_TPIE，
  *         如先前已开启中断请先显式调用 __HAL_RTC_TAMPER_DISABLE_IT() 或 DeactivateTamper()。
  * @param  hrtc: 指向包含 RTC 配置信息的 RTC_HandleTypeDef 结构体指针。
  * @param  sTamper: 指向侵入检测配置结构体的指针。
  * @note   仅当 BKP_RTCCR 中的 ASOE 和 CCO 位均为 0 时才能使能侵入检测。
  * @retval HAL 状态值
  */
HAL_StatusTypeDef HAL_RTCEx_SetTamper(RTC_HandleTypeDef *hrtc, RTC_TamperTypeDef *sTamper)
{
  /* 检查输入参数 */
  if ((hrtc == NULL) || (sTamper == NULL))
  {
    return HAL_ERROR;
  }

  /* 断言检查参数合法性 */
  assert_param(IS_RTC_TAMPER(sTamper->Tamper));
  assert_param(IS_RTC_TAMPER_TRIGGER(sTamper->Trigger));

  /* 流程加锁 */
  __HAL_LOCK(hrtc);

  hrtc->State = HAL_RTC_STATE_BUSY;

  if (HAL_IS_BIT_SET(BKP->RTCCR, (BKP_RTCCR_CCO | BKP_RTCCR_ASOE)))
  {
    hrtc->State = HAL_RTC_STATE_ERROR;

    /* 流程解锁 */
    __HAL_UNLOCK(hrtc);

    return HAL_ERROR;
  }

  MODIFY_REG(BKP->CR, (BKP_CR_TPE | BKP_CR_TPAL), (sTamper->Tamper | (sTamper->Trigger)));

  hrtc->State = HAL_RTC_STATE_READY;

  /* 流程解锁 */
  __HAL_UNLOCK(hrtc);

  return HAL_OK;
}

/**
  * @brief  配置侵入检测功能并使能中断。
  * @note   调用本接口会强制使能侵入检测 1 中断（BKP_CSR_TPIE）。
  * @param  hrtc: 指向包含 RTC 配置信息的 RTC_HandleTypeDef 结构体指针。
  * @param  sTamper: 指向侵入检测配置结构体的指针。
  * @note   仅当 BKP_RTCCR 中的 ASOE 和 CCO 位均为 0 时才能使能侵入检测。
  * @retval HAL 状态值
  */
HAL_StatusTypeDef HAL_RTCEx_SetTamper_IT(RTC_HandleTypeDef *hrtc, RTC_TamperTypeDef *sTamper)
{
  /* 检查输入参数 */
  if ((hrtc == NULL) || (sTamper == NULL))
  {
    return HAL_ERROR;
  }

  /* 断言检查参数合法性 */
  assert_param(IS_RTC_TAMPER(sTamper->Tamper));
  assert_param(IS_RTC_TAMPER_TRIGGER(sTamper->Trigger));

  /* 流程加锁 */
  __HAL_LOCK(hrtc);

  hrtc->State = HAL_RTC_STATE_BUSY;

  if (HAL_IS_BIT_SET(BKP->RTCCR, (BKP_RTCCR_CCO | BKP_RTCCR_ASOE)))
  {
    hrtc->State = HAL_RTC_STATE_ERROR;

    /* 流程解锁 */
    __HAL_UNLOCK(hrtc);

    return HAL_ERROR;
  }

  MODIFY_REG(BKP->CR, (BKP_CR_TPE | BKP_CR_TPAL), (sTamper->Tamper | (sTamper->Trigger)));

  /* 在 BKP->CSR 中使能侵入检测中断 */
  __HAL_RTC_TAMPER_ENABLE_IT(hrtc, RTC_IT_TAMP1);

  hrtc->State = HAL_RTC_STATE_READY;

  /* 流程解锁 */
  __HAL_UNLOCK(hrtc);

  return HAL_OK;
}

/**
  * @brief  禁用指定的侵入检测功能。
  * @param  hrtc: 指向包含 RTC 配置信息的 RTC_HandleTypeDef 结构体指针。
  * @param  Tamper: 待禁用的侵入检测引脚。
  *          取值范围：@ref RTCEx_Tamper_Pins_Definitions
  * @retval HAL 状态值
  */
HAL_StatusTypeDef HAL_RTCEx_DeactivateTamper(RTC_HandleTypeDef *hrtc, uint32_t Tamper)
{
  /* 检查输入参数 */
  if (hrtc == NULL)
  {
    return HAL_ERROR;
  }
  /* 防止未使用参数触发编译告警 */
  UNUSED(Tamper);

  assert_param(IS_RTC_TAMPER(Tamper));

  /* 流程加锁 */
  __HAL_LOCK(hrtc);

  hrtc->State = HAL_RTC_STATE_BUSY;

  /* 关闭选中的侵入检测引脚 */
  CLEAR_BIT(BKP->CR, BKP_CR_TPE);

  /* 在 BKP->CSR 中禁用侵入检测中断 */
  __HAL_RTC_TAMPER_DISABLE_IT(hrtc, RTC_IT_TAMP1);

  /* 清除侵入检测中断挂起位与事件标志 */
  __HAL_RTC_TAMPER_CLEAR_FLAG(hrtc, RTC_FLAG_TAMP1F);
  SET_BIT(BKP->CSR, BKP_CSR_CTE);

  hrtc->State = HAL_RTC_STATE_READY;

  /* 流程解锁 */
  __HAL_UNLOCK(hrtc);

  return HAL_OK;
}

/**
  * @brief  处理侵入检测中断请求。
  * @param  hrtc: 指向包含 RTC 配置信息的 RTC_HandleTypeDef 结构体指针。
  * @retval 无
  */
void HAL_RTCEx_TamperIRQHandler(RTC_HandleTypeDef *hrtc)
{
  /* 检查侵入检测中断源是否已使能 */
  if (__HAL_RTC_TAMPER_GET_IT_SOURCE(hrtc, RTC_IT_TAMP1))
  {
    /* 检查侵入检测事件标志是否已置位 */
    if (__HAL_RTC_TAMPER_GET_FLAG(hrtc, RTC_FLAG_TAMP1F) != (uint32_t)RESET)
    {
      /* 调用侵入检测回调 */
#if (USE_HAL_RTC_REGISTER_CALLBACKS == 1)
      hrtc->Tamper1EventCallback(hrtc);
#else
      HAL_RTCEx_Tamper1EventCallback(hrtc);
#endif /* USE_HAL_RTC_REGISTER_CALLBACKS */

      /* 清除侵入检测中断挂起位 */
      __HAL_RTC_TAMPER_CLEAR_FLAG(hrtc, RTC_FLAG_TAMP1F);
    }
  }

  /* 恢复 RTC 状态为就绪 */
  hrtc->State = HAL_RTC_STATE_READY;
}

/**
  * @brief  侵入检测 1 事件回调函数。
  * @param  hrtc: 指向包含 RTC 配置信息的 RTC_HandleTypeDef 结构体指针。
  * @retval 无
  */
__weak void HAL_RTCEx_Tamper1EventCallback(RTC_HandleTypeDef *hrtc)
{
  /* 防止未使用参数触发编译告警 */
  UNUSED(hrtc);
  /* 注意：请勿直接修改本弱函数；如需使用回调，
           请在用户代码中重新实现 HAL_RTCEx_Tamper1EventCallback。
   */
}

/**
  * @brief  轮询等待侵入检测 1 事件发生。
  * @param  hrtc: 指向包含 RTC 配置信息的 RTC_HandleTypeDef 结构体指针。
  * @param  Timeout: 超时时长（单位：ms；传 HAL_MAX_DELAY 表示永久等待）。
  * @retval HAL 状态值
  */
HAL_StatusTypeDef HAL_RTCEx_PollForTamper1Event(RTC_HandleTypeDef *hrtc, uint32_t Timeout)
{
  uint32_t tickstart = HAL_GetTick();

  /* 检查输入参数 */
  if (hrtc == NULL)
  {
    return HAL_ERROR;
  }

  /* 轮询侵入检测事件标志位 */
  while (__HAL_RTC_TAMPER_GET_FLAG(hrtc, RTC_FLAG_TAMP1F) == RESET)
  {
    if (Timeout != HAL_MAX_DELAY)
    {
      if ((Timeout == 0U) || ((HAL_GetTick() - tickstart) > Timeout))
      {
        hrtc->State = HAL_RTC_STATE_TIMEOUT;
        return HAL_TIMEOUT;
      }
    }
  }

  /* 清除侵入检测标志位 */
  __HAL_RTC_TAMPER_CLEAR_FLAG(hrtc, RTC_FLAG_TAMP1F);

  /* 恢复 RTC 状态为就绪 */
  hrtc->State = HAL_RTC_STATE_READY;

  return HAL_OK;
}

/**
  * @}
  */

/** @defgroup RTCEx_Exported_Functions_Group2 RTC 秒中断函数
  * @brief    RTC 秒中断功能函数
  *
@verbatim
 ===============================================================================
                 ##### RTC 秒中断功能函数 #####
 ===============================================================================

 [..] 本节提供用于使能、关闭与处理 RTC 秒中断的函数。

@endverbatim
  * @{
  */

/**
  * @brief  使能 RTC 秒中断。
  * @param  hrtc: 指向包含 RTC 配置信息的 RTC_HandleTypeDef 结构体指针。
  * @retval HAL 状态值
  */
HAL_StatusTypeDef HAL_RTCEx_SetSecond_IT(RTC_HandleTypeDef *hrtc)
{
  /* 检查输入参数 */
  if (hrtc == NULL)
  {
    return HAL_ERROR;
  }

  /* 流程加锁 */
  __HAL_LOCK(hrtc);

  hrtc->State = HAL_RTC_STATE_BUSY;

  /* 使能秒中断 */
  __HAL_RTC_SECOND_ENABLE_IT(hrtc, RTC_IT_SEC);

  hrtc->State = HAL_RTC_STATE_READY;

  /* 流程解锁 */
  __HAL_UNLOCK(hrtc);

  return HAL_OK;
}

/**
  * @brief  禁用 RTC 秒中断。
  * @param  hrtc: 指向包含 RTC 配置信息的 RTC_HandleTypeDef 结构体指针。
  * @retval HAL 状态值
  */
HAL_StatusTypeDef HAL_RTCEx_DeactivateSecond(RTC_HandleTypeDef *hrtc)
{
  /* 检查输入参数 */
  if (hrtc == NULL)
  {
    return HAL_ERROR;
  }

  /* 流程加锁 */
  __HAL_LOCK(hrtc);

  hrtc->State = HAL_RTC_STATE_BUSY;

  /* 关闭秒中断 */
  __HAL_RTC_SECOND_DISABLE_IT(hrtc, RTC_IT_SEC);

  hrtc->State = HAL_RTC_STATE_READY;

  /* 流程解锁 */
  __HAL_UNLOCK(hrtc);

  return HAL_OK;
}

/**
  * @brief  处理 RTC 秒中断请求。
  * @param  hrtc: 指向包含 RTC 配置信息的 RTC_HandleTypeDef 结构体指针。
  * @retval 无
  */
void HAL_RTCEx_RTCIRQHandler(RTC_HandleTypeDef *hrtc)
{
  if (__HAL_RTC_SECOND_GET_IT_SOURCE(hrtc, RTC_IT_SEC))
  {
    /* 检查秒中断标志位状态 */
    if (__HAL_RTC_SECOND_GET_FLAG(hrtc, RTC_FLAG_SEC))
    {
      /* 检查 32 位秒计数器是否发生溢出 */
      if (__HAL_RTC_SECOND_GET_FLAG(hrtc, RTC_FLAG_OW))
      {
        /* 调用秒事件错误回调 */
        HAL_RTCEx_RTCEventErrorCallback(hrtc);

        /* 清除溢出标志位 */
        __HAL_RTC_OVERFLOW_CLEAR_FLAG(hrtc, RTC_FLAG_OW);

        /* 将 RTC 状态设为错误 */
        hrtc->State = HAL_RTC_STATE_ERROR;
      }
      else
      {
        /* 调用秒事件回调 */
        HAL_RTCEx_RTCEventCallback(hrtc);

        /* 将 RTC 状态设为就绪 */
        hrtc->State = HAL_RTC_STATE_READY;
      }

      /* 清除秒中断标志位 */
      __HAL_RTC_SECOND_CLEAR_FLAG(hrtc, RTC_FLAG_SEC);
    }
  }
}

/**
  * @brief  秒事件回调函数。
  * @param  hrtc: 指向包含 RTC 配置信息的 RTC_HandleTypeDef 结构体指针。
  * @retval 无
  */
__weak void HAL_RTCEx_RTCEventCallback(RTC_HandleTypeDef *hrtc)
{
  /* 防止未使用参数触发编译告警 */
  UNUSED(hrtc);
  /* 注意：请勿直接修改本弱函数；如需使用回调，
           请在用户代码中重新实现 HAL_RTCEx_RTCEventCallback。
   */
}

/**
  * @brief  秒事件错误（计数器溢出）回调函数。
  * @param  hrtc: 指向包含 RTC 配置信息的 RTC_HandleTypeDef 结构体指针。
  * @retval 无
  */
__weak void HAL_RTCEx_RTCEventErrorCallback(RTC_HandleTypeDef *hrtc)
{
  /* 防止未使用参数触发编译告警 */
  UNUSED(hrtc);
  /* 注意：请勿直接修改本弱函数；如需使用回调，
           请在用户代码中重新实现 HAL_RTCEx_RTCEventErrorCallback。
   */
}

/**
  * @}
  */

/** @defgroup RTCEx_Exported_Functions_Group3 扩展外设控制函数
  * @brief    扩展外设控制函数
  *
@verbatim
 ===============================================================================
              ##### 扩展外设控制函数 #####
 ===============================================================================
    [..]
    本小节提供以下功能函数：
      (+) 向指定的 RTC 备份数据寄存器写入数据（需先开启 PWR/BKP 时钟并解锁备份域）
      (+) 从指定的 RTC 备份数据寄存器读取数据
      (+) 设置 RTC 平滑校准参数

@endverbatim
  * @{
  */

/**
  * @brief  向指定的 RTC 备份数据寄存器写入数据。
  * @note   写入前必须已开启 PWR/BKP 时钟并调用 HAL_PWR_EnableBkUpAccess() 解锁备份域；
  *         此外 F103 每个备份寄存器仅低 16 位有效（写入值会被 BKP_DR1_D 掩码截断）。
  *         建议用 BKP 寄存器保存校验魔数与软件日期（DateToUpdate），以便主电源断电重启后恢复。
  * @param  hrtc: 指向包含 RTC 配置信息的 RTC_HandleTypeDef 结构体指针。
  * @param  BackupRegister: RTC 备份数据寄存器编号。
  *          取值范围：RTC_BKP_DRx（x 为 1~10，大容量型号可扩展至 42，取决于具体芯片型号）。
  * @param  Data: 待写入备份数据寄存器的数据（仅低 16 位有效）。
  * @retval 无
  */
void HAL_RTCEx_BKUPWrite(RTC_HandleTypeDef *hrtc, uint32_t BackupRegister, uint32_t Data)
{
  uint32_t tmp = 0U;

  /* 防止未使用参数触发编译告警 */
  UNUSED(hrtc);

  /* 断言检查参数合法性 */
  assert_param(IS_RTC_BKP(BackupRegister));

  tmp = (uint32_t)BKP_BASE;
  tmp += (BackupRegister * 4U);

  *(__IO uint32_t *) tmp = (Data & BKP_DR1_D);
}

/**
  * @brief  从指定的 RTC 备份数据寄存器读取数据。
  * @note   访问前必须先开启 PWR 与 BKP 时钟（__HAL_RCC_PWR_CLK_ENABLE()、__HAL_RCC_BKP_CLK_ENABLE()）。
  * @param  hrtc: 指向包含 RTC 配置信息的 RTC_HandleTypeDef 结构体指针。
  * @param  BackupRegister: RTC 备份数据寄存器编号。
  *          取值范围：RTC_BKP_DRx（x 为 1~10，大容量型号可扩展至 42，取决于具体芯片型号）。
  * @retval 读取到的 16 位备份寄存器值
  */
uint32_t HAL_RTCEx_BKUPRead(RTC_HandleTypeDef *hrtc, uint32_t BackupRegister)
{
  uint32_t backupregister = 0U;
  uint32_t pvalue = 0U;

  /* 防止未使用参数触发编译告警 */
  UNUSED(hrtc);

  /* 断言检查参数合法性 */
  assert_param(IS_RTC_BKP(BackupRegister));

  backupregister = (uint32_t)BKP_BASE;
  backupregister += (BackupRegister * 4U);

  pvalue = (*(__IO uint32_t *)(backupregister)) & BKP_DR1_D;

  /* 返回指定备份寄存器的值 */
  return pvalue;
}


/**
  * @brief  设置 RTC 时钟平滑校准参数。
  * @param  hrtc: RTC 句柄指针
  * @param  SmoothCalibPeriod: 未使用（仅为兼容其他 STM32 系列保留）
  * @param  SmoothCalibPlusPulses: 未使用（仅为兼容其他 STM32 系列保留）
  * @param  SmouthCalibMinusPulsesValue: 指定 RTC 时钟校准值（写入 BKP_RTCCR_CAL）。
  *          取值范围：0 ~ 0x7F。
  * @retval HAL 状态值
  */
HAL_StatusTypeDef HAL_RTCEx_SetSmoothCalib(RTC_HandleTypeDef *hrtc, uint32_t SmoothCalibPeriod, uint32_t SmoothCalibPlusPulses, uint32_t SmouthCalibMinusPulsesValue)
{
  /* 检查输入参数 */
  if (hrtc == NULL)
  {
    return HAL_ERROR;
  }
  /* 防止未使用参数触发编译告警 */
  UNUSED(SmoothCalibPeriod);
  UNUSED(SmoothCalibPlusPulses);

  /* 断言检查参数合法性 */
  assert_param(IS_RTC_SMOOTH_CALIB_MINUS(SmouthCalibMinusPulsesValue));

  /* 流程加锁 */
  __HAL_LOCK(hrtc);

  hrtc->State = HAL_RTC_STATE_BUSY;

  /* 写入 RTC 时钟校准值 */
  MODIFY_REG(BKP->RTCCR, BKP_RTCCR_CAL, SmouthCalibMinusPulsesValue);

  /* 恢复 RTC 状态为就绪 */
  hrtc->State = HAL_RTC_STATE_READY;

  /* 流程解锁 */
  __HAL_UNLOCK(hrtc);

  return HAL_OK;
}

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

#endif /* HAL_RTC_MODULE_ENABLED */

/**
  * @}
  */
