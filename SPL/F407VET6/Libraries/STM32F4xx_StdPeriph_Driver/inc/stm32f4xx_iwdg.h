/**
  ******************************************************************************
  * @file    stm32f4xx_iwdg.h
  * @author  MCD Application Team
  * @version V1.8.0
  * @date    04-November-2016
  * @brief   本文件包含独立看门狗（IWDG）固件库的所有函数原型与常量定义。
  *          STM32F407 的 IWDG 由内部低速时钟 LSI（标称 32kHz，非 F1 系列的 40kHz）驱动，
  *          超时公式：Tout = (4 * 2^PR * (Reload + 1)) / 32000（秒）。
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT 2016 STMicroelectronics</center></h2>
  *
  * 本文件受 MCD-ST Liberty SW License Agreement V2（“许可协议”）约束；
  * 除非符合许可协议条款，否则不得使用本文件。
  * 许可协议获取地址：
  *
  *        http://www.st.com/software_license_agreement_liberty_v2
  *
  * 除非适用法律要求或书面同意，本软件按“原样”分发，
  * 不附带任何明示或暗示的担保或条件。
  * 请参阅许可协议以了解具体的权限与限制条款。
  *
  ******************************************************************************
  */

/* 定义以下宏，以防止本头文件被递归包含 -------------------------------------*/
#ifndef __STM32F4xx_IWDG_H
#define __STM32F4xx_IWDG_H

#ifdef __cplusplus
 extern "C" {
#endif

/* 头文件包含 ----------------------------------------------------------------*/
#include "stm32f4xx.h"

/** @addtogroup STM32F4xx_StdPeriph_Driver STM32F4xx 标准外设驱动
  * @{
  */

/** @addtogroup IWDG IWDG 独立看门狗
  * @{
  */

/* 导出类型 ------------------------------------------------------------------*/
/* 导出常量 ------------------------------------------------------------------*/

/** @defgroup IWDG_Exported_Constants IWDG 导出常量
  * @{
  */

/** @defgroup IWDG_WriteAccess IWDG 寄存器写访问控制
  * @{
  */
/** @brief 允许写入 IWDG_PR 预分频器与 IWDG_RLR 重装载寄存器（解锁键 0x5555） */
#define IWDG_WriteAccess_Enable     ((uint16_t)0x5555)
/** @brief 禁止写入 IWDG_PR 与 IWDG_RLR 寄存器，恢复写保护 */
#define IWDG_WriteAccess_Disable    ((uint16_t)0x0000)
/** @brief 校验 IWDG 写访问控制参数是否合法 */
#define IS_IWDG_WRITE_ACCESS(ACCESS) (((ACCESS) == IWDG_WriteAccess_Enable) || \
                                      ((ACCESS) == IWDG_WriteAccess_Disable))
/**
  * @}
  */

/** @defgroup IWDG_prescaler IWDG 预分频系数（基于 32kHz LSI）
  * @{
  */
/** @brief LSI / 4（PR=0，计数周期约 0.125ms） */
#define IWDG_Prescaler_4            ((uint8_t)0x00)
/** @brief LSI / 8（PR=1，计数周期约 0.25ms） */
#define IWDG_Prescaler_8            ((uint8_t)0x01)
/** @brief LSI / 16（PR=2，计数周期约 0.5ms） */
#define IWDG_Prescaler_16           ((uint8_t)0x02)
/** @brief LSI / 32（PR=3，计数周期约 1ms） */
#define IWDG_Prescaler_32           ((uint8_t)0x03)
/** @brief LSI / 64（PR=4，计数周期约 2ms） */
#define IWDG_Prescaler_64           ((uint8_t)0x04)
/** @brief LSI / 128（PR=5，计数周期约 4ms） */
#define IWDG_Prescaler_128          ((uint8_t)0x05)
/** @brief LSI / 256（PR=6，计数周期约 8ms，最大超时约 32.768s） */
#define IWDG_Prescaler_256          ((uint8_t)0x06)
/** @brief 校验 IWDG 预分频系数参数是否合法 */
#define IS_IWDG_PRESCALER(PRESCALER) (((PRESCALER) == IWDG_Prescaler_4)  || \
                                      ((PRESCALER) == IWDG_Prescaler_8)  || \
                                      ((PRESCALER) == IWDG_Prescaler_16) || \
                                      ((PRESCALER) == IWDG_Prescaler_32) || \
                                      ((PRESCALER) == IWDG_Prescaler_64) || \
                                      ((PRESCALER) == IWDG_Prescaler_128)|| \
                                      ((PRESCALER) == IWDG_Prescaler_256))
