/**
  ******************************************************************************
  * @file    stm32f1xx_hal_rtc.c
  * @author  MCD Application Team
  * @brief   RTC HAL 模块驱动。
  *          本文件提供用于管理实时时钟（RTC）外设以下功能的固件函数：
  *           + 初始化与反初始化函数
  *           + RTC 时间与日期操作函数
  *           + RTC 闹钟功能函数
  *           + 外设控制函数
  *           + 外设状态查询函数
  *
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
  @verbatim
  ==============================================================================
                  ##### 如何使用本驱动 #####
  ==============================================================================
  [..]
    (+) 使能备份域/RTC 访问权限（详见下方“备份域访问”小节）。
    (+) 调用 HAL_RTC_Init() 配置 RTC 预分频器（异步预分频器，用于产生 1Hz 秒时基）。

  *** 时间与日期配置 ***
  ===================================
  [..]
    (+) 调用 HAL_RTC_SetTime() 与 HAL_RTC_SetDate() 配置 RTC 时间与日期。
    (+) 调用 HAL_RTC_GetTime() 与 HAL_RTC_GetDate() 读取 RTC 时间与日期。

  *** 闹钟配置 ***
  ===========================
  [..]
    (+) 调用 HAL_RTC_SetAlarm() 配置轮询模式 RTC 闹钟；
        也可调用 HAL_RTC_SetAlarm_IT() 配置中断模式 RTC 闹钟。
    (+) 调用 HAL_RTC_GetAlarm() 读取当前 RTC 闹钟值。

  *** 侵入检测配置 ***
  ============================
  [..]
    (+) 调用 HAL_RTCEx_SetTamper() 使能 RTC 侵入检测并配置触发电平；
        也可调用 HAL_RTCEx_SetTamper_IT() 开启侵入检测中断。
    (+) TAMPER1 复用功能映射在 PC13 引脚。

  *** 备份数据寄存器配置 ***
  ===========================================
  [..]
    (+) 调用 HAL_RTCEx_BKUPWrite() 向 RTC 备份数据寄存器写入数据。
    (+) 调用 HAL_RTCEx_BKUPRead() 从 RTC 备份数据寄存器读取数据。

                  ##### 警告：F103 RTC 驱动硬件限制与避坑 #####
  ==================================================================
  [..] STM32F1 系列内置的 RTC 为 V1 版本，其他系列（如 F4）的 V2 硬件特性在 F1 上不受支持。
  [..] 与 V2 版本不同，F103 的 RTC 硬件本质只是一个 32 位递增秒计数器（无硬件日历寄存器），
       年月日与星期完全由 HAL 库通过句柄成员 DateToUpdate 在 SRAM 中用软件维护。
  [..] 因此与其他系列相比存在以下重要限制：
    (+) HAL 库仅支持 24 小时制（不支持 12 小时制）。
    (+) 日期存放在 SRAM 中：主电源 VDD 断电（即使 VBAT 纽扣电池持续维持秒计数器走时）、
        系统复位或进入 STANDBY 待机模式后，日期都会丢失（ST 原注释提及 STOP/STANDBY）。
        用户必须在掉电或进入低功耗前自行将日期写入备份寄存器（BKP），重启后再读回恢复。
    (+) 每次调用 HAL_RTC_GetTime() 或 HAL_RTC_GetDate() 时，若计数器跨天，HAL 会自动累加更新日期。
    (+) 闹钟检测范围限定在 1 天内，且仅触发一次（无硬件周期重复，需重新编程新闹钟）。

              ##### 备份域供电条件 #####
  ==============================================================================
  [..] 主电源 VDD 断电时，实时时钟（RTC）与备份寄存器可由 VBAT 引脚供电维持。
       为在 VDD 断开期间保留备份寄存器内容并维持 RTC 走时，VBAT 引脚可连接纽扣电池
       或其他备用电源。

  [..] 主数字电源（VDD）关闭时，VBAT 引脚为以下模块供电：
    (#) RTC 计数器与控制逻辑
    (#) LSE 低速外部振荡器
    (#) 备份寄存器区域（注：ST 原注释沿用多系列模板提及“备份 SRAM”，F103 实际为 BKP 寄存器）
    (#) PC13 ~ PC15 引脚（以及带该引脚封装的 PI8）

  [..] 当备份域由 VDD 供电（模拟开关切换至 VDD）时：
    (+) PC13 可作为侵入检测（Tamper）引脚使用。

  [..] 当备份域由 VBAT 供电（VDD 掉电，模拟开关切换至 VBAT）时：
    (+) PC13 可作为侵入检测（Tamper）引脚使用。

                   ##### 备份域复位 #####
  ==================================================================
  [..] 备份域复位会将所有 RTC 寄存器以及 RCC_BDCR 寄存器恢复为复位值。
  [..] 以下任一事件会触发备份域复位：
    (#) 软件复位：置位 RCC 备份域控制寄存器（RCC_BDCR）中的 BDRST 位。
    (#) VDD 或 VBAT 上电（前提是此前两者均已完全掉电）。
    (#) 侵入检测事件（会清零所有数据备份寄存器，但不复位 RTC 计数器）。

                   ##### 备份域访问（必读！） #####
  ==================================================================
  [..] 复位后，备份域（RTC 寄存器与 BKP 备份数据寄存器）默认处于写保护状态，防止误写。
  [..] 在访问 RTC 寄存器、配置时钟源或读写 BKP 寄存器前，必须依次执行：
    (+) 开启 PWR 与 BKP 时钟：__HAL_RCC_PWR_CLK_ENABLE() 与 __HAL_RCC_BKP_CLK_ENABLE()
    (+) 解锁备份域写保护：HAL_PWR_EnableBkUpAccess()
    (+) 调用 HAL_RCCEx_PeriphCLKConfig()，选择 RCC_PERIPHCLK_RTC 并指定 RTC 时钟源（LSE、LSI 或 HSE 分频）

                  ##### RTC 与低功耗模式 #####
  ==================================================================
  [..] RTC 复用事件可将 MCU 从低功耗模式唤醒。
  [..] RTC 复用功能包括 RTC 闹钟（Alarm A）与侵入检测事件，
       可从停止（Stop）和待机（Standby）低功耗模式唤醒系统。
  [..] 也可通过 RTC 闹钟在不依赖外部中断引脚的情况下实现系统定时自动唤醒。

  *** 回调注册机制 ***
  =============================================
  [..]
  当编译宏 USE_HAL_RTC_REGISTER_CALLBACKS 设为 1 时，
  允许用户在运行期动态注册驱动回调函数，通过 HAL_RTC_RegisterCallback() 完成注册。

  [..]
  HAL_RTC_RegisterCallback() 支持注册以下回调：
    (+) AlarmAEventCallback          : RTC 闹钟 A 事件回调。
    (+) Tamper1EventCallback         : RTC 侵入检测 1 事件回调。
    (+) MspInitCallback              : RTC MspInit 回调。
    (+) MspDeInitCallback            : RTC MspDeInit 回调。
  [..]
  该函数接收 HAL 外设句柄、回调 ID 以及用户回调函数指针作为参数。

  [..]
  调用 HAL_RTC_UnRegisterCallback() 可将回调重置为默认的弱定义（weak）函数。
  HAL_RTC_UnRegisterCallback() 接收 HAL 外设句柄与回调 ID 作为参数。
  支持注销以下回调：
    (+) AlarmAEventCallback          : RTC 闹钟 A 事件回调。
    (+) Tamper1EventCallback         : RTC 侵入检测 1 事件回调。
    (+) MspInitCallback              : RTC MspInit 回调。
    (+) MspDeInitCallback            : RTC MspDeInit 回调。
  [..]
  默认情况下，在 HAL_RTC_Init() 且句柄状态为 HAL_RTC_STATE_RESET 时，
  所有回调均会被绑定为对应的弱函数（如 AlarmAEventCallback()）。
  例外是 MspInit 和 MspDeInit 回调：仅当它们为空（未提前注册）时，
  HAL_RTC_Init()/HAL_RTC_DeInit() 才会将其设置为默认弱函数；
  若已提前注册了用户 MspInit/MspDeInit 回调，则会保留并使用用户回调。
  [..]
  仅在 HAL_RTC_STATE_READY 状态下允许注册/注销回调；
  例外是 MspInit/MspDeInit 在 HAL_RTC_STATE_READY 或 HAL_RTC_STATE_RESET 状态下均可注册/注销，
  以便在调用 HAL_RTC_DeInit()/HAL_RTC_Init() 之前预先挂载自定义 MSP 回调。
  [..]
  当 USE_HAL_RTC_REGISTER_CALLBACKS 设为 0 或未定义时，
  回调注册功能不可用，所有回调固定使用默认弱函数。

  @endverbatim
  ******************************************************************************
  */

/* 包含头文件 ----------------------------------------------------------------*/
#include "stm32f1xx_hal.h"

/** @addtogroup STM32F1xx_HAL_Driver
  * @{
  */

/** @defgroup RTC RTC
  * @brief RTC HAL 模块驱动
  * @{
  */

#ifdef HAL_RTC_MODULE_ENABLED

/* 私有类型定义 --------------------------------------------------------------*/
/* 私有常量定义 --------------------------------------------------------------*/
/** @defgroup RTC_Private_Constants RTC 私有常量
  * @{
  */
