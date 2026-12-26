/**
  ******************************************************************************
  * @file    stm32f4xx_hal_pwr.h
  * @author  MCD Application Team
  * @brief   PWR（电源控制）HAL 模块头文件。
  * @note    STM32F407 关键电源配置要点：
  *          - 运行在最高主频 168 MHz 时，必须先调用 `__HAL_RCC_PWR_CLK_ENABLE()` 开启
  *            PWR 时钟，并配置 **Voltage Scale 1**（`PWR_REGULATOR_VOLTAGE_SCALE1`）。
  *          - F407 具备 Backup Regulator（备份稳压器），可用于掉电保持片上 4 KB 备份 SRAM
  *            （`BKPSRAM_BASE`）；通过 `stm32f4xx_hal_pwr_ex.h` 中的 `HAL_PWREx_EnableBkUpReg()` 使能。
  ******************************************************************************
  * @attention
  *
  * 版权所有 (c) 2017 STMicroelectronics。
  * 保留所有权利。
  *
  * 本软件根据可在该软件组件根目录的 LICENSE 文件中找到的条款进行许可。
  * 若未随附 LICENSE 文件，则按原样提供。
  ******************************************************************************
  */

/* 防止递归包含 -------------------------------------------------------------*/
#ifndef __STM32F4xx_HAL_PWR_H
#define __STM32F4xx_HAL_PWR_H

