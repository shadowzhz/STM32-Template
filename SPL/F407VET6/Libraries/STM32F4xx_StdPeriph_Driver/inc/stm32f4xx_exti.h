/**
  ******************************************************************************
  * @file    stm32f4xx_exti.h
  * @author  MCD Application Team
  * @version V1.8.0
  * @date    04-November-2016
  * @brief   本文件包含 EXTI 外部中断/事件控制器固件库的所有函数原型。
  * @note    STM32F407 上将 GPIO 引脚映射到 EXTI0~15 需通过 SYSCFG_EXTILineConfig() 完成，
  *          且配置前必须先开启 SYSCFG 时钟（RCC_APB2PeriphClockCmd(RCC_APB2Periph_SYSCFG, ENABLE)）。
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT 2016 STMicroelectronics</center></h2>
  *
  * Licensed under MCD-ST Liberty SW License Agreement V2, (the "License");
  * You may not use this file except in compliance with the License.
  * You may obtain a copy of the License at:
  *
  *        http://www.st.com/software_license_agreement_liberty_v2
  *
  * Unless required by applicable law or agreed to in writing, software
  * distributed under the License is distributed on an "AS IS" BASIS,
  * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
  * See the License for the specific language governing permissions and
  * limitations under the License.
  *
  ******************************************************************************
  */

/* 定义以下宏，以防止本头文件被递归包含 -------------------------------------*/
#ifndef __STM32F4xx_EXTI_H
#define __STM32F4xx_EXTI_H

#ifdef __cplusplus
 extern "C" {
#endif

/* 头文件包含 ----------------------------------------------------------------*/
#include "stm32f4xx.h"

/** @addtogroup STM32F4xx_StdPeriph_Driver   STM32F4xx 标准外设驱动
  * @{
  */

/** @addtogroup EXTI   EXTI 外部中断/事件驱动
  * @{
  */

/* 导出类型 ------------------------------------------------------------------*/

/**
  * @brief  EXTI 工作模式枚举
  */

typedef enum
{
  EXTI_Mode_Interrupt = 0x00, /*!< 中断模式：触发后向 NVIC 发送中断请求 */
  EXTI_Mode_Event = 0x04      /*!< 事件模式：触发后产生内部事件脉冲（如唤醒 WFE 或触发外设） */
}EXTIMode_TypeDef;

#define IS_EXTI_MODE(MODE) (((MODE) == EXTI_Mode_Interrupt) || ((MODE) == EXTI_Mode_Event))

/**
  * @brief  EXTI 触发边沿枚举
  */

typedef enum
{
  EXTI_Trigger_Rising = 0x08,         /*!< 上升沿触发 */
  EXTI_Trigger_Falling = 0x0C,        /*!< 下降沿触发 */
  EXTI_Trigger_Rising_Falling = 0x10  /*!< 上升沿和下降沿双边沿触发 */
}EXTITrigger_TypeDef;

#define IS_EXTI_TRIGGER(TRIGGER) (((TRIGGER) == EXTI_Trigger_Rising) || \
                                  ((TRIGGER) == EXTI_Trigger_Falling) || \
                                  ((TRIGGER) == EXTI_Trigger_Rising_Falling))
/**
  * @brief  EXTI 初始化结构体定义
  */

typedef struct
{
  uint32_t EXTI_Line;               /*!< 指定要配置的 EXTI 中断/事件线。
                                         可取 @ref EXTI_Lines 中的任意值或其按位或组合。 */

  EXTIMode_TypeDef EXTI_Mode;       /*!< 指定所选 EXTI 线的工作模式（中断或事件）。
                                         可取 @ref EXTIMode_TypeDef 的值。 */

  EXTITrigger_TypeDef EXTI_Trigger; /*!< 指定所选 EXTI 线的有效触发边沿。
                                         可取 @ref EXTITrigger_TypeDef 的值。 */

  FunctionalState EXTI_LineCmd;     /*!< 指定是否使能所选 EXTI 线。
                                         可取值为 ENABLE 或 DISABLE。 */
}EXTI_InitTypeDef;

/* 导出常量 ------------------------------------------------------------------*/

/** @defgroup EXTI_Exported_Constants   EXTI 导出常量
  * @{
  */

/** @defgroup EXTI_Lines   EXTI 中断/事件线定义
  * @{
  */

