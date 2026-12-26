/**
  ******************************************************************************
  * @file    stm32f1xx_hal_rtc_ex.h
  * @author  MCD Application Team
  * @brief   RTC HAL 扩展模块头文件（侵入检测、秒中断、备份寄存器 BKP、平滑校准）。
  * @note    【备份域访问前提】
  *          在读写 BKP 备份寄存器、配置侵入检测或 RTC 校准前，必须先开启 PWR 与 BKP 时钟
  *          （__HAL_RCC_PWR_CLK_ENABLE()、__HAL_RCC_BKP_CLK_ENABLE()），
  *          并调用 HAL_PWR_EnableBkUpAccess() 解锁备份域写保护；
  *          且在主电源 VDD 断电后，F103 仅靠 VBAT 维持 32 位秒计数器与 BKP 寄存器内容，
  *          如需掉电不丢日期，请将 DateToUpdate 自行保存到 BKP 寄存器中。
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

/* 防止头文件被重复包含 ------------------------------------------------------*/
#ifndef __STM32F1xx_HAL_RTC_EX_H
#define __STM32F1xx_HAL_RTC_EX_H

#ifdef __cplusplus
extern "C" {
#endif

/* 包含头文件 ----------------------------------------------------------------*/
#include "stm32f1xx_hal_def.h"

/** @addtogroup STM32F1xx_HAL_Driver
  * @{
  */

/** @addtogroup RTCEx
  * @{
  */

/** @addtogroup RTCEx_Private_Macros
  * @{
  */

/** @defgroup RTCEx_Alias_For_Legacy 兼容旧版本的宏别名
  * @{
  */
/** @brief 兼容旧版本命名的侵入检测/时间戳中断处理函数别名 */
#define HAL_RTCEx_TamperTimeStampIRQHandler HAL_RTCEx_TamperIRQHandler

/**
  * @}
  */

/** @defgroup RTCEx_IS_RTC_Definitions 参数合法性校验私有宏
  * @{
  */
/** @brief 校验侵入检测引脚编号是否合法（F103 仅支持 RTC_TAMPER_1） */
#define IS_RTC_TAMPER(__TAMPER__) ((__TAMPER__) == RTC_TAMPER_1)

/** @brief 校验侵入检测触发电平配置是否合法 */
#define IS_RTC_TAMPER_TRIGGER(__TRIGGER__)  (((__TRIGGER__) == RTC_TAMPERTRIGGER_LOWLEVEL) || \
                                             ((__TRIGGER__) == RTC_TAMPERTRIGGER_HIGHLEVEL))

#if RTC_BKP_NUMBER > 10U
/** @brief 校验备份寄存器编号是否合法（大容量型号支持 DR1~DR10 及 DR11~DR42） */
#define IS_RTC_BKP(BKP)                   (((BKP) <= (uint32_t)RTC_BKP_DR10) || (((BKP) >= (uint32_t)RTC_BKP_DR11) && ((BKP) <= (uint32_t)RTC_BKP_DR42)))
#else
/** @brief 校验备份寄存器编号是否合法（中/小容量型号支持 DR1~DR10） */
#define IS_RTC_BKP(BKP)                   ((BKP) <= (uint32_t)RTC_BKP_NUMBER)
#endif
/** @brief 校验平滑校准值是否合法（0x00~0x7F，7 位有效位） */
#define IS_RTC_SMOOTH_CALIB_MINUS(__VALUE__) ((__VALUE__) <= 0x0000007FU)

/**
  * @}
  */

/**
  * @}
  */

/* 导出类型定义 --------------------------------------------------------------*/
/** @defgroup RTCEx_Exported_Types RTCEx 导出类型
  * @{
  */
/**
  * @brief  RTC 侵入检测配置结构体定义
  */