#define RTC_ALARM_RESETVALUE_REGISTER    (uint16_t)0xFFFF
#define RTC_ALARM_RESETVALUE             0xFFFFFFFFU

/**
  * @}
  */

/* 私有宏 --------------------------------------------------------------------*/
/** @defgroup RTC_Private_Macros RTC 私有宏
  * @{
  */
/**
  * @}
  */

/* 私有变量 ------------------------------------------------------------------*/
/* 私有函数原型 --------------------------------------------------------------*/
/** @defgroup RTC_Private_Functions RTC 私有函数
  * @{
  */
static uint32_t           RTC_ReadTimeCounter(RTC_HandleTypeDef *hrtc);
static HAL_StatusTypeDef  RTC_WriteTimeCounter(RTC_HandleTypeDef *hrtc, uint32_t TimeCounter);
static uint32_t           RTC_ReadAlarmCounter(RTC_HandleTypeDef *hrtc);
static HAL_StatusTypeDef  RTC_WriteAlarmCounter(RTC_HandleTypeDef *hrtc, uint32_t AlarmCounter);
static HAL_StatusTypeDef  RTC_EnterInitMode(RTC_HandleTypeDef *hrtc);
static HAL_StatusTypeDef  RTC_ExitInitMode(RTC_HandleTypeDef *hrtc);
static uint8_t            RTC_ByteToBcd2(uint8_t Value);
static uint8_t            RTC_Bcd2ToByte(uint8_t Value);
static uint8_t            RTC_IsLeapYear(uint16_t nYear);
static void               RTC_DateUpdate(RTC_HandleTypeDef *hrtc, uint32_t DayElapsed);
static uint8_t            RTC_WeekDayNum(uint32_t nYear, uint8_t nMonth, uint8_t nDay);

/**
  * @}
  */

/* 导出函数实现 --------------------------------------------------------------*/
/** @defgroup RTC_Exported_Functions RTC 导出函数
  * @{
  */

/** @defgroup RTC_Exported_Functions_Group1 初始化与反初始化函数
 *  @brief    初始化与配置函数
 *
@verbatim
 ===============================================================================
              ##### 初始化与反初始化函数 #####
 ===============================================================================
   [..] 本节提供用于初始化并配置 RTC 异步预分频器、关闭 RTC 寄存器写保护、
        进入/退出 RTC 配置模式以及检测 RTC 寄存器同步状态的函数。
         (#) RTC 预分频器应配置为产生 1Hz 秒计数时基。
         (#) 所有 RTC 寄存器默认写保护；置位 RTC_CRL 的 CNF 位方可进入配置模式写入。
         (#) 从低功耗模式（待机或停止）唤醒后读取日历前，软件必须先等待 RTC_CRL 的
             RSF（寄存器同步标志）由硬件置位。HAL_RTC_WaitForSynchro() 已封装该流程。

@endverbatim
  * @{
  */

/**
  * @brief  初始化 RTC 外设。
  * @note   调用前请确保在 HAL_RTC_MspInit() 或初始化前已开启 PWR/BKP 时钟、
  *         调用 HAL_PWR_EnableBkUpAccess() 解锁备份域并选通 RTC 时钟源（LSE/LSI/HSE 分频）。
  *         本函数会将软件维护的 DateToUpdate 重置为 2000-01-01，
  *         若系统为掉电重启且 VBAT 维持了 RTC 走时，请结合 BKP 校验魔数跳过重复初始化并恢复日期。
  * @param  hrtc   指向包含 RTC 配置信息的 RTC_HandleTypeDef 结构体指针。
  * @retval HAL 状态值
  */
HAL_StatusTypeDef HAL_RTC_Init(RTC_HandleTypeDef *hrtc)
{
  uint32_t prescaler = 0U;
  /* 检查输入参数 */
  if (hrtc == NULL)
  {
    return HAL_ERROR;
  }

  /* 断言检查参数合法性 */
  assert_param(IS_RTC_ALL_INSTANCE(hrtc->Instance));
  assert_param(IS_RTC_CALIB_OUTPUT(hrtc->Init.OutPut));
  assert_param(IS_RTC_ASYNCH_PREDIV(hrtc->Init.AsynchPrediv));

#if (USE_HAL_RTC_REGISTER_CALLBACKS == 1)
  if (hrtc->State == HAL_RTC_STATE_RESET)
  {
    /* 分配锁资源并初始化 */
    hrtc->Lock = HAL_UNLOCKED;

    hrtc->AlarmAEventCallback          =  HAL_RTC_AlarmAEventCallback;        /* 默认弱定义 AlarmAEventCallback 回调 */
    hrtc->Tamper1EventCallback         =  HAL_RTCEx_Tamper1EventCallback;     /* 默认弱定义 Tamper1EventCallback 回调 */

    if (hrtc->MspInitCallback == NULL)
    {
      hrtc->MspInitCallback = HAL_RTC_MspInit;
    }
    /* 初始化底层硬件 */
    hrtc->MspInitCallback(hrtc);

    if (hrtc->MspDeInitCallback == NULL)
    {
      hrtc->MspDeInitCallback = HAL_RTC_MspDeInit;
    }
  }
#else
  if (hrtc->State == HAL_RTC_STATE_RESET)
  {
    /* 分配锁资源并初始化 */
    hrtc->Lock = HAL_UNLOCKED;

    /* 初始化 RTC MSP 底层硬件 */
    HAL_RTC_MspInit(hrtc);
  }
#endif /* (USE_HAL_RTC_REGISTER_CALLBACKS) */

  /* 更新 RTC 状态 */
  hrtc->State = HAL_RTC_STATE_BUSY;

  /* 等待寄存器同步 */
  if (HAL_RTC_WaitForSynchro(hrtc) != HAL_OK)
  {
    /* 更新 RTC 状态 */
    hrtc->State = HAL_RTC_STATE_ERROR;

    return HAL_ERROR;
  }

  /* 进入配置模式 */
  if (RTC_EnterInitMode(hrtc) != HAL_OK)
  {
    /* 更新 RTC 状态 */
    hrtc->State = HAL_RTC_STATE_ERROR;

    return HAL_ERROR;
  }
  else
  {
    /* 清除标志位 */
    CLEAR_BIT(hrtc->Instance->CRL, (RTC_FLAG_OW | RTC_FLAG_ALRAF | RTC_FLAG_SEC));

    if (hrtc->Init.OutPut != RTC_OUTPUTSOURCE_NONE)
    {
      /* 关闭所选的侵入检测引脚 */
      CLEAR_BIT(BKP->CR, BKP_CR_TPE);
    }

    /* 设置输出到 RTC TAMPER 引脚的信号源 */
    MODIFY_REG(BKP->RTCCR, (BKP_RTCCR_CCO | BKP_RTCCR_ASOE | BKP_RTCCR_ASOS), hrtc->Init.OutPut);

    if (hrtc->Init.AsynchPrediv != RTC_AUTO_1_SECOND)
    {
      /* 使用用户直接指定的预分频值 */
      prescaler = hrtc->Init.AsynchPrediv;
    }
    else
    {
      /* 自动计算预分频值以生成 1 秒时基 */
      /* 获取 RTCCLK 时钟频率 */
      prescaler = HAL_RCCEx_GetPeriphCLKFreq(RCC_PERIPHCLK_RTC);

      /* 检查 RTC 时钟是否已使能 */
      if (prescaler == 0U)
      {
        /* 异常：RTC 时钟频率不可用 */
        hrtc->State = HAL_RTC_STATE_ERROR;
        return HAL_ERROR;
      }
      else
      {
        /* RTC 计数周期 = RTCCLK / (RTC_PR + 1) */
        prescaler = prescaler - 1U;
      }
    }

    /* 配置预分频寄存器 RTC_PRLH / RTC_PRLL */
    WRITE_REG(hrtc->Instance->PRLH, ((prescaler >> 16U) & RTC_PRLH_PRL));
    WRITE_REG(hrtc->Instance->PRLL, (prescaler & RTC_PRLL_PRL));

    /* 等待退出配置模式并同步 */
    if (RTC_ExitInitMode(hrtc) != HAL_OK)
    {
      hrtc->State = HAL_RTC_STATE_ERROR;

      return HAL_ERROR;
    }

    /* 将软件维护的日期初始化为 2000 年 1 月 1 日 */
    hrtc->DateToUpdate.Year = 0x00U;
    hrtc->DateToUpdate.Month = RTC_MONTH_JANUARY;
    hrtc->DateToUpdate.Date = 0x01U;

    /* 更新 RTC 状态 */
    hrtc->State = HAL_RTC_STATE_READY;

    return HAL_OK;
  }
}

/**
  * @brief  反初始化 RTC 外设。
  * @param  hrtc   指向包含 RTC 配置信息的 RTC_HandleTypeDef 结构体指针。
  * @note   本函数不会复位 BKP 备份数据寄存器。
  * @retval HAL 状态值
  */