#define EXTI_Line0       ((uint32_t)0x00001)     /*!< 外部中断线 0（通过 SYSCFG 映射到各 GPIO 端口的 Pin0） */
#define EXTI_Line1       ((uint32_t)0x00002)     /*!< 外部中断线 1（通过 SYSCFG 映射到各 GPIO 端口的 Pin1） */
#define EXTI_Line2       ((uint32_t)0x00004)     /*!< 外部中断线 2（通过 SYSCFG 映射到各 GPIO 端口的 Pin2） */
#define EXTI_Line3       ((uint32_t)0x00008)     /*!< 外部中断线 3（通过 SYSCFG 映射到各 GPIO 端口的 Pin3） */
#define EXTI_Line4       ((uint32_t)0x00010)     /*!< 外部中断线 4（通过 SYSCFG 映射到各 GPIO 端口的 Pin4） */
#define EXTI_Line5       ((uint32_t)0x00020)     /*!< 外部中断线 5（通过 SYSCFG 映射到各 GPIO 端口的 Pin5） */
#define EXTI_Line6       ((uint32_t)0x00040)     /*!< 外部中断线 6（通过 SYSCFG 映射到各 GPIO 端口的 Pin6） */
#define EXTI_Line7       ((uint32_t)0x00080)     /*!< 外部中断线 7（通过 SYSCFG 映射到各 GPIO 端口的 Pin7） */
#define EXTI_Line8       ((uint32_t)0x00100)     /*!< 外部中断线 8（通过 SYSCFG 映射到各 GPIO 端口的 Pin8） */
#define EXTI_Line9       ((uint32_t)0x00200)     /*!< 外部中断线 9（通过 SYSCFG 映射到各 GPIO 端口的 Pin9） */
#define EXTI_Line10      ((uint32_t)0x00400)     /*!< 外部中断线 10（通过 SYSCFG 映射到各 GPIO 端口的 Pin10） */
#define EXTI_Line11      ((uint32_t)0x00800)     /*!< 外部中断线 11（通过 SYSCFG 映射到各 GPIO 端口的 Pin11） */
#define EXTI_Line12      ((uint32_t)0x01000)     /*!< 外部中断线 12（通过 SYSCFG 映射到各 GPIO 端口的 Pin12） */
#define EXTI_Line13      ((uint32_t)0x02000)     /*!< 外部中断线 13（通过 SYSCFG 映射到各 GPIO 端口的 Pin13） */
#define EXTI_Line14      ((uint32_t)0x04000)     /*!< 外部中断线 14（通过 SYSCFG 映射到各 GPIO 端口的 Pin14） */
#define EXTI_Line15      ((uint32_t)0x08000)     /*!< 外部中断线 15（通过 SYSCFG 映射到各 GPIO 端口的 Pin15） */
#define EXTI_Line16      ((uint32_t)0x10000)     /*!< 外部中断线 16：连接到 PVD 可编程电压检测输出 */
#define EXTI_Line17      ((uint32_t)0x20000)     /*!< 外部中断线 17：连接到 RTC 闹钟事件 */
#define EXTI_Line18      ((uint32_t)0x40000)     /*!< 外部中断线 18：连接到 USB OTG FS 从挂起模式唤醒事件 */
#define EXTI_Line19      ((uint32_t)0x80000)     /*!< 外部中断线 19：连接到以太网（ETH）唤醒事件 */
#define EXTI_Line20      ((uint32_t)0x00100000)  /*!< 外部中断线 20：连接到 USB OTG HS（配置为 FS 模式）唤醒事件 */
#define EXTI_Line21      ((uint32_t)0x00200000)  /*!< 外部中断线 21：连接到 RTC 入侵检测和时间戳事件 */
#define EXTI_Line22      ((uint32_t)0x00400000)  /*!< 外部中断线 22：连接到 RTC 唤醒（Wakeup）事件 */
#define EXTI_Line23      ((uint32_t)0x00800000)  /*!< 外部中断线 23：连接到 LPTIM 唤醒事件（仅部分带 LPTIM 的 F4 子系列） */


#define IS_EXTI_LINE(LINE) ((((LINE) & (uint32_t)0xFF800000) == 0x00) && ((LINE) != (uint16_t)0x00))

#define IS_GET_EXTI_LINE(LINE) (((LINE) == EXTI_Line0) || ((LINE) == EXTI_Line1) || \
                                ((LINE) == EXTI_Line2) || ((LINE) == EXTI_Line3) || \
                                ((LINE) == EXTI_Line4) || ((LINE) == EXTI_Line5) || \
                                ((LINE) == EXTI_Line6) || ((LINE) == EXTI_Line7) || \
                                ((LINE) == EXTI_Line8) || ((LINE) == EXTI_Line9) || \
                                ((LINE) == EXTI_Line10) || ((LINE) == EXTI_Line11) || \
                                ((LINE) == EXTI_Line12) || ((LINE) == EXTI_Line13) || \
                                ((LINE) == EXTI_Line14) || ((LINE) == EXTI_Line15) || \
                                ((LINE) == EXTI_Line16) || ((LINE) == EXTI_Line17) || \
                                ((LINE) == EXTI_Line18) || ((LINE) == EXTI_Line19) || \
                                ((LINE) == EXTI_Line20) || ((LINE) == EXTI_Line21) ||\
                                ((LINE) == EXTI_Line22) || ((LINE) == EXTI_Line23))

/**
  * @}
  */

/**
  * @}
  */

/* 导出宏 --------------------------------------------------------------------*/
/* 导出函数 ------------------------------------------------------------------*/

/* 用于将 EXTI 配置复位为默认状态的函数 **************************************/
void EXTI_DeInit(void);

/* 初始化与配置函数 **********************************************************/
void EXTI_Init(EXTI_InitTypeDef* EXTI_InitStruct);
void EXTI_StructInit(EXTI_InitTypeDef* EXTI_InitStruct);
void EXTI_GenerateSWInterrupt(uint32_t EXTI_Line);

/* 中断与标志位管理函数 ******************************************************/
FlagStatus EXTI_GetFlagStatus(uint32_t EXTI_Line);
void EXTI_ClearFlag(uint32_t EXTI_Line);
ITStatus EXTI_GetITStatus(uint32_t EXTI_Line);
void EXTI_ClearITPendingBit(uint32_t EXTI_Line);

#ifdef __cplusplus
}
#endif

#endif /* __STM32F4xx_EXTI_H */

/**
  * @}
  */

/**
  * @}
  */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