typedef struct
{
  uint32_t Tamper;                      /*!< 指定待使能的侵入检测引脚（对应 PC13）。
                                             取值范围：@ref RTCEx_Tamper_Pins_Definitions */

  uint32_t Trigger;                     /*!< 指定侵入检测触发电平。
                                             取值范围：@ref RTCEx_Tamper_Trigger_Definitions
                                             @warning 仅当 BKP_RTCCR 的 ASOE 与 CCO 位均为 0（即 OutPut 设为 RTC_OUTPUTSOURCE_NONE）时才允许开启侵入检测 */

} RTC_TamperTypeDef;

/**
  * @}
  */

/* 导出常量 ------------------------------------------------------------------*/
/** @defgroup RTCEx_Exported_Constants RTCEx 导出常量
  * @{
  */

/** @defgroup RTCEx_Tamper_Pins_Definitions 侵入检测引脚定义
  * @{
  */
/** @brief 选择侵入检测引脚 1（映射至 PC13，主要用于兼容其他系列命名） */
#define RTC_TAMPER_1                        BKP_CR_TPE

/**
  * @}
  */

/** @defgroup RTCEx_Tamper_Trigger_Definitions 侵入检测触发电平定义
  * @{
  */
/** @brief 置位 BKP_CR_TPAL：侵入检测低电平触发（触发后若 TPE 已置位将清零全部数据备份寄存器；注：ST 原注释此处与宏名表述相反，推测/待验证以手册 RM0008 为准） */
#define RTC_TAMPERTRIGGER_LOWLEVEL          BKP_CR_TPAL
/** @brief 清零 BKP_CR_TPAL：侵入检测高电平触发（触发后若 TPE 已置位将清零全部数据备份寄存器；注：ST 原注释此处与宏名表述相反，推测/待验证以手册 RM0008 为准） */
#define RTC_TAMPERTRIGGER_HIGHLEVEL         0x00000000U

/**
  * @}
  */

/** @defgroup RTCEx_Backup_Registers_Definitions 备份寄存器定义
  * @brief    每个备份数据寄存器实际仅低 16 位有效（BKP_DR1_D 掩码）。
  *           中容量（如 F103C8T6）共 10 个（DR1~DR10）；大容量（如 F103VET6）共 42 个（DR1~DR42）。
  * @{
  */
#if RTC_BKP_NUMBER > 0U
/** @brief 备份数据寄存器 1（16 位有效） */
#define RTC_BKP_DR1                         0x00000001U
/** @brief 备份数据寄存器 2（16 位有效） */
#define RTC_BKP_DR2                         0x00000002U
/** @brief 备份数据寄存器 3（16 位有效） */
#define RTC_BKP_DR3                         0x00000003U
/** @brief 备份数据寄存器 4（16 位有效） */
#define RTC_BKP_DR4                         0x00000004U
/** @brief 备份数据寄存器 5（16 位有效） */
#define RTC_BKP_DR5                         0x00000005U
/** @brief 备份数据寄存器 6（16 位有效） */
#define RTC_BKP_DR6                         0x00000006U
/** @brief 备份数据寄存器 7（16 位有效） */
#define RTC_BKP_DR7                         0x00000007U
/** @brief 备份数据寄存器 8（16 位有效） */
#define RTC_BKP_DR8                         0x00000008U
/** @brief 备份数据寄存器 9（16 位有效） */
#define RTC_BKP_DR9                         0x00000009U
/** @brief 备份数据寄存器 10（16 位有效） */
#define RTC_BKP_DR10                        0x0000000AU
#endif /* RTC_BKP_NUMBER > 0 */