HAL_StatusTypeDef HAL_RTC_DeInit(RTC_HandleTypeDef *hrtc)
{
  /* 检查输入参数 */
  if (hrtc == NULL)
  {
    return HAL_ERROR;
  }

  /* 断言检查参数合法性 */
  assert_param(IS_RTC_ALL_INSTANCE(hrtc->Instance));

  /* 更新 RTC 状态 */
  hrtc->State = HAL_RTC_STATE_BUSY;

  /* 进入配置模式 */
  if (RTC_EnterInitMode(hrtc) != HAL_OK)
  {
    /* 更新 RTC 状态 */
    hrtc->State = HAL_RTC_STATE_ERROR;

    /* 释放锁 */
    __HAL_UNLOCK(hrtc);

    return HAL_ERROR;
  }
  else
  {
    CLEAR_REG(hrtc->Instance->CNTL);
    CLEAR_REG(hrtc->Instance->CNTH);
    WRITE_REG(hrtc->Instance->PRLL, 0x00008000U);
    CLEAR_REG(hrtc->Instance->PRLH);

    /* 复位所有 CRH/CRL 控制位 */
    CLEAR_REG(hrtc->Instance->CRH);
    CLEAR_REG(hrtc->Instance->CRL);

    if (RTC_ExitInitMode(hrtc) != HAL_OK)
    {
      hrtc->State = HAL_RTC_STATE_ERROR;

      /* 流程解锁 */
      __HAL_UNLOCK(hrtc);

      return HAL_ERROR;
    }
  }

  /* 等待寄存器同步 */
  HAL_RTC_WaitForSynchro(hrtc);

  /* 清除 RSF 同步标志 */
  CLEAR_BIT(hrtc->Instance->CRL, RTC_FLAG_RSF);

#if (USE_HAL_RTC_REGISTER_CALLBACKS == 1)
  if (hrtc->MspDeInitCallback == NULL)
  {
    hrtc->MspDeInitCallback = HAL_RTC_MspDeInit;
  }

  /* 反初始化底层硬件：时钟、NVIC */
  hrtc->MspDeInitCallback(hrtc);

#else
  /* 反初始化 RTC MSP */
  HAL_RTC_MspDeInit(hrtc);
#endif /* (USE_HAL_RTC_REGISTER_CALLBACKS) */

  hrtc->State = HAL_RTC_STATE_RESET;

  /* 释放锁 */
  __HAL_UNLOCK(hrtc);

  return HAL_OK;
}

#if (USE_HAL_RTC_REGISTER_CALLBACKS == 1)
/**
  * @brief  注册用户自定义 RTC 回调函数，替代默认弱定义回调。
  * @param  hrtc RTC 句柄指针
  * @param  CallbackID 待注册的回调 ID，可取以下值之一：
  *          @arg @ref HAL_RTC_ALARM_A_EVENT_CB_ID          闹钟 A 事件回调 ID
  *          @arg @ref HAL_RTC_TAMPER1_EVENT_CB_ID          侵入检测 1 事件回调 ID
  *          @arg @ref HAL_RTC_MSPINIT_CB_ID                MSP 初始化回调 ID
  *          @arg @ref HAL_RTC_MSPDEINIT_CB_ID              MSP 反初始化回调 ID
  * @param  pCallback 用户回调函数指针
  * @retval HAL 状态值
  */
HAL_StatusTypeDef HAL_RTC_RegisterCallback(RTC_HandleTypeDef *hrtc, HAL_RTC_CallbackIDTypeDef CallbackID, pRTC_CallbackTypeDef pCallback)
{
  HAL_StatusTypeDef status = HAL_OK;

  if (pCallback == NULL)
  {
    return HAL_ERROR;
  }

  /* 流程加锁 */
  __HAL_LOCK(hrtc);

  if (HAL_RTC_STATE_READY == hrtc->State)
  {
    switch (CallbackID)
    {
      case HAL_RTC_ALARM_A_EVENT_CB_ID :
        hrtc->AlarmAEventCallback = pCallback;
        break;

      case HAL_RTC_TAMPER1_EVENT_CB_ID :
        hrtc->Tamper1EventCallback = pCallback;
        break;

      case HAL_RTC_MSPINIT_CB_ID :
        hrtc->MspInitCallback = pCallback;
        break;

      case HAL_RTC_MSPDEINIT_CB_ID :
        hrtc->MspDeInitCallback = pCallback;
        break;

      default :
        /* 返回错误状态 */
        status =  HAL_ERROR;
        break;
    }
  }
  else if (HAL_RTC_STATE_RESET == hrtc->State)
  {
    switch (CallbackID)
    {
      case HAL_RTC_MSPINIT_CB_ID :
        hrtc->MspInitCallback = pCallback;
        break;

      case HAL_RTC_MSPDEINIT_CB_ID :
        hrtc->MspDeInitCallback = pCallback;
        break;

      default :
        /* 返回错误状态 */
        status =  HAL_ERROR;
        break;
    }
  }
  else
  {
    /* 返回错误状态 */
    status =  HAL_ERROR;
  }

  /* 释放锁 */
  __HAL_UNLOCK(hrtc);

  return status;
}

/**
  * @brief  注销用户 RTC 回调，恢复为默认弱定义回调函数。
  * @param  hrtc RTC 句柄指针
  * @param  CallbackID 待注销的回调 ID，可取以下值之一：
  *          @arg @ref HAL_RTC_ALARM_A_EVENT_CB_ID          闹钟 A 事件回调 ID
  *          @arg @ref HAL_RTC_TAMPER1_EVENT_CB_ID          侵入检测 1 事件回调 ID
  *          @arg @ref HAL_RTC_MSPINIT_CB_ID                MSP 初始化回调 ID
  *          @arg @ref HAL_RTC_MSPDEINIT_CB_ID              MSP 反初始化回调 ID
  * @retval HAL 状态值
  */
HAL_StatusTypeDef HAL_RTC_UnRegisterCallback(RTC_HandleTypeDef *hrtc, HAL_RTC_CallbackIDTypeDef CallbackID)
{
  HAL_StatusTypeDef status = HAL_OK;

  /* 流程加锁 */
  __HAL_LOCK(hrtc);

  if (HAL_RTC_STATE_READY == hrtc->State)
  {
    switch (CallbackID)
    {
      case HAL_RTC_ALARM_A_EVENT_CB_ID :
        hrtc->AlarmAEventCallback = HAL_RTC_AlarmAEventCallback;         /* 默认弱定义 AlarmAEventCallback 回调 */
        break;

      case HAL_RTC_TAMPER1_EVENT_CB_ID :
        hrtc->Tamper1EventCallback = HAL_RTCEx_Tamper1EventCallback;         /* 默认弱定义 Tamper1EventCallback 回调 */
        break;

      case HAL_RTC_MSPINIT_CB_ID :
        hrtc->MspInitCallback = HAL_RTC_MspInit;
        break;

      case HAL_RTC_MSPDEINIT_CB_ID :
        hrtc->MspDeInitCallback = HAL_RTC_MspDeInit;
        break;

      default :
        /* 返回错误状态 */
        status =  HAL_ERROR;
        break;
    }
  }
  else if (HAL_RTC_STATE_RESET == hrtc->State)
  {
    switch (CallbackID)
    {
      case HAL_RTC_MSPINIT_CB_ID :
        hrtc->MspInitCallback = HAL_RTC_MspInit;
        break;

      case HAL_RTC_MSPDEINIT_CB_ID :
        hrtc->MspDeInitCallback = HAL_RTC_MspDeInit;
        break;

      default :
        /* 返回错误状态 */
        status =  HAL_ERROR;
        break;
    }
  }
  else
  {
    /* 返回错误状态 */
    status =  HAL_ERROR;
  }

  /* 释放锁 */
  __HAL_UNLOCK(hrtc);

  return status;
}
#endif /* USE_HAL_RTC_REGISTER_CALLBACKS */

/**
  * @brief  初始化 RTC 底层硬件支持（MSP）。
  * @param  hrtc   指向包含 RTC 配置信息的 RTC_HandleTypeDef 结构体指针。
  * @retval 无
  */
__weak void HAL_RTC_MspInit(RTC_HandleTypeDef *hrtc)
{
  /* 防止未使用参数触发编译告警 */
  UNUSED(hrtc);
  /* 注意：请勿直接修改本弱函数；如需配置 PWR/BKP 时钟、备份域解锁及 NVIC 中断，
           请在用户代码中重新实现 HAL_RTC_MspInit。
   */
}

/**
  * @brief  反初始化 RTC 底层硬件支持（MSP）。
  * @param  hrtc   指向包含 RTC 配置信息的 RTC_HandleTypeDef 结构体指针。
  * @retval 无
  */
__weak void HAL_RTC_MspDeInit(RTC_HandleTypeDef *hrtc)
{
  /* 防止未使用参数触发编译告警 */
  UNUSED(hrtc);
  /* 注意：请勿直接修改本弱函数；如需释放底层时钟与中断资源，
           请在用户代码中重新实现 HAL_RTC_MspDeInit。
   */
}

/**
  * @}
  */

/** @defgroup RTC_Exported_Functions_Group2 时间与日期操作函数
 *  @brief   RTC 时间与日期操作函数
 *
@verbatim
 ===============================================================================
                 ##### RTC 时间与日期操作函数 #####
 ===============================================================================

 [..] 本节提供用于读写 RTC 时间与软件维护日期的函数。

@endverbatim
  * @{
  */

/**
  * @brief  设置 RTC 当前时间（写入 32 位秒计数器，并自动对齐已启用的闹钟）。
  * @param  hrtc   指向包含 RTC 配置信息的 RTC_HandleTypeDef 结构体指针。
  * @param  sTime: 指向时间结构体的指针（仅支持 24 小时制）
  * @param  Format: 指定输入参数的编码格式，可取以下值之一：
  *            @arg RTC_FORMAT_BIN: 二进制（十进制数值）格式
  *            @arg RTC_FORMAT_BCD: BCD 编码格式
  * @retval HAL 状态值
  */