/**
  * @}
  */

/** @defgroup IWDG_Flag IWDG 状态标志
  * @{
  */
/** @brief 预分频值更新标志（PVU）：置 1 表示 PR 寄存器正在向 LSI 时钟域同步更新 */
#define IWDG_FLAG_PVU               ((uint16_t)0x0001)
/** @brief 重装载值更新标志（RVU）：置 1 表示 RLR 寄存器正在向 LSI 时钟域同步更新 */
#define IWDG_FLAG_RVU               ((uint16_t)0x0002)
/** @brief 校验 IWDG 状态标志参数是否合法 */
#define IS_IWDG_FLAG(FLAG) (((FLAG) == IWDG_FLAG_PVU) || ((FLAG) == IWDG_FLAG_RVU))
/** @brief 校验 IWDG 12 位重装载值是否合法（0 ~ 0xFFF） */
#define IS_IWDG_RELOAD(RELOAD) ((RELOAD) <= 0xFFF)
/**
  * @}
  */

/**
  * @}
  */

/* 导出宏 --------------------------------------------------------------------*/
/* 导出函数 ------------------------------------------------------------------*/

/* 预分频器与计数器配置函数 ***************************************************/
/**
  * @brief  使能或禁止对 IWDG_PR 与 IWDG_RLR 寄存器的写访问权限
  * @param  IWDG_WriteAccess: 取值见 @ref IWDG_WriteAccess
  *         @arg IWDG_WriteAccess_Enable:  解锁写保护（0x5555）
  *         @arg IWDG_WriteAccess_Disable: 恢复写保护（0x0000）
  * @note   修改预分频或重装载值前必须先调用解锁；修改后 IWDG_ReloadCounter() 会自动重新锁保护。
  * @retval None
  */
void IWDG_WriteAccessCmd(uint16_t IWDG_WriteAccess);

/**
  * @brief  设置 IWDG 预分频系数
  * @param  IWDG_Prescaler: 取值见 @ref IWDG_prescaler（IWDG_Prescaler_4 ~ IWDG_Prescaler_256）
  * @note   F407 的 LSI 标称 32kHz，超时公式 Tout = (4 * 2^PR * (Reload + 1)) / 32000（秒）。
  * @retval None
  */
void IWDG_SetPrescaler(uint8_t IWDG_Prescaler);

/**
  * @brief  设置 IWDG 12 位重装载值
  * @param  Reload: 重装载值，范围 0x000 ~ 0xFFF
  * @note   调用前需确保已通过 IWDG_WriteAccessCmd(IWDG_WriteAccess_Enable) 解锁。
  * @retval None
  */
void IWDG_SetReload(uint16_t Reload);

/**
  * @brief  按照 IWDG_RLR 的值重载计数器（喂狗操作，向 KR 写入 0xAAAA）
  * @retval None
  */
void IWDG_ReloadCounter(void);

/* IWDG 使能函数 **************************************************************/
/**
  * @brief  启动 IWDG（向 KR 写入 0xCCCC）
  * @warning 一旦启动，除非发生系统复位，否则无法通过软件停止 IWDG。
  * @retval None
  */
void IWDG_Enable(void);

/* 状态标志管理函数 ***********************************************************/
/**
  * @brief  检查指定的 IWDG 标志位是否置位
  * @param  IWDG_FLAG: 待检查标志，取值见 @ref IWDG_Flag（IWDG_FLAG_PVU 或 IWDG_FLAG_RVU）
  * @retval FlagStatus: SET 表示正在更新，RESET 表示更新完成
  */
FlagStatus IWDG_GetFlagStatus(uint16_t IWDG_FLAG);

#ifdef __cplusplus
}
#endif

#endif /* __STM32F4xx_IWDG_H */

/**
  * @}
  */

/**
  * @}
  */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