#if RTC_BKP_NUMBER > 10U
/** @brief 备份数据寄存器 11（16 位有效，大容量型号专用） */
#define RTC_BKP_DR11                        0x00000010U
/** @brief 备份数据寄存器 12（16 位有效，大容量型号专用） */
#define RTC_BKP_DR12                        0x00000011U
/** @brief 备份数据寄存器 13（16 位有效，大容量型号专用） */
#define RTC_BKP_DR13                        0x00000012U
/** @brief 备份数据寄存器 14（16 位有效，大容量型号专用） */
#define RTC_BKP_DR14                        0x00000013U
/** @brief 备份数据寄存器 15（16 位有效，大容量型号专用） */
#define RTC_BKP_DR15                        0x00000014U
/** @brief 备份数据寄存器 16（16 位有效，大容量型号专用） */
#define RTC_BKP_DR16                        0x00000015U
/** @brief 备份数据寄存器 17（16 位有效，大容量型号专用） */
#define RTC_BKP_DR17                        0x00000016U
/** @brief 备份数据寄存器 18（16 位有效，大容量型号专用） */
#define RTC_BKP_DR18                        0x00000017U
/** @brief 备份数据寄存器 19（16 位有效，大容量型号专用） */
#define RTC_BKP_DR19                        0x00000018U
/** @brief 备份数据寄存器 20（16 位有效，大容量型号专用） */
#define RTC_BKP_DR20                        0x00000019U
/** @brief 备份数据寄存器 21（16 位有效，大容量型号专用） */
#define RTC_BKP_DR21                        0x0000001AU
/** @brief 备份数据寄存器 22（16 位有效，大容量型号专用） */
#define RTC_BKP_DR22                        0x0000001BU
/** @brief 备份数据寄存器 23（16 位有效，大容量型号专用） */
#define RTC_BKP_DR23                        0x0000001CU
/** @brief 备份数据寄存器 24（16 位有效，大容量型号专用） */
#define RTC_BKP_DR24                        0x0000001DU
/** @brief 备份数据寄存器 25（16 位有效，大容量型号专用） */
#define RTC_BKP_DR25                        0x0000001EU
/** @brief 备份数据寄存器 26（16 位有效，大容量型号专用） */
#define RTC_BKP_DR26                        0x0000001FU
/** @brief 备份数据寄存器 27（16 位有效，大容量型号专用） */
#define RTC_BKP_DR27                        0x00000020U
/** @brief 备份数据寄存器 28（16 位有效，大容量型号专用） */
#define RTC_BKP_DR28                        0x00000021U
/** @brief 备份数据寄存器 29（16 位有效，大容量型号专用） */
#define RTC_BKP_DR29                        0x00000022U
/** @brief 备份数据寄存器 30（16 位有效，大容量型号专用） */
#define RTC_BKP_DR30                        0x00000023U
/** @brief 备份数据寄存器 31（16 位有效，大容量型号专用） */
#define RTC_BKP_DR31                        0x00000024U
/** @brief 备份数据寄存器 32（16 位有效，大容量型号专用） */
#define RTC_BKP_DR32                        0x00000025U
/** @brief 备份数据寄存器 33（16 位有效，大容量型号专用） */
#define RTC_BKP_DR33                        0x00000026U
/** @brief 备份数据寄存器 34（16 位有效，大容量型号专用） */
#define RTC_BKP_DR34                        0x00000027U
/** @brief 备份数据寄存器 35（16 位有效，大容量型号专用） */
#define RTC_BKP_DR35                        0x00000028U
/** @brief 备份数据寄存器 36（16 位有效，大容量型号专用） */
#define RTC_BKP_DR36                        0x00000029U
/** @brief 备份数据寄存器 37（16 位有效，大容量型号专用） */
#define RTC_BKP_DR37                        0x0000002AU
/** @brief 备份数据寄存器 38（16 位有效，大容量型号专用） */
#define RTC_BKP_DR38                        0x0000002BU
/** @brief 备份数据寄存器 39（16 位有效，大容量型号专用） */
#define RTC_BKP_DR39                        0x0000002CU
/** @brief 备份数据寄存器 40（16 位有效，大容量型号专用） */
#define RTC_BKP_DR40                        0x0000002DU
/** @brief 备份数据寄存器 41（16 位有效，大容量型号专用） */
#define RTC_BKP_DR41                        0x0000002EU
/** @brief 备份数据寄存器 42（16 位有效，大容量型号专用） */
#define RTC_BKP_DR42                        0x0000002FU
#endif /* RTC_BKP_NUMBER > 10 */