HAL_StatusTypeDef HAL_RTC_SetTime(RTC_HandleTypeDef *hrtc, RTC_TimeTypeDef *sTime, uint32_t Format)
{
  uint32_t counter_time = 0U, counter_alarm = 0U;

  /* 检查输入参数 */
  if ((hrtc == NULL) || (sTime == NULL))
  {
    return HAL_ERROR;
  }

  /* 断言检查参数合法性 */
  assert_param(IS_RTC_FORMAT(Format));

  /* 流程加锁 */
  __HAL_LOCK(hrtc);

  hrtc->State = HAL_RTC_STATE_BUSY;

  if (Format == RTC_FORMAT_BIN)
  {
    assert_param(IS_RTC_HOUR24(sTime->Hours));
    assert_param(IS_RTC_MINUTES(sTime->Minutes));
    assert_param(IS_RTC_SECONDS(sTime->Seconds));

    counter_time = (uint32_t)(((uint32_t)sTime->Hours * 3600U) + \
                              ((uint32_t)sTime->Minutes * 60U) + \
                              ((uint32_t)sTime->Seconds));
  }
  else
  {
    assert_param(IS_RTC_HOUR24(RTC_Bcd2ToByte(sTime->Hours)));
    assert_param(IS_RTC_MINUTES(RTC_Bcd2ToByte(sTime->Minutes)));
    assert_param(IS_RTC_SECONDS(RTC_Bcd2ToByte(sTime->Seconds)));

    counter_time = (((uint32_t)(RTC_Bcd2ToByte(sTime->Hours)) * 3600U) + \
                    ((uint32_t)(RTC_Bcd2ToByte(sTime->Minutes)) * 60U) + \
                    ((uint32_t)(RTC_Bcd2ToByte(sTime->Seconds))));
  }

  /* 向 RTC 寄存器写入时间计数值 */
  if (RTC_WriteTimeCounter(hrtc, counter_time) != HAL_OK)
  {
    /* 更新 RTC 状态 */
    hrtc->State = HAL_RTC_STATE_ERROR;

    /* 流程解锁 */
    __HAL_UNLOCK(hrtc);

    return HAL_ERROR;
  }
  else
  {
    /* 清除秒标志与溢出标志 */
    CLEAR_BIT(hrtc->Instance->CRL, (RTC_FLAG_SEC | RTC_FLAG_OW));

    /* 读取 RTC 寄存器中的当前闹钟计数值 */
    counter_alarm = RTC_ReadAlarmCounter(hrtc);

    /* 若闹钟已使能，重新对齐新时间 */
    if (counter_alarm != RTC_ALARM_RESETVALUE)
    {
      if (counter_alarm < counter_time)
      {
        /* 闹钟计数器顺延 1 天 */
        counter_alarm += (uint32_t)(24U * 3600U);

        /* 向 RTC 寄存器写入新的闹钟计数值 */
        if (RTC_WriteAlarmCounter(hrtc, counter_alarm) != HAL_OK)
        {
          /* 更新 RTC 状态 */
          hrtc->State = HAL_RTC_STATE_ERROR;

          /* 流程解锁 */
          __HAL_UNLOCK(hrtc);

          return HAL_ERROR;
        }
      }
    }

    hrtc->State = HAL_RTC_STATE_READY;

    __HAL_UNLOCK(hrtc);

    return HAL_OK;
  }
}

/**
  * @brief  获取 RTC 当前时间（若秒计数器已超过 24 小时，会自动扣减整天数并累加更新 DateToUpdate）。
  * @param  hrtc   指向包含 RTC 配置信息的 RTC_HandleTypeDef 结构体指针。
  * @param  sTime: 指向用于接收时间结果的结构体指针
  * @param  Format: 指定输出参数的编码格式，可取以下值之一：
  *            @arg RTC_FORMAT_BIN: 二进制（十进制数值）格式
  *            @arg RTC_FORMAT_BCD: BCD 编码格式
  * @retval HAL 状态值
  */
HAL_StatusTypeDef HAL_RTC_GetTime(RTC_HandleTypeDef *hrtc, RTC_TimeTypeDef *sTime, uint32_t Format)
{
  uint32_t counter_time = 0U, counter_alarm = 0U, days_elapsed = 0U, hours = 0U;

  /* 检查输入参数 */
  if ((hrtc == NULL) || (sTime == NULL))
  {
    return HAL_ERROR;
  }

  /* 断言检查参数合法性 */
  assert_param(IS_RTC_FORMAT(Format));

  /* 检查计数器是否发生溢出 */
  if (__HAL_RTC_OVERFLOW_GET_FLAG(hrtc, RTC_FLAG_OW))
  {
    return HAL_ERROR;
  }

  /* 读取时间计数值 */
  counter_time = RTC_ReadTimeCounter(hrtc);

  /* 使用读取结果填充时间结构体成员 */
  hours = counter_time / 3600U;
  sTime->Minutes  = (uint8_t)((counter_time % 3600U) / 60U);
  sTime->Seconds  = (uint8_t)((counter_time % 3600U) % 60U);

  if (hours >= 24U)
  {
    /* 计算自上次更新以来经过的天数 */
    days_elapsed = (hours / 24U);

    /* 填充 RTC_TimeTypeDef 结构体中的小时字段 */
    sTime->Hours = (hours % 24U);

    /* 读取 RTC 寄存器中的闹钟计数值 */
    counter_alarm = RTC_ReadAlarmCounter(hrtc);

    /* 计算距离闹钟触发的剩余秒数（仅在已设置且尚未过期时） */
    if ((counter_alarm != RTC_ALARM_RESETVALUE) && (counter_alarm > counter_time))
    {
      counter_alarm -= counter_time;
    }
    else
    {
      /* 若 counter_alarm < counter_time */
      /* 闹钟已到期但尚未停用 */
      counter_alarm = RTC_ALARM_RESETVALUE;
    }

    /* 按经过的整天数扣减计数器，得到当日时间 */
    counter_time -= (days_elapsed * 24U * 3600U);

    /* 向 RTC 寄存器写入时间计数值 */
    if (RTC_WriteTimeCounter(hrtc, counter_time) != HAL_OK)
    {
      return HAL_ERROR;
    }

    /* 设置更新后的闹钟值 */
    if (counter_alarm != RTC_ALARM_RESETVALUE)
    {
      counter_alarm += counter_time;

      /* 向 RTC 寄存器写入时间计数值 */
      if (RTC_WriteAlarmCounter(hrtc, counter_alarm) != HAL_OK)
      {
        return HAL_ERROR;
      }
    }
    else
    {
      /* 闹钟已触发，恢复为复位值以防意外再次触发 */
      if (RTC_WriteAlarmCounter(hrtc, counter_alarm) != HAL_OK)
      {
        return HAL_ERROR;
      }
    }

    /* 软件累加更新日期 */
    RTC_DateUpdate(hrtc, days_elapsed);
  }
  else
  {
    sTime->Hours = hours;
  }

  /* 检查参数格式 */
  if (Format != RTC_FORMAT_BIN)
  {
    /* 将时间结构体参数转换为 BCD 格式 */
    sTime->Hours    = (uint8_t)RTC_ByteToBcd2(sTime->Hours);
    sTime->Minutes  = (uint8_t)RTC_ByteToBcd2(sTime->Minutes);
    sTime->Seconds  = (uint8_t)RTC_ByteToBcd2(sTime->Seconds);
  }

  return HAL_OK;
}


/**
  * @brief  设置 RTC 当前日期（仅更新句柄 SRAM 中的 DateToUpdate，并自动计算星期）。
  * @note   由于 F103 无硬件日历寄存器，断电或系统复位后 DateToUpdate 会丢失；
  *         若需掉电保存日期，请在设置后同步写入 BKP 备份寄存器。
  * @param  hrtc   指向包含 RTC 配置信息的 RTC_HandleTypeDef 结构体指针。
  * @param  sDate: 指向日期结构体的指针
  * @param  Format: 指定输入参数的编码格式，可取以下值之一：
  *            @arg RTC_FORMAT_BIN: 二进制（十进制数值）格式
  *            @arg RTC_FORMAT_BCD: BCD 编码格式
  * @retval HAL 状态值
  */
