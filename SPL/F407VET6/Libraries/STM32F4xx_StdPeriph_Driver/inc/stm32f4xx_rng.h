/**
  ******************************************************************************
  * @file    stm32f4xx_rng.h
  * @author  MCD Application Team
  * @version V1.8.0
  * @date    04-November-2016
  * @brief   本文件包含硬件真随机数发生器（RNG）固件库的所有函数原型与常量定义。
  *          RNG 依赖 PLL48CLK（48MHz）时钟，使用前需确保时钟配置正确，
  *          并及时检查/处理时钟错误（CECS/CEI）与种子错误（SECS/SEI）标志。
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
#ifndef __STM32F4xx_RNG_H
#define __STM32F4xx_RNG_H

#ifdef __cplusplus
 extern "C" {
#endif

/* 头文件包含 ----------------------------------------------------------------*/
#include "stm32f4xx.h"

/** @addtogroup STM32F4xx_StdPeriph_Driver STM32F4xx 标准外设驱动
  * @{
  */

/** @addtogroup RNG RNG 真随机数发生器
  * @{
  */
#if defined(STM32F40_41xxx) || defined(STM32F427_437xx) || defined(STM32F410xx) || defined(STM32F412xG) || defined(STM32F413_423xx) || defined(STM32F429_439xx) || defined(STM32F469_479xx)
/* 导出类型 ------------------------------------------------------------------*/
/* 导出常量 ------------------------------------------------------------------*/

/** @defgroup RNG_Exported_Constants RNG 导出常量
  * @{
  */

/** @defgroup RNG_flags_definition RNG 状态标志定义
  * @{
  */
/** @brief 数据就绪标志：RNG_DR 中存在有效的 32 位真随机数 */
#define RNG_FLAG_DRDY               ((uint8_t)0x0001) /*!< 数据就绪标志（Data ready） */
/** @brief 时钟错误当前状态标志：检测到 RNG_CLK（PLL48CLK）频率过低或异常 */
#define RNG_FLAG_CECS               ((uint8_t)0x0002) /*!< 时钟错误当前状态（Clock error current status） */
/** @brief 种子错误当前状态标志：模拟噪声源序列出现异常 */
#define RNG_FLAG_SECS               ((uint8_t)0x0004) /*!< 种子错误当前状态（Seed error current status） */

/** @brief 校验可查询的 RNG 状态标志参数是否合法 */
#define IS_RNG_GET_FLAG(RNG_FLAG) (((RNG_FLAG) == RNG_FLAG_DRDY) || \
                                   ((RNG_FLAG) == RNG_FLAG_CECS) || \
                                   ((RNG_FLAG) == RNG_FLAG_SECS))
/** @brief 校验可清除的 RNG 状态标志参数是否合法（DRDY 不可软件清零） */
#define IS_RNG_CLEAR_FLAG(RNG_FLAG) (((RNG_FLAG) == RNG_FLAG_CECS) || \
                                    ((RNG_FLAG) == RNG_FLAG_SECS))
/**
  * @}
  */

/** @defgroup RNG_interrupts_definition RNG 中断标志定义
  * @{
  */
/** @brief 时钟错误中断标志（CEIS）：PLL48CLK 异常时置位 */
#define RNG_IT_CEI                  ((uint8_t)0x20) /*!< 时钟错误中断（Clock error interrupt） */
/** @brief 种子错误中断标志（SEIS）：噪声源故障或种子异常时置位 */
#define RNG_IT_SEI                  ((uint8_t)0x40) /*!< 种子错误中断（Seed error interrupt） */

/** @brief 校验 RNG 中断组合掩码是否合法 */
#define IS_RNG_IT(IT) ((((IT) & (uint8_t)0x9F) == 0x00) && ((IT) != 0x00))
/** @brief 校验待查询的单个 RNG 中断标志是否合法 */
#define IS_RNG_GET_IT(RNG_IT) (((RNG_IT) == RNG_IT_CEI) || ((RNG_IT) == RNG_IT_SEI))
/**
  * @}
  */

/**
  * @}
  */

/* 导出宏 --------------------------------------------------------------------*/
/* 导出函数 ------------------------------------------------------------------*/

/* 复位 RNG 外设为默认状态 ****************************************************/
/**
  * @brief  将 RNG 外设寄存器复位至默认初始值
  * @retval None
  */
void RNG_DeInit(void);

/* 使能配置函数 ***************************************************************/
/**
  * @brief  使能或禁止 RNG 外设
  * @param  NewState: ENABLE 或 DISABLE
  * @note   依赖 AHB2 总线时钟及 PLL48CLK（48MHz）；若时钟异常会置位 CECS。
  * @retval None
  */
void RNG_Cmd(FunctionalState NewState);

/* 获取 32 位真随机数函数 *****************************************************/
/**
  * @brief  从 RNG_DR 寄存器读取一个 32 位真随机数
  * @warning 调用前应确认 RNG_FLAG_DRDY 为 SET，且 RNG_FLAG_CECS 与 RNG_FLAG_SECS 均为 RESET；
  *          出现种子错误时应按参考手册清除标志并重启 RNG 或丢弃当前值。
  * @retval uint32_t: 生成的 32 位随机数
  */
uint32_t RNG_GetRandomNumber(void);

/* 中断与标志位管理函数 *******************************************************/
/**
  * @brief  使能或禁止 RNG 中断（IE 位）
  * @param  NewState: ENABLE 或 DISABLE
  * @retval None
  */
void RNG_ITConfig(FunctionalState NewState);

/**
  * @brief  检查指定的 RNG 状态标志是否置位
  * @param  RNG_FLAG: 待检查标志，取值见 @ref RNG_flags_definition
  * @retval FlagStatus: SET 或 RESET
  */
FlagStatus RNG_GetFlagStatus(uint8_t RNG_FLAG);

/**
  * @brief  清除指定的 RNG 错误状态标志
  * @param  RNG_FLAG: 待清除标志，仅支持 RNG_FLAG_CECS 或 RNG_FLAG_SECS
  * @retval None
  */
void RNG_ClearFlag(uint8_t RNG_FLAG);

/**
  * @brief  查询指定的 RNG 中断状态标志是否置位
  * @param  RNG_IT: 待检查中断，取值见 @ref RNG_interrupts_definition
  * @retval ITStatus: SET 或 RESET
  */
ITStatus RNG_GetITStatus(uint8_t RNG_IT);

/**
  * @brief  清除指定的 RNG 中断挂起标志位
  * @param  RNG_IT: 待清除中断，取值见 @ref RNG_interrupts_definition
  * @retval None
  */
void RNG_ClearITPendingBit(uint8_t RNG_IT);
#endif /* STM32F40_41xxx || STM32F427_437xx || STM32F410xx || STM32F412xG || STM32F413_423xx || STM32F429_439xx || STM32F469_479xx */

#ifdef __cplusplus
}
#endif

#endif /*__STM32F4xx_RNG_H */

/**
  * @}
  */

/**
  * @}
  */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