/**
  * @}
  */

/**
  * @}
  */

/* 导出宏 --------------------------------------------------------------------*/
/** @defgroup RTCEx_Exported_Macros RTCEx 导出宏
  * @{
  */

/**
  * @brief  使能指定的 RTC 侵入检测中断。
  * @param  __HANDLE__: RTC 句柄指针。
  * @param  __INTERRUPT__: 待使能的侵入检测中断源，可取下列值的任意组合：
  *            @arg RTC_IT_TAMP1: 侵入检测 1 中断
  * @retval 无
  */
#define __HAL_RTC_TAMPER_ENABLE_IT(__HANDLE__, __INTERRUPT__) SET_BIT(BKP->CSR, (__INTERRUPT__))

/**
  * @brief  禁用指定的 RTC 侵入检测中断。
  * @param  __HANDLE__: RTC 句柄指针。
  * @param  __INTERRUPT__: 待禁用的侵入检测中断源，可取下列值的任意组合：
  *            @arg RTC_IT_TAMP1: 侵入检测 1 中断
  * @retval 无
  */
#define __HAL_RTC_TAMPER_DISABLE_IT(__HANDLE__, __INTERRUPT__)  CLEAR_BIT(BKP->CSR, (__INTERRUPT__))

/**
  * @brief  检查指定的 RTC 侵入检测中断是否已使能。
  * @param  __HANDLE__: RTC 句柄指针。
  * @param  __INTERRUPT__: 待检查的侵入检测中断源，可取：
  *            @arg RTC_IT_TAMP1
  * @retval 中断使能状态（SET 或 RESET）
  */
#define __HAL_RTC_TAMPER_GET_IT_SOURCE(__HANDLE__, __INTERRUPT__)    ((((BKP->CSR) & ((__INTERRUPT__))) != RESET)? SET : RESET)

/**
  * @brief  获取指定的 RTC 侵入检测标志位状态。
  * @param  __HANDLE__: RTC 句柄指针。
  * @param  __FLAG__: 待查询的侵入检测标志位，可取：
  *            @arg RTC_FLAG_TAMP1F
  * @retval 标志位状态（SET 或 RESET）
  */
#define __HAL_RTC_TAMPER_GET_FLAG(__HANDLE__, __FLAG__)       ((((BKP->CSR) & (__FLAG__)) != RESET)? SET : RESET)

/**
  * @brief  获取指定的 RTC 侵入检测中断事件标志状态（检查 BKP_CSR_TEF）。
  * @param  __HANDLE__: RTC 句柄指针。
  * @param  __INTERRUPT__: 待检查的侵入检测中断源，可取：
  *            @arg RTC_IT_TAMP1
  * @retval 中断标志状态（SET 或 RESET）
  */
#define __HAL_RTC_TAMPER_GET_IT(__HANDLE__, __INTERRUPT__)       ((((BKP->CSR) & (BKP_CSR_TEF)) != RESET)? SET : RESET)

/**
  * @brief  清除 RTC 侵入检测事件标志与中断挂起位。
  * @param  __HANDLE__: RTC 句柄指针。
  * @param  __FLAG__: 待清除的侵入检测标志位，可取：
  *            @arg RTC_FLAG_TAMP1F
  * @retval 无
  */
#define __HAL_RTC_TAMPER_CLEAR_FLAG(__HANDLE__, __FLAG__)     SET_BIT(BKP->CSR, BKP_CSR_CTE | BKP_CSR_CTI)

/**
  * @brief  使能指定的 RTC 秒中断。
  * @param  __HANDLE__: RTC 句柄指针。
  * @param  __INTERRUPT__: 待使能的秒中断源，可取下列值的任意组合：
  *            @arg RTC_IT_SEC: 秒中断
  * @retval 无
  */