HAL_StatusTypeDef HAL_RTC_SetDate(RTC_HandleTypeDef *hrtc, RTC_DateTypeDef *sDate, uint32_t Format)
{
  uint32_t counter_time = 0U, counter_alarm = 0U, hours = 0U;

  /* 检查输入参数 */
  if ((hrtc == NULL) || (sDate == NULL))
  {
    return HAL_ERROR;
  }

  /* 断言检查参数合法性 */
  assert_param(IS_RTC_FORMAT(Format));

  /* 流程加锁 */
  __HAL_LOCK(hrtc);

  hrtc->State = HAL_RTC_STATE_BUSY;

  if (Format == RTC_FORMAT_BIN)
  {
    assert_param(IS_RTC_YEAR(sDate->Year));
    assert_param(IS_RTC_MONTH(sDate->Month));
    assert_param(IS_RTC_DATE(sDate->Date));

    /* 更新当前日期 */
    hrtc->DateToUpdate.Year  = sDate->Year;
    hrtc->DateToUpdate.Month = sDate->Month;
    hrtc->DateToUpdate.Date  = sDate->Date;
  }
  else
  {
    assert_param(IS_RTC_YEAR(RTC_Bcd2ToByte(sDate->Year)));
    assert_param(IS_RTC_MONTH(RTC_Bcd2ToByte(sDate->Month)));
    assert_param(IS_RTC_DATE(RTC_Bcd2ToByte(sDate->Date)));

    /* 更新当前日期 */
    hrtc->DateToUpdate.Year  = RTC_Bcd2ToByte(sDate->Year);
    hrtc->DateToUpdate.Month = RTC_Bcd2ToByte(sDate->Month);
    hrtc->DateToUpdate.Date  = RTC_Bcd2ToByte(sDate->Date);
  }

  /* 用户传入的星期会被自动计算结果覆盖，可忽略不填 */
  hrtc->DateToUpdate.WeekDay = RTC_WeekDayNum(hrtc->DateToUpdate.Year, hrtc->DateToUpdate.Month, hrtc->DateToUpdate.Date);
  sDate->WeekDay = hrtc->DateToUpdate.WeekDay;

  /* 归一化时间计数器以对齐到当天 */
  /* 读取时间计数值 */
  counter_time = RTC_ReadTimeCounter(hrtc);

  /* 使用读取结果填充时间结构体成员 */
  hours = counter_time / 3600U;
  if (hours > 24U)
  {
    /* 按经过的整天数扣减计数器，得到当日时间 */
    counter_time -= ((hours / 24U) * 24U * 3600U);
    /* 向 RTC 寄存器写入时间计数值 */
    if (RTC_WriteTimeCounter(hrtc, counter_time) != HAL_OK)
    {
      /* 更新 RTC 状态 */
      hrtc->State = HAL_RTC_STATE_ERROR;

      /* 流程解锁 */
      __HAL_UNLOCK(hrtc);

      return HAL_ERROR;
    }

    /* 读取 RTC 寄存器中的当前闹钟计数值 */
    counter_alarm = RTC_ReadAlarmCounter(hrtc);

    /* 若闹钟已使能，重新对齐新时间 */
    if (counter_alarm != RTC_ALARM_RESETVALUE)
    {
      if (counter_alarm < counter_time)
      {
        /* 闹钟计数器顺延 1 天 */
        counter_alarm += (uint32_t)(24U * 3600U);

        /* 向 RTC 寄存器写入新的闹钟计数值 */
        if (RTC_WriteAlarmCounter(hrtc, counter_alarm) != HAL_OK)
        {
          /* 更新 RTC 状态 */
          hrtc->State = HAL_RTC_STATE_ERROR;

          /* 流程解锁 */
          __HAL_UNLOCK(hrtc);

          return HAL_ERROR;
        }
      }
    }


  }

  hrtc->State = HAL_RTC_STATE_READY ;

  /* 流程解锁 */
  __HAL_UNLOCK(hrtc);

  return HAL_OK;
}

/**
  * @brief  获取 RTC 当前日期（内部先调用 HAL_RTC_GetTime() 处理跨天进位，再返回 DateToUpdate）。
  * @param  hrtc   指向包含 RTC 配置信息的 RTC_HandleTypeDef 结构体指针。
  * @param  sDate: 指向用于接收日期结果的结构体指针
  * @param  Format: 指定输出参数的编码格式，可取以下值之一：
  *            @arg RTC_FORMAT_BIN: 二进制（十进制数值）格式
  *            @arg RTC_FORMAT_BCD: BCD 编码格式
  * @retval HAL 状态值
  */
HAL_StatusTypeDef HAL_RTC_GetDate(RTC_HandleTypeDef *hrtc, RTC_DateTypeDef *sDate, uint32_t Format)
{
  RTC_TimeTypeDef stime = {0U};

  /* 检查输入参数 */
  if ((hrtc == NULL) || (sDate == NULL))
  {
    return HAL_ERROR;
  }

  /* 断言检查参数合法性 */
  assert_param(IS_RTC_FORMAT(Format));

  /* 调用 HAL_RTC_GetTime()，若计数器超过 24 小时则自动更新日期 */
  if (HAL_RTC_GetTime(hrtc, &stime, RTC_FORMAT_BIN) != HAL_OK)
  {
    return HAL_ERROR;
  }

  /* 使用读取结果填充时间结构体成员 */
  sDate->WeekDay  = hrtc->DateToUpdate.WeekDay;
  sDate->Year     = hrtc->DateToUpdate.Year;
  sDate->Month    = hrtc->DateToUpdate.Month;
  sDate->Date     = hrtc->DateToUpdate.Date;

  /* 检查参数格式 */
  if (Format != RTC_FORMAT_BIN)
  {
    /* 将日期结构体参数转换为 BCD 格式 */
    sDate->Year   = (uint8_t)RTC_ByteToBcd2(sDate->Year);
    sDate->Month  = (uint8_t)RTC_ByteToBcd2(sDate->Month);
    sDate->Date   = (uint8_t)RTC_ByteToBcd2(sDate->Date);
  }
  return HAL_OK;
}

/**
  * @}
  */

/** @defgroup RTC_Exported_Functions_Group3 闹钟功能函数
 *  @brief   RTC 闹钟功能函数
 *
@verbatim
 ===============================================================================
                 ##### RTC 闹钟功能函数 #####
 ===============================================================================

 [..] 本节提供用于配置、读取、停用及响应 RTC 闹钟的函数。

@endverbatim
  * @{
  */

/**
  * @brief  设置指定的 RTC 闹钟（轮询模式）。
  * @note   若设定时间小于当前时间，则自动顺延 1 天（+86400 秒）；仅单次触发。
  * @param  hrtc   指向包含 RTC 配置信息的 RTC_HandleTypeDef 结构体指针。
  * @param  sAlarm: 指向闹钟配置结构体的指针
  * @param  Format: 指定输入参数的编码格式，可取以下值之一：
  *             @arg RTC_FORMAT_BIN: 二进制（十进制数值）格式
  *             @arg RTC_FORMAT_BCD: BCD 编码格式
  * @retval HAL 状态值
  */
HAL_StatusTypeDef HAL_RTC_SetAlarm(RTC_HandleTypeDef *hrtc, RTC_AlarmTypeDef *sAlarm, uint32_t Format)
{
  uint32_t counter_alarm = 0U, counter_time;
  RTC_TimeTypeDef stime = {0U};

  /* 检查输入参数 */
  if ((hrtc == NULL) || (sAlarm == NULL))
  {
    return HAL_ERROR;
  }

  /* 断言检查参数合法性 */
  assert_param(IS_RTC_FORMAT(Format));
  assert_param(IS_RTC_ALARM(sAlarm->Alarm));

  /* 流程加锁 */
  __HAL_LOCK(hrtc);

  hrtc->State = HAL_RTC_STATE_BUSY;

  /* 调用 HAL_RTC_GetTime()，若计数器超过 24 小时则自动更新日期 */
  if (HAL_RTC_GetTime(hrtc, &stime, RTC_FORMAT_BIN) != HAL_OK)
  {
    return HAL_ERROR;
  }

  /* 将时间转换为当日秒数 */
  counter_time = (uint32_t)(((uint32_t)stime.Hours * 3600U) + \
                            ((uint32_t)stime.Minutes * 60U) + \
                            ((uint32_t)stime.Seconds));

  if (Format == RTC_FORMAT_BIN)
  {
    assert_param(IS_RTC_HOUR24(sAlarm->AlarmTime.Hours));
    assert_param(IS_RTC_MINUTES(sAlarm->AlarmTime.Minutes));
    assert_param(IS_RTC_SECONDS(sAlarm->AlarmTime.Seconds));

    counter_alarm = (uint32_t)(((uint32_t)sAlarm->AlarmTime.Hours * 3600U) + \
                               ((uint32_t)sAlarm->AlarmTime.Minutes * 60U) + \
                               ((uint32_t)sAlarm->AlarmTime.Seconds));
  }
  else
  {
    assert_param(IS_RTC_HOUR24(RTC_Bcd2ToByte(sAlarm->AlarmTime.Hours)));
    assert_param(IS_RTC_MINUTES(RTC_Bcd2ToByte(sAlarm->AlarmTime.Minutes)));
    assert_param(IS_RTC_SECONDS(RTC_Bcd2ToByte(sAlarm->AlarmTime.Seconds)));

    counter_alarm = (((uint32_t)(RTC_Bcd2ToByte(sAlarm->AlarmTime.Hours)) * 3600U) + \
                     ((uint32_t)(RTC_Bcd2ToByte(sAlarm->AlarmTime.Minutes)) * 60U) + \
                     ((uint32_t)RTC_Bcd2ToByte(sAlarm->AlarmTime.Seconds)));
  }

  /* 确保闹钟在当天内到期，否则顺延 1 天 */
  if (counter_alarm < counter_time)
  {
    /* 闹钟计数器顺延 1 天 */
    counter_alarm += (uint32_t)(24U * 3600U);
  }

  /* 向 RTC 寄存器写入闹钟计数值 */
  if (RTC_WriteAlarmCounter(hrtc, counter_alarm) != HAL_OK)
  {
    /* 更新 RTC 状态 */
    hrtc->State = HAL_RTC_STATE_ERROR;

    /* 流程解锁 */
    __HAL_UNLOCK(hrtc);

    return HAL_ERROR;
  }
  else
  {
    hrtc->State = HAL_RTC_STATE_READY;

    __HAL_UNLOCK(hrtc);

    return HAL_OK;
  }
}