#ifdef __cplusplus
 extern "C" {
#endif

/* 头文件 --------------------------------------------------------------------*/
#include "stm32f4xx_hal_def.h"

/** @addtogroup STM32F4xx_HAL_Driver
  * @{
  */

/** @addtogroup PWR
  * @{
  */

/* 导出类型 ------------------------------------------------------------------*/

/** @defgroup PWR_Exported_Types PWR 导出类型
  * @{
  */

/**
  * @brief  PWR PVD（可编程电压检测器）配置结构体定义
  */
typedef struct
{
  uint32_t PVDLevel;   /*!< PVDLevel：指定 PVD 检测阈值等级。
                            取值范围：@ref PWR_PVD_detection_level */

  uint32_t Mode;      /*!< Mode：指定 PVD 对应的工作模式（普通/中断/事件及触发沿）。
                           取值范围：@ref PWR_PVD_Mode */
}PWR_PVDTypeDef;

/**
  * @}
  */

/* 导出常量 ------------------------------------------------------------------*/
/** @defgroup PWR_Exported_Constants PWR 导出常量
  * @{
  */

/** @defgroup PWR_WakeUp_Pins PWR 唤醒引脚
  * @{
  */
/** @brief 唤醒引脚 1（WKUP） */
#define PWR_WAKEUP_PIN1                 0x00000100U
/**
  * @}
  */

/** @defgroup PWR_PVD_detection_level PWR PVD 检测等级
  * @{
  */
#define PWR_PVDLEVEL_0                  PWR_CR_PLS_LEV0
#define PWR_PVDLEVEL_1                  PWR_CR_PLS_LEV1
#define PWR_PVDLEVEL_2                  PWR_CR_PLS_LEV2
#define PWR_PVDLEVEL_3                  PWR_CR_PLS_LEV3
#define PWR_PVDLEVEL_4                  PWR_CR_PLS_LEV4
#define PWR_PVDLEVEL_5                  PWR_CR_PLS_LEV5
#define PWR_PVDLEVEL_6                  PWR_CR_PLS_LEV6
/** @brief 外部模拟输入电压检测（内部与 VREFINT 比较） */
#define PWR_PVDLEVEL_7                  PWR_CR_PLS_LEV7
/**
  * @}
  */

/** @defgroup PWR_PVD_Mode PWR PVD 模式
  * @{
  */
/** @brief 基本模式（不开启 EXTI 中断或事件） */
#define PWR_PVD_MODE_NORMAL                 0x00000000U
/** @brief 外部中断模式：上升沿触发检测 */
#define PWR_PVD_MODE_IT_RISING              0x00010001U
/** @brief 外部中断模式：下降沿触发检测 */
#define PWR_PVD_MODE_IT_FALLING             0x00010002U
/** @brief 外部中断模式：上升/下降双边沿触发检测 */
#define PWR_PVD_MODE_IT_RISING_FALLING      0x00010003U
/** @brief 事件模式：上升沿触发检测 */
#define PWR_PVD_MODE_EVENT_RISING           0x00020001U
/** @brief 事件模式：下降沿触发检测 */
#define PWR_PVD_MODE_EVENT_FALLING          0x00020002U
/** @brief 事件模式：上升/下降双边沿触发检测 */
#define PWR_PVD_MODE_EVENT_RISING_FALLING   0x00020003U
/**
  * @}
  */


/** @defgroup PWR_Regulator_state_in_STOP_mode PWR SLEEP/STOP 模式下的稳压器状态
  * @{
  */
#define PWR_MAINREGULATOR_ON                        0x00000000U
#define PWR_LOWPOWERREGULATOR_ON                    PWR_CR_LPDS
/**
  * @}
  */

/** @defgroup PWR_SLEEP_mode_entry PWR SLEEP 模式进入方式
  * @{
  */
#define PWR_SLEEPENTRY_WFI              ((uint8_t)0x01)
#define PWR_SLEEPENTRY_WFE              ((uint8_t)0x02)
#define PWR_SLEEPENTRY_WFE_NO_EVT_CLEAR ((uint8_t)0x03)

/**
  * @}
  */

/** @defgroup PWR_STOP_mode_entry PWR STOP 模式进入方式
  * @{
  */
#define PWR_STOPENTRY_WFI               ((uint8_t)0x01)
#define PWR_STOPENTRY_WFE               ((uint8_t)0x02)
#define PWR_STOPENTRY_WFE_NO_EVT_CLEAR  ((uint8_t)0x03)
/**
  * @}
  */

/** @defgroup PWR_Flag PWR 状态标志位
  * @{
  */
/** @brief 唤醒标志位（WUF） */
#define PWR_FLAG_WU                     PWR_CSR_WUF
/** @brief 待机模式标志位（SBF） */
#define PWR_FLAG_SB                     PWR_CSR_SBF
/** @brief PVD 输出状态标志位（PVDO） */
#define PWR_FLAG_PVDO                   PWR_CSR_PVDO
/** @brief 备份稳压器就绪标志位（BRR，对应 F407 的 4 KB 备份 SRAM 稳压器） */
#define PWR_FLAG_BRR                    PWR_CSR_BRR
/** @brief 主稳压器电压缩放输出（Voltage Scale）就绪标志位（VOSRDY） */
#define PWR_FLAG_VOSRDY                 PWR_CSR_VOSRDY
/**
  * @}
  */

/**
  * @}
  */

/* 导出宏 --------------------------------------------------------------------*/
/** @defgroup PWR_Exported_Macro PWR 导出宏
  * @{
  */

/** @brief  检查指定 PWR 标志位是否置位。
  * @param  __FLAG__ 待检查的标志位，可取以下值之一：
  *            @arg PWR_FLAG_WU：唤醒标志，表示收到 WKUP 引脚或 RTC 闹钟（A/B）、
  *                  RTC 侵入事件、RTC 时间戳或 RTC 唤醒事件。若在 WKUP 引脚已为高电平时
  *                  使能 EWUP 位，也会检测到额外的唤醒事件。
  *            @arg PWR_FLAG_SB：待机标志，表示系统从 Standby 模式唤醒恢复。
  *            @arg PWR_FLAG_PVDO：PVD 输出标志，仅在调用 HAL_PWR_EnablePVD() 使能 PVD 后有效。
  *                  进入 Standby 模式时 PVD 会停止，因此复位或待机唤醒后该位为 0，直到 PVDE 置位。
  *            @arg PWR_FLAG_BRR：备份稳压器就绪标志（用于 F407 的 4 KB 备份 SRAM）。
  *                  系统从 Standby 唤醒、系统复位或上电复位时该位不会自动清零。
  *            @arg PWR_FLAG_VOSRDY：主稳压器电压缩放（Voltage Scale）输出选择就绪标志。
  * @retval __FLAG__ 的当前状态（TRUE 或 FALSE）。
  */
#define __HAL_PWR_GET_FLAG(__FLAG__) ((PWR->CSR & (__FLAG__)) == (__FLAG__))

/** @brief  清除 PWR 挂起标志位。
  * @param  __FLAG__ 待清除的标志位，可取以下值之一：
  *            @arg PWR_FLAG_WU：唤醒标志
  *            @arg PWR_FLAG_SB：待机标志
  */
#define __HAL_PWR_CLEAR_FLAG(__FLAG__) (PWR->CR |=  (__FLAG__) << 2U)

/**
  * @brief 使能 PVD 对应的 EXTI 线 16 中断。
  * @retval 无
  */
#define __HAL_PWR_PVD_EXTI_ENABLE_IT()   (EXTI->IMR |= (PWR_EXTI_LINE_PVD))

/**
  * @brief 禁用 PVD 对应的 EXTI 线 16 中断。
  * @retval 无
  */
#define __HAL_PWR_PVD_EXTI_DISABLE_IT()  (EXTI->IMR &= ~(PWR_EXTI_LINE_PVD))

/**
  * @brief 使能 PVD 对应的 EXTI 线 16 事件。
  * @retval 无
  */
#define __HAL_PWR_PVD_EXTI_ENABLE_EVENT()   (EXTI->EMR |= (PWR_EXTI_LINE_PVD))

/**
  * @brief 禁用 PVD 对应的 EXTI 线 16 事件。
  * @retval 无
  */
#define __HAL_PWR_PVD_EXTI_DISABLE_EVENT()  (EXTI->EMR &= ~(PWR_EXTI_LINE_PVD))

/**
  * @brief 使能 PVD 外部中断上升沿触发。
  * @retval 无
  */
#define __HAL_PWR_PVD_EXTI_ENABLE_RISING_EDGE()   SET_BIT(EXTI->RTSR, PWR_EXTI_LINE_PVD)

/**
  * @brief 禁用 PVD 外部中断上升沿触发。
  * @retval 无
  */
#define __HAL_PWR_PVD_EXTI_DISABLE_RISING_EDGE()  CLEAR_BIT(EXTI->RTSR, PWR_EXTI_LINE_PVD)

/**
  * @brief 使能 PVD 外部中断下降沿触发。
  * @retval 无
  */
#define __HAL_PWR_PVD_EXTI_ENABLE_FALLING_EDGE()   SET_BIT(EXTI->FTSR, PWR_EXTI_LINE_PVD)


/**
  * @brief 禁用 PVD 外部中断下降沿触发。
  * @retval 无
  */
#define __HAL_PWR_PVD_EXTI_DISABLE_FALLING_EDGE()  CLEAR_BIT(EXTI->FTSR, PWR_EXTI_LINE_PVD)


/**
  * @brief  PVD EXTI 线配置：同时使能上升沿与下降沿触发。
  * @retval 无
  */
#define __HAL_PWR_PVD_EXTI_ENABLE_RISING_FALLING_EDGE()   do{__HAL_PWR_PVD_EXTI_ENABLE_RISING_EDGE();\
                                                             __HAL_PWR_PVD_EXTI_ENABLE_FALLING_EDGE();\
                                                            }while(0U)