#define __HAL_RTC_SECOND_ENABLE_IT(__HANDLE__, __INTERRUPT__)  SET_BIT((__HANDLE__)->Instance->CRH, (__INTERRUPT__))

/**
  * @brief  禁用指定的 RTC 秒中断。
  * @param  __HANDLE__: RTC 句柄指针。
  * @param  __INTERRUPT__: 待禁用的秒中断源，可取下列值的任意组合：
  *            @arg RTC_IT_SEC: 秒中断
  * @retval 无
  */
#define __HAL_RTC_SECOND_DISABLE_IT(__HANDLE__, __INTERRUPT__) CLEAR_BIT((__HANDLE__)->Instance->CRH, (__INTERRUPT__))

/**
  * @brief  检查指定的 RTC 秒中断是否已使能。
  * @param  __HANDLE__: RTC 句柄指针。
  * @param  __INTERRUPT__: 待检查的秒中断源，可取：
  *            @arg RTC_IT_SEC: 秒中断
  * @retval 中断使能状态（SET 或 RESET）
  */
#define __HAL_RTC_SECOND_GET_IT_SOURCE(__HANDLE__, __INTERRUPT__)      ((((((__HANDLE__)->Instance->CRH)& ((__INTERRUPT__)))) != RESET)? SET : RESET)

/**
  * @brief  获取指定的 RTC 秒标志位状态。
  * @param  __HANDLE__: RTC 句柄指针。
  * @param  __FLAG__: 待查询的秒标志位，可取：
  *            @arg RTC_FLAG_SEC
  * @retval 标志位状态（SET 或 RESET）
  */
#define __HAL_RTC_SECOND_GET_FLAG(__HANDLE__, __FLAG__)        (((((__HANDLE__)->Instance->CRL) & (__FLAG__)) != RESET)? SET : RESET)

/**
  * @brief  清除 RTC 秒挂起标志位。
  * @param  __HANDLE__: RTC 句柄指针。
  * @param  __FLAG__: 待清除的秒标志位，可取：
  *            @arg RTC_FLAG_SEC
  * @retval 无
  */
#define __HAL_RTC_SECOND_CLEAR_FLAG(__HANDLE__, __FLAG__)      ((__HANDLE__)->Instance->CRL) &= ~(__FLAG__)

/**
  * @brief  使能指定的 RTC 计数器溢出中断。
  * @param  __HANDLE__: RTC 句柄指针。
  * @param  __INTERRUPT__: 待使能的溢出中断源，可取下列值的任意组合：
  *            @arg RTC_IT_OW: 溢出中断
  * @retval 无
  */
#define __HAL_RTC_OVERFLOW_ENABLE_IT(__HANDLE__, __INTERRUPT__)  SET_BIT((__HANDLE__)->Instance->CRH, (__INTERRUPT__))

/**
  * @brief  禁用指定的 RTC 计数器溢出中断。
  * @param  __HANDLE__: RTC 句柄指针。
  * @param  __INTERRUPT__: 待禁用的溢出中断源，可取下列值的任意组合：
  *            @arg RTC_IT_OW: 溢出中断
  * @retval 无
  */
#define __HAL_RTC_OVERFLOW_DISABLE_IT(__HANDLE__, __INTERRUPT__) CLEAR_BIT((__HANDLE__)->Instance->CRH, (__INTERRUPT__))

/**
  * @brief  检查指定的 RTC 溢出中断是否已使能。
  * @param  __HANDLE__: RTC 句柄指针。
  * @param  __INTERRUPT__: 待检查的溢出中断源，可取：
  *            @arg RTC_IT_OW: 溢出中断
  * @retval 中断使能状态（SET 或 RESET）
  */
#define __HAL_RTC_OVERFLOW_GET_IT_SOURCE(__HANDLE__, __INTERRUPT__)    ((((((__HANDLE__)->Instance->CRH)& ((__INTERRUPT__))) ) != RESET)? SET : RESET)