/**
  * @brief  设置指定的 RTC 闹钟并使能中断（含 EXTI 17 上升沿触发配置）。
  * @param  hrtc   指向包含 RTC 配置信息的 RTC_HandleTypeDef 结构体指针。
  * @param  sAlarm: 指向闹钟配置结构体的指针
  * @param  Format: 指定输入参数的编码格式，可取以下值之一：
  *             @arg RTC_FORMAT_BIN: 二进制（十进制数值）格式
  *             @arg RTC_FORMAT_BCD: BCD 编码格式
  * @note   使能闹钟功能前必须先调用 HAL_RTC_SetTime() 设置基准时间。
  * @retval HAL 状态值
  */
HAL_StatusTypeDef HAL_RTC_SetAlarm_IT(RTC_HandleTypeDef *hrtc, RTC_AlarmTypeDef *sAlarm, uint32_t Format)
{
  uint32_t counter_alarm = 0U, counter_time;
  RTC_TimeTypeDef stime = {0U};

  /* 检查输入参数 */
  if ((hrtc == NULL) || (sAlarm == NULL))
  {
    return HAL_ERROR;
  }

  /* 断言检查参数合法性 */
  assert_param(IS_RTC_FORMAT(Format));
  assert_param(IS_RTC_ALARM(sAlarm->Alarm));

  /* 流程加锁 */
  __HAL_LOCK(hrtc);

  hrtc->State = HAL_RTC_STATE_BUSY;

  /* 调用 HAL_RTC_GetTime()，若计数器超过 24 小时则自动更新日期 */
  if (HAL_RTC_GetTime(hrtc, &stime, RTC_FORMAT_BIN) != HAL_OK)
  {
    return HAL_ERROR;
  }

  /* 将时间转换为当日秒数 */
  counter_time = (uint32_t)(((uint32_t)stime.Hours * 3600U) + \
                            ((uint32_t)stime.Minutes * 60U) + \
                            ((uint32_t)stime.Seconds));

  if (Format == RTC_FORMAT_BIN)
  {
    assert_param(IS_RTC_HOUR24(sAlarm->AlarmTime.Hours));
    assert_param(IS_RTC_MINUTES(sAlarm->AlarmTime.Minutes));
    assert_param(IS_RTC_SECONDS(sAlarm->AlarmTime.Seconds));

    counter_alarm = (uint32_t)(((uint32_t)sAlarm->AlarmTime.Hours * 3600U) + \
                               ((uint32_t)sAlarm->AlarmTime.Minutes * 60U) + \
                               ((uint32_t)sAlarm->AlarmTime.Seconds));
  }
  else
  {
    assert_param(IS_RTC_HOUR24(RTC_Bcd2ToByte(sAlarm->AlarmTime.Hours)));
    assert_param(IS_RTC_MINUTES(RTC_Bcd2ToByte(sAlarm->AlarmTime.Minutes)));
    assert_param(IS_RTC_SECONDS(RTC_Bcd2ToByte(sAlarm->AlarmTime.Seconds)));

    counter_alarm = (((uint32_t)(RTC_Bcd2ToByte(sAlarm->AlarmTime.Hours)) * 3600U) + \
                     ((uint32_t)(RTC_Bcd2ToByte(sAlarm->AlarmTime.Minutes)) * 60U) + \
                     ((uint32_t)RTC_Bcd2ToByte(sAlarm->AlarmTime.Seconds)));
  }

  /* 确保闹钟在当天内到期，否则顺延 1 天 */
  if (counter_alarm < counter_time)
  {
    /* 闹钟计数器顺延 1 天 */
    counter_alarm += (uint32_t)(24U * 3600U);
  }

  /* 向 RTC 寄存器写入闹钟计数值 */
  if (RTC_WriteAlarmCounter(hrtc, counter_alarm) != HAL_OK)
  {
    /* 更新 RTC 状态 */
    hrtc->State = HAL_RTC_STATE_ERROR;

    /* 流程解锁 */
    __HAL_UNLOCK(hrtc);

    return HAL_ERROR;
  }
  else
  {
    /* 清除闹钟 A 标志位 */
    __HAL_RTC_ALARM_CLEAR_FLAG(hrtc, RTC_FLAG_ALRAF);

    /* 使能闹钟中断 */
    __HAL_RTC_ALARM_ENABLE_IT(hrtc, RTC_IT_ALRA);

    /* 配置 RTC 闹钟对应的 EXTI 17 中断线 */
    __HAL_RTC_ALARM_EXTI_ENABLE_IT();

    __HAL_RTC_ALARM_EXTI_ENABLE_RISING_EDGE();

    hrtc->State = HAL_RTC_STATE_READY;

    __HAL_UNLOCK(hrtc);

    return HAL_OK;
  }
}

/**
  * @brief  获取当前设置的 RTC 闹钟时间。
  * @param  hrtc   指向包含 RTC 配置信息的 RTC_HandleTypeDef 结构体指针。
  * @param  sAlarm: 指向用于接收闹钟时间的结构体指针
  * @param  Alarm: 指定闹钟编号，可取：
  *             @arg RTC_ALARM_A: 闹钟 A
  * @param  Format: 指定输出参数的编码格式，可取以下值之一：
  *             @arg RTC_FORMAT_BIN: 二进制（十进制数值）格式
  *             @arg RTC_FORMAT_BCD: BCD 编码格式
  * @retval HAL 状态值
  */
HAL_StatusTypeDef HAL_RTC_GetAlarm(RTC_HandleTypeDef *hrtc, RTC_AlarmTypeDef *sAlarm, uint32_t Alarm, uint32_t Format)
{
  uint32_t counter_alarm = 0U;

  /* 防止未使用参数触发编译告警 */
  UNUSED(Alarm);

  /* 检查输入参数 */
  if ((hrtc == NULL) || (sAlarm == NULL))
  {
    return HAL_ERROR;
  }

  /* 断言检查参数合法性 */
  assert_param(IS_RTC_FORMAT(Format));
  assert_param(IS_RTC_ALARM(Alarm));

  /* 读取 RTC 寄存器中的闹钟计数值 */
  counter_alarm = RTC_ReadAlarmCounter(hrtc);

  /* 使用读取结果填充结构体 */
  /* 将小时限制在一天范围内（0~23） */
  sAlarm->AlarmTime.Hours   = (uint32_t)((counter_alarm / 3600U) % 24U);
  sAlarm->AlarmTime.Minutes = (uint32_t)((counter_alarm % 3600U) / 60U);
  sAlarm->AlarmTime.Seconds = (uint32_t)((counter_alarm % 3600U) % 60U);

  if (Format != RTC_FORMAT_BIN)
  {
    sAlarm->AlarmTime.Hours   = RTC_ByteToBcd2(sAlarm->AlarmTime.Hours);
    sAlarm->AlarmTime.Minutes = RTC_ByteToBcd2(sAlarm->AlarmTime.Minutes);
    sAlarm->AlarmTime.Seconds = RTC_ByteToBcd2(sAlarm->AlarmTime.Seconds);
  }

  return HAL_OK;
}

/**
  * @brief  停用指定的 RTC 闹钟（关闭中断并恢复 ALRH/ALRL 为复位值 0xFFFF）。
  * @param  hrtc   指向包含 RTC 配置信息的 RTC_HandleTypeDef 结构体指针。
  * @param  Alarm: 指定闹钟编号，可取：
  *            @arg RTC_ALARM_A: 闹钟 A
  * @retval HAL 状态值
  */
HAL_StatusTypeDef HAL_RTC_DeactivateAlarm(RTC_HandleTypeDef *hrtc, uint32_t Alarm)
{
  /* 防止未使用参数触发编译告警 */
  UNUSED(Alarm);

  /* 断言检查参数合法性 */
  assert_param(IS_RTC_ALARM(Alarm));

  /* 检查输入参数 */
  if (hrtc == NULL)
  {
    return HAL_ERROR;
  }

  /* 流程加锁 */
  __HAL_LOCK(hrtc);

  hrtc->State = HAL_RTC_STATE_BUSY;

  /* 若使用中断模式，必须先禁用中断源 */
  __HAL_RTC_ALARM_DISABLE_IT(hrtc, RTC_IT_ALRA);

  /* 进入配置模式 */
  if (RTC_EnterInitMode(hrtc) != HAL_OK)
  {
    /* 更新 RTC 状态 */
    hrtc->State = HAL_RTC_STATE_ERROR;

    /* 流程解锁 */
    __HAL_UNLOCK(hrtc);

    return HAL_ERROR;
  }
  else
  {
    /* 清除闹钟 A 标志位 */
    __HAL_RTC_ALARM_CLEAR_FLAG(hrtc, RTC_FLAG_ALRAF);

    /* 将 ALRH 与 ALRL 寄存器恢复为默认复位值 */
    WRITE_REG(hrtc->Instance->ALRH, RTC_ALARM_RESETVALUE_REGISTER);
    WRITE_REG(hrtc->Instance->ALRL, RTC_ALARM_RESETVALUE_REGISTER);

    /* 禁用 RTC 闹钟对应的 EXTI 17 配置 */
    __HAL_RTC_ALARM_EXTI_DISABLE_IT();

    /* 等待退出配置模式并同步 */
    if (RTC_ExitInitMode(hrtc) != HAL_OK)
    {
      hrtc->State = HAL_RTC_STATE_ERROR;

      /* 流程解锁 */
      __HAL_UNLOCK(hrtc);

      return HAL_ERROR;
    }
  }
  hrtc->State = HAL_RTC_STATE_READY;

  /* 流程解锁 */
  __HAL_UNLOCK(hrtc);

  return HAL_OK;
}