/**
  * @brief 禁用 PVD 外部中断上升沿与下降沿触发。
  * @retval 无
  */
#define __HAL_PWR_PVD_EXTI_DISABLE_RISING_FALLING_EDGE()  do{__HAL_PWR_PVD_EXTI_DISABLE_RISING_EDGE();\
                                                             __HAL_PWR_PVD_EXTI_DISABLE_FALLING_EDGE();\
                                                            }while(0U)

/**
  * @brief 检查指定 PVD EXTI 中断挂起标志是否置位。
  * @retval EXTI PVD 线挂起状态。
  */
#define __HAL_PWR_PVD_EXTI_GET_FLAG()  (EXTI->PR & (PWR_EXTI_LINE_PVD))

/**
  * @brief 清除 PVD EXTI 中断挂起标志。
  * @retval 无
  */
#define __HAL_PWR_PVD_EXTI_CLEAR_FLAG()  (EXTI->PR = (PWR_EXTI_LINE_PVD))

/**
  * @brief  在 PVD EXTI 线上产生一次软件中断。
  * @retval 无
  */
#define __HAL_PWR_PVD_EXTI_GENERATE_SWIT() (EXTI->SWIER |= (PWR_EXTI_LINE_PVD))

/**
  * @}
  */

/* 包含 PWR HAL 扩展模块头文件 */
#include "stm32f4xx_hal_pwr_ex.h"