/**
  * @brief  获取指定的 RTC 溢出标志位状态。
  * @param  __HANDLE__: RTC 句柄指针。
  * @param  __FLAG__: 待查询的溢出标志位，可取：
  *            @arg RTC_FLAG_OW
  * @retval 标志位状态（SET 或 RESET）
  */
#define __HAL_RTC_OVERFLOW_GET_FLAG(__HANDLE__, __FLAG__)        (((((__HANDLE__)->Instance->CRL) & (__FLAG__)) != RESET)? SET : RESET)

/**
  * @brief  清除 RTC 溢出挂起标志位。
  * @note   此处 ST 原厂实现使用直接赋值 = ~(__FLAG__) 而非 &=，调用时需留意其可能同时影响 CRL 中其他可清零位。
  * @param  __HANDLE__: RTC 句柄指针。
  * @param  __FLAG__: 待清除的溢出标志位，可取：
  *            @arg RTC_FLAG_OW
  * @retval 无
  */
#define __HAL_RTC_OVERFLOW_CLEAR_FLAG(__HANDLE__, __FLAG__)      ((__HANDLE__)->Instance->CRL) = ~(__FLAG__)

/**
  * @}
  */

/* 导出函数声明 --------------------------------------------------------------*/
/** @addtogroup RTCEx_Exported_Functions
  * @{
  */

/* RTC 侵入检测功能函数 ******************************************************/
/** @addtogroup RTCEx_Exported_Functions_Group1
  * @{
  */
HAL_StatusTypeDef HAL_RTCEx_SetTamper(RTC_HandleTypeDef *hrtc, RTC_TamperTypeDef *sTamper);
HAL_StatusTypeDef HAL_RTCEx_SetTamper_IT(RTC_HandleTypeDef *hrtc, RTC_TamperTypeDef *sTamper);
HAL_StatusTypeDef HAL_RTCEx_DeactivateTamper(RTC_HandleTypeDef *hrtc, uint32_t Tamper);
void              HAL_RTCEx_TamperIRQHandler(RTC_HandleTypeDef *hrtc);
void              HAL_RTCEx_Tamper1EventCallback(RTC_HandleTypeDef *hrtc);
HAL_StatusTypeDef HAL_RTCEx_PollForTamper1Event(RTC_HandleTypeDef *hrtc, uint32_t Timeout);

/**
  * @}
  */

/* RTC 秒中断功能函数 ********************************************************/
/** @addtogroup RTCEx_Exported_Functions_Group2
  * @{
  */
HAL_StatusTypeDef HAL_RTCEx_SetSecond_IT(RTC_HandleTypeDef *hrtc);
HAL_StatusTypeDef HAL_RTCEx_DeactivateSecond(RTC_HandleTypeDef *hrtc);
void              HAL_RTCEx_RTCIRQHandler(RTC_HandleTypeDef *hrtc);
void              HAL_RTCEx_RTCEventCallback(RTC_HandleTypeDef *hrtc);
void              HAL_RTCEx_RTCEventErrorCallback(RTC_HandleTypeDef *hrtc);

/**
  * @}
  */

/* 扩展控制函数（备份寄存器与平滑校准） **************************************/
/** @addtogroup RTCEx_Exported_Functions_Group3
  * @{
  */
void              HAL_RTCEx_BKUPWrite(RTC_HandleTypeDef *hrtc, uint32_t BackupRegister, uint32_t Data);
uint32_t          HAL_RTCEx_BKUPRead(RTC_HandleTypeDef *hrtc, uint32_t BackupRegister);

HAL_StatusTypeDef HAL_RTCEx_SetSmoothCalib(RTC_HandleTypeDef *hrtc, uint32_t SmoothCalibPeriod, uint32_t SmoothCalibPlusPulses, uint32_t SmouthCalibMinusPulsesValue);
/**
  * @}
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

#endif /* __STM32F1xx_HAL_RTC_EX_H */