/**
  * @brief  处理 RTC 闹钟中断请求。
  * @param  hrtc   指向包含 RTC 配置信息的 RTC_HandleTypeDef 结构体指针。
  * @retval 无
  */
void HAL_RTC_AlarmIRQHandler(RTC_HandleTypeDef *hrtc)
{
  if (__HAL_RTC_ALARM_GET_IT_SOURCE(hrtc, RTC_IT_ALRA))
  {
    /* 获取中断标志状态 */
    if (__HAL_RTC_ALARM_GET_FLAG(hrtc, RTC_FLAG_ALRAF) != (uint32_t)RESET)
    {
      /* 调用闹钟 A 回调函数 */
#if (USE_HAL_RTC_REGISTER_CALLBACKS == 1)
      hrtc->AlarmAEventCallback(hrtc);
#else
      HAL_RTC_AlarmAEventCallback(hrtc);
#endif /* USE_HAL_RTC_REGISTER_CALLBACKS */

      /* 清除闹钟中断挂起位 */
      __HAL_RTC_ALARM_CLEAR_FLAG(hrtc, RTC_FLAG_ALRAF);
    }
  }

  /* 清除 RTC 闹钟对应的 EXTI 挂起标志 */
  __HAL_RTC_ALARM_EXTI_CLEAR_FLAG();

  /* 恢复 RTC 状态为就绪 */
  hrtc->State = HAL_RTC_STATE_READY;
}

/**
  * @brief  闹钟 A 事件回调函数。
  * @param  hrtc   指向包含 RTC 配置信息的 RTC_HandleTypeDef 结构体指针。
  * @retval 无
  */
__weak void HAL_RTC_AlarmAEventCallback(RTC_HandleTypeDef *hrtc)
{
  /* 防止未使用参数触发编译告警 */
  UNUSED(hrtc);
  /* 注意：请勿直接修改本弱函数；如需使用回调，
           请在用户代码中重新实现 HAL_RTC_AlarmAEventCallback。
   */
}

/**
  * @brief  轮询等待闹钟 A 事件发生。
  * @param  hrtc   指向包含 RTC 配置信息的 RTC_HandleTypeDef 结构体指针。
  * @param  Timeout: 超时时长（单位：ms；传 HAL_MAX_DELAY 表示永久等待）
  * @retval HAL 状态值
  */
HAL_StatusTypeDef HAL_RTC_PollForAlarmAEvent(RTC_HandleTypeDef *hrtc, uint32_t Timeout)
{
  uint32_t tickstart = HAL_GetTick();

  /* 检查输入参数 */
  if (hrtc == NULL)
  {
    return HAL_ERROR;
  }

  while (__HAL_RTC_ALARM_GET_FLAG(hrtc, RTC_FLAG_ALRAF) == RESET)
  {
    if (Timeout != HAL_MAX_DELAY)
    {
      if ((Timeout == 0) || ((HAL_GetTick() - tickstart) > Timeout))
      {
        hrtc->State = HAL_RTC_STATE_TIMEOUT;
        return HAL_TIMEOUT;
      }
    }
  }

  /* 清除闹钟中断挂起位 */
  __HAL_RTC_ALARM_CLEAR_FLAG(hrtc, RTC_FLAG_ALRAF);

  /* 恢复 RTC 状态为就绪 */
  hrtc->State = HAL_RTC_STATE_READY;

  return HAL_OK;
}

/**
  * @}
  */

/** @defgroup RTC_Exported_Functions_Group4 外设状态函数
 *  @brief   外设状态函数
 *
@verbatim
 ===============================================================================
                     ##### 外设状态函数 #####
 ===============================================================================
    [..]
    本小节提供用于获取 RTC 当前运行状态的函数。

@endverbatim
  * @{
  */
/**
  * @brief  返回 RTC 当前 HAL 状态。
  * @param  hrtc   指向包含 RTC 配置信息的 RTC_HandleTypeDef 结构体指针。
  * @retval HAL 状态值
  */
HAL_RTCStateTypeDef HAL_RTC_GetState(RTC_HandleTypeDef *hrtc)
{
  return hrtc->State;
}

/**
  * @}
  */

/** @defgroup RTC_Exported_Functions_Group5 外设控制函数
 *  @brief   外设控制函数
 *
@verbatim
 ===============================================================================
                     ##### 外设控制函数 #####
 ===============================================================================
    [..]
    本小节提供用于等待 RTC 寄存器与 APB1 时钟完成同步的函数。

@endverbatim
  * @{
  */

/**
  * @brief  等待 RTC 影子寄存器（RTC_CNT、RTC_ALR、RTC_PRL）与 APB1 时钟完成同步。
  * @note   在 APB 复位或 APB 时钟停止恢复后的首次读取操作前，必须先调用本函数。
  * @param  hrtc   指向包含 RTC 配置信息的 RTC_HandleTypeDef 结构体指针。
  * @retval HAL 状态值
  */
HAL_StatusTypeDef HAL_RTC_WaitForSynchro(RTC_HandleTypeDef *hrtc)
{
  uint32_t tickstart = 0U;

  /* 检查输入参数 */
  if (hrtc == NULL)
  {
    return HAL_ERROR;
  }

  /* 清除 RSF 同步标志 */
  CLEAR_BIT(hrtc->Instance->CRL, RTC_FLAG_RSF);

  tickstart = HAL_GetTick();

  /* 等待寄存器与 APB1 时钟完成同步 */
  while ((hrtc->Instance->CRL & RTC_FLAG_RSF) == (uint32_t)RESET)
  {
    if ((HAL_GetTick() - tickstart) >  RTC_TIMEOUT_VALUE)
    {
      return HAL_TIMEOUT;
    }
  }

  return HAL_OK;
}

/**
  * @}
  */


/**
  * @}
  */

/** @addtogroup RTC_Private_Functions
  * @{
  */


/**
  * @brief  读取 RTC_CNT 高/低 16 位寄存器组成的 32 位时间计数器（带跨进位防撕裂重读）。
  * @param  hrtc   指向包含 RTC 配置信息的 RTC_HandleTypeDef 结构体指针。
  * @retval 32 位时间计数值
  */
static uint32_t RTC_ReadTimeCounter(RTC_HandleTypeDef *hrtc)
{
  uint16_t high1 = 0U, high2 = 0U, low = 0U;
  uint32_t timecounter = 0U;

  high1 = READ_REG(hrtc->Instance->CNTH & RTC_CNTH_RTC_CNT);
  low   = READ_REG(hrtc->Instance->CNTL & RTC_CNTL_RTC_CNT);
  high2 = READ_REG(hrtc->Instance->CNTH & RTC_CNTH_RTC_CNT);

  if (high1 != high2)
  {
    /* 读取 CNTL 与 CNTH 期间计数器发生了高 16 位进位，
       需重新读取 CNTL 并与 high2 组合以防读撕裂 */
    timecounter = (((uint32_t) high2 << 16U) | READ_REG(hrtc->Instance->CNTL & RTC_CNTL_RTC_CNT));
  }
  else
  {
    /* 读取 CNTL 与 CNTH 期间未发生进位，直接使用首次读取值组合 */
    timecounter = (((uint32_t) high1 << 16U) | low);
  }

  return timecounter;
}

/**
  * @brief  向 RTC_CNT 寄存器写入 32 位时间计数值。
  * @param  hrtc   指向包含 RTC 配置信息的 RTC_HandleTypeDef 结构体指针。
  * @param  TimeCounter: 待写入 RTC_CNT 寄存器的 32 位计数值
  * @retval HAL 状态值
  */
static HAL_StatusTypeDef RTC_WriteTimeCounter(RTC_HandleTypeDef *hrtc, uint32_t TimeCounter)
{
  HAL_StatusTypeDef status = HAL_OK;

  /* 进入配置模式 */
  if (RTC_EnterInitMode(hrtc) != HAL_OK)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* 写入 RTC 计数器高 16 位 */
    WRITE_REG(hrtc->Instance->CNTH, (TimeCounter >> 16U));
    /* 写入 RTC 计数器低 16 位 */
    WRITE_REG(hrtc->Instance->CNTL, (TimeCounter & RTC_CNTL_RTC_CNT));

    /* 等待退出配置模式并同步 */
    if (RTC_ExitInitMode(hrtc) != HAL_OK)
    {
      status = HAL_ERROR;
    }
  }

  return status;
}

/**
  * @brief  读取 RTC_ALR 寄存器中的 32 位闹钟计数值。
  * @param  hrtc   指向包含 RTC 配置信息的 RTC_HandleTypeDef 结构体指针。
  * @retval 32 位闹钟计数值
  */