/* 导出函数 ------------------------------------------------------------------*/
/** @addtogroup PWR_Exported_Functions PWR 导出函数
  * @{
  */

/** @addtogroup PWR_Exported_Functions_Group1 初始化与反初始化函数
  * @{
  */
/* 初始化与反初始化函数 *******************************************************/
void HAL_PWR_DeInit(void);
void HAL_PWR_EnableBkUpAccess(void);
void HAL_PWR_DisableBkUpAccess(void);
/**
  * @}
  */

/** @addtogroup PWR_Exported_Functions_Group2 外设控制函数
  * @{
  */
/* 外设控制函数 ***************************************************************/
/* PVD 配置 */
void HAL_PWR_ConfigPVD(PWR_PVDTypeDef *sConfigPVD);
void HAL_PWR_EnablePVD(void);
void HAL_PWR_DisablePVD(void);

/* 唤醒引脚配置 */
void HAL_PWR_EnableWakeUpPin(uint32_t WakeUpPinx);
void HAL_PWR_DisableWakeUpPin(uint32_t WakeUpPinx);

/* 低功耗模式进入 */
void HAL_PWR_EnterSTOPMode(uint32_t Regulator, uint8_t STOPEntry);
void HAL_PWR_EnterSLEEPMode(uint32_t Regulator, uint8_t SLEEPEntry);
void HAL_PWR_EnterSTANDBYMode(void);

/* PWR PVD 中断处理与回调 */
void HAL_PWR_PVD_IRQHandler(void);
void HAL_PWR_PVDCallback(void);

/* Cortex 系统控制函数 ********************************************************/
void HAL_PWR_EnableSleepOnExit(void);
void HAL_PWR_DisableSleepOnExit(void);
void HAL_PWR_EnableSEVOnPend(void);
void HAL_PWR_DisableSEVOnPend(void);
/**
  * @}
  */

/**
  * @}
  */

/* 私有类型 ------------------------------------------------------------------*/
/* 私有变量 ------------------------------------------------------------------*/
/* 私有常量 ------------------------------------------------------------------*/
/** @defgroup PWR_Private_Constants PWR 私有常量
  * @{
  */

/** @defgroup PWR_PVD_EXTI_Line PWR PVD EXTI 线
  * @{
  */
/** @brief 连接到 PVD 的外部中断线 16 */
#define PWR_EXTI_LINE_PVD  ((uint32_t)EXTI_IMR_MR16)
/**
  * @}
  */

/** @defgroup PWR_register_alias_address PWR 寄存器位带别名地址
  * @{
  */
/* ------------- PWR 寄存器在位带别名区的偏移地址 ----------------------------*/
#define PWR_OFFSET               (PWR_BASE - PERIPH_BASE)
#define PWR_CR_OFFSET            0x00U
#define PWR_CSR_OFFSET           0x04U
#define PWR_CR_OFFSET_BB         (PWR_OFFSET + PWR_CR_OFFSET)
#define PWR_CSR_OFFSET_BB        (PWR_OFFSET + PWR_CSR_OFFSET)
/**
  * @}
  */

/** @defgroup PWR_CR_register_alias PWR CR 寄存器位带别名地址
  * @{
  */
/* --- CR 寄存器 ---*/
/* DBP 位的别名地址 */
#define DBP_BIT_NUMBER   PWR_CR_DBP_Pos
#define CR_DBP_BB        (uint32_t)(PERIPH_BB_BASE + (PWR_CR_OFFSET_BB * 32U) + (DBP_BIT_NUMBER * 4U))

/* PVDE 位的别名地址 */
#define PVDE_BIT_NUMBER  PWR_CR_PVDE_Pos
#define CR_PVDE_BB       (uint32_t)(PERIPH_BB_BASE + (PWR_CR_OFFSET_BB * 32U) + (PVDE_BIT_NUMBER * 4U))

/* VOS 位的别名地址 */
#define VOS_BIT_NUMBER  PWR_CR_VOS_Pos
#define CR_VOS_BB      (uint32_t)(PERIPH_BB_BASE + (PWR_CR_OFFSET_BB * 32U) + (VOS_BIT_NUMBER * 4U))
/**
  * @}
  */

/** @defgroup PWR_CSR_register_alias PWR CSR 寄存器位带别名地址
  * @{
  */
/* --- CSR 寄存器 ---*/
/* EWUP 位的别名地址 */
#define EWUP_BIT_NUMBER  PWR_CSR_EWUP_Pos
#define CSR_EWUP_BB      (PERIPH_BB_BASE + (PWR_CSR_OFFSET_BB * 32U) + (EWUP_BIT_NUMBER * 4U))
/**
  * @}
  */

/**
  * @}
  */
/* 私有宏 --------------------------------------------------------------------*/
/** @defgroup PWR_Private_Macros PWR 私有宏
  * @{
  */

/** @defgroup PWR_IS_PWR_Definitions PWR 输入参数断言检查私有宏
  * @{
  */
#define IS_PWR_PVD_LEVEL(LEVEL) (((LEVEL) == PWR_PVDLEVEL_0) || ((LEVEL) == PWR_PVDLEVEL_1)|| \
                                 ((LEVEL) == PWR_PVDLEVEL_2) || ((LEVEL) == PWR_PVDLEVEL_3)|| \
                                 ((LEVEL) == PWR_PVDLEVEL_4) || ((LEVEL) == PWR_PVDLEVEL_5)|| \
                                 ((LEVEL) == PWR_PVDLEVEL_6) || ((LEVEL) == PWR_PVDLEVEL_7))
#define IS_PWR_PVD_MODE(MODE) (((MODE) == PWR_PVD_MODE_IT_RISING)|| ((MODE) == PWR_PVD_MODE_IT_FALLING) || \
                              ((MODE) == PWR_PVD_MODE_IT_RISING_FALLING) || ((MODE) == PWR_PVD_MODE_EVENT_RISING) || \
                              ((MODE) == PWR_PVD_MODE_EVENT_FALLING) || ((MODE) == PWR_PVD_MODE_EVENT_RISING_FALLING) || \
                              ((MODE) == PWR_PVD_MODE_NORMAL))
#define IS_PWR_REGULATOR(REGULATOR) (((REGULATOR) == PWR_MAINREGULATOR_ON) || \
                                     ((REGULATOR) == PWR_LOWPOWERREGULATOR_ON))

#define IS_PWR_SLEEP_ENTRY(ENTRY) (((ENTRY) == PWR_SLEEPENTRY_WFI) || \
                                   ((ENTRY) == PWR_SLEEPENTRY_WFE) || \
                                   ((ENTRY) == PWR_SLEEPENTRY_WFE_NO_EVT_CLEAR))

#define IS_PWR_STOP_ENTRY(ENTRY) (((ENTRY) == PWR_STOPENTRY_WFI) || \
                                  ((ENTRY) == PWR_STOPENTRY_WFE) || \
                                  ((ENTRY) == PWR_STOPENTRY_WFE_NO_EVT_CLEAR))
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


#endif /* __STM32F4xx_HAL_PWR_H */