static uint32_t RTC_ReadAlarmCounter(RTC_HandleTypeDef *hrtc)
{
  uint16_t high1 = 0U, low = 0U;

  high1 = READ_REG(hrtc->Instance->ALRH & RTC_CNTH_RTC_CNT);
  low   = READ_REG(hrtc->Instance->ALRL & RTC_CNTL_RTC_CNT);

  return (((uint32_t) high1 << 16U) | low);
}

/**
  * @brief  向 RTC_ALR 寄存器写入 32 位闹钟计数值。
  * @param  hrtc   指向包含 RTC 配置信息的 RTC_HandleTypeDef 结构体指针。
  * @param  AlarmCounter: 待写入 RTC_ALR 寄存器的 32 位计数值
  * @retval HAL 状态值
  */
static HAL_StatusTypeDef RTC_WriteAlarmCounter(RTC_HandleTypeDef *hrtc, uint32_t AlarmCounter)
{
  HAL_StatusTypeDef status = HAL_OK;

  /* 进入配置模式 */
  if (RTC_EnterInitMode(hrtc) != HAL_OK)
  {
    status = HAL_ERROR;
  }
  else
  {
    /* 写入 RTC 计数器高 16 位 */
    WRITE_REG(hrtc->Instance->ALRH, (AlarmCounter >> 16U));
    /* 写入 RTC 计数器低 16 位 */
    WRITE_REG(hrtc->Instance->ALRL, (AlarmCounter & RTC_ALRL_RTC_ALR));

    /* 等待退出配置模式并同步 */
    if (RTC_ExitInitMode(hrtc) != HAL_OK)
    {
      status = HAL_ERROR;
    }
  }

  return status;
}

/**
  * @brief  进入 RTC 初始化（配置）模式（等待 RTOFF 置位后置位 CNF 关闭写保护）。
  * @param  hrtc   指向包含 RTC 配置信息的 RTC_HandleTypeDef 结构体指针。
  * @retval HAL 状态值
  */
static HAL_StatusTypeDef RTC_EnterInitMode(RTC_HandleTypeDef *hrtc)
{
  uint32_t tickstart = 0U;

  tickstart = HAL_GetTick();
  /* 等待 RTC 退出忙状态（RTOFF=1），超时则返回 */
  while ((hrtc->Instance->CRL & RTC_CRL_RTOFF) == (uint32_t)RESET)
  {
    if ((HAL_GetTick() - tickstart) >  RTC_TIMEOUT_VALUE)
    {
      return HAL_TIMEOUT;
    }
  }

  /* 关闭 RTC 寄存器写保护（置位 CNF 进入配置模式） */
  __HAL_RTC_WRITEPROTECTION_DISABLE(hrtc);


  return HAL_OK;
}

/**
  * @brief  退出 RTC 初始化（配置）模式（清零 CNF 开启写保护并等待 RTOFF 置位）。
  * @param  hrtc   指向包含 RTC 配置信息的 RTC_HandleTypeDef 结构体指针。
  * @retval HAL 状态值
  */
static HAL_StatusTypeDef RTC_ExitInitMode(RTC_HandleTypeDef *hrtc)
{
  uint32_t tickstart = 0U;

  /* 开启 RTC 寄存器写保护（清零 CNF 退出配置模式） */
  __HAL_RTC_WRITEPROTECTION_ENABLE(hrtc);

  tickstart = HAL_GetTick();
  /* 等待 RTC 退出忙状态（RTOFF=1），超时则返回 */
  while ((hrtc->Instance->CRL & RTC_CRL_RTOFF) == (uint32_t)RESET)
  {
    if ((HAL_GetTick() - tickstart) >  RTC_TIMEOUT_VALUE)
    {
      return HAL_TIMEOUT;
    }
  }

  return HAL_OK;
}

/**
  * @brief  将两位十进制数转换为 BCD 编码格式。
  * @param  Value: 待转换的字节值
  * @retval 转换后的 BCD 字节
  */
static uint8_t RTC_ByteToBcd2(uint8_t Value)
{
  uint32_t bcdhigh = 0U;

  while (Value >= 10U)
  {
    bcdhigh++;
    Value -= 10U;
  }

  return ((uint8_t)(bcdhigh << 4U) | Value);
}

/**
  * @brief  将两位 BCD 编码转换为二进制（十进制数值）。
  * @param  Value: 待转换的 BCD 值
  * @retval 转换后的二进制字节
  */
static uint8_t RTC_Bcd2ToByte(uint8_t Value)
{
  uint32_t tmp = 0U;
  tmp = ((uint8_t)(Value & (uint8_t)0xF0) >> (uint8_t)0x4) * 10U;
  return (tmp + (Value & (uint8_t)0x0F));
}

/**
  * @brief  在时间跨过 23:59:59 时按经过的天数软件累加更新 DateToUpdate。
  * @param  hrtc   指向包含 RTC 配置信息的 RTC_HandleTypeDef 结构体指针。
  * @param  DayElapsed: 自上次日期更新以来经过的天数
  * @retval 无
  */
static void RTC_DateUpdate(RTC_HandleTypeDef *hrtc, uint32_t DayElapsed)
{
  uint32_t year = 0U, month = 0U, day = 0U;
  uint32_t loop = 0U;

  /* 获取当前年份 */
  year = hrtc->DateToUpdate.Year;

  /* 获取当前月份与日期 */
  month = hrtc->DateToUpdate.Month;
  day = hrtc->DateToUpdate.Date;

  for (loop = 0U; loop < DayElapsed; loop++)
  {
    if ((month == 1U) || (month == 3U) || (month == 5U) || (month == 7U) || \
        (month == 8U) || (month == 10U) || (month == 12U))
    {
      if (day < 31U)
      {
        day++;
      }
      /* 当前日为 31 号 */
      else
      {
        if (month != 12U)
        {
          month++;
          day = 1U;
        }
        /* 当前为 12 月 31 日，跨年进位 */
        else
        {
          month = 1U;
          day = 1U;
          year++;
        }
      }
    }
    else if ((month == 4U) || (month == 6U) || (month == 9U) || (month == 11U))
    {
      if (day < 30U)
      {
        day++;
      }
      /* 当前日为 30 号 */
      else
      {
        month++;
        day = 1U;
      }
    }
    else if (month == 2U)
    {
      if (day < 28U)
      {
        day++;
      }
      else if (day == 28U)
      {
        /* 闰年 2 月有 29 天 */
        if (RTC_IsLeapYear(year))
        {
          day++;
        }
        else
        {
          month++;
          day = 1U;
        }
      }
      else if (day == 29U)
      {
        month++;
        day = 1U;
      }
    }
  }

  /* 更新年份 */
  hrtc->DateToUpdate.Year = year;

  /* 更新月份与日期 */
  hrtc->DateToUpdate.Month = month;
  hrtc->DateToUpdate.Date = day;

  /* 更新星期 */
  hrtc->DateToUpdate.WeekDay = RTC_WeekDayNum(year, month, day);
}

/**
  * @brief  判断传入年份是否为闰年。
  * @param  nYear  待判断的年份
  * @retval 1: 闰年
  *         0: 平年
  */
static uint8_t RTC_IsLeapYear(uint16_t nYear)
{
  if ((nYear % 4U) != 0U)
  {
    return 0U;
  }

  if ((nYear % 100U) != 0U)
  {
    return 1U;
  }

  if ((nYear % 400U) == 0U)
  {
    return 1U;
  }
  else
  {
    return 0U;
  }
}

/**
  * @brief  根据年月日计算星期几（基于公历 2000 年及之后）。
  * @param  nYear   相对 2000 年的年份偏移（0~99）
  * @param  nMonth  月份（1~12）
  * @param  nDay    日期（1~31）
  * @note   算法假设实际年份 >= 2000 年
  * @retval 返回以下枚举值之一：
  *         @arg RTC_WEEKDAY_MONDAY
  *         @arg RTC_WEEKDAY_TUESDAY
  *         @arg RTC_WEEKDAY_WEDNESDAY
  *         @arg RTC_WEEKDAY_THURSDAY
  *         @arg RTC_WEEKDAY_FRIDAY
  *         @arg RTC_WEEKDAY_SATURDAY
  *         @arg RTC_WEEKDAY_SUNDAY
  */
static uint8_t RTC_WeekDayNum(uint32_t nYear, uint8_t nMonth, uint8_t nDay)
{
  uint32_t year = 0U, weekday = 0U;

  year = 2000U + nYear;

  if (nMonth < 3U)
  {
    /* 星期公式：D = { [(23 x month)/9] + day + 4 + year + [(year-1)/4] - [(year-1)/100] + [(year-1)/400] } mod 7 */
    weekday = (((23U * nMonth) / 9U) + nDay + 4U + year + ((year - 1U) / 4U) - ((year - 1U) / 100U) + ((year - 1U) / 400U)) % 7U;
  }
  else
  {
    /* 星期公式：D = { [(23 x month)/9] + day + 4 + year + [year/4] - [year/100] + [year/400] - 2 } mod 7 */
    weekday = (((23U * nMonth) / 9U) + nDay + 4U + year + (year / 4U) - (year / 100U) + (year / 400U) - 2U) % 7U;
  }

  return (uint8_t)weekday;
}

/**
  * @}
  */

#endif /* HAL_RTC_MODULE_ENABLED */
/**
  * @}
  */

/**
  * @}
  */
