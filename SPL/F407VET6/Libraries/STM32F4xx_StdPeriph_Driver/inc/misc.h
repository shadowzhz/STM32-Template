/**
  ******************************************************************************
  * @file    misc.h
  * @author  MCD Application Team
  * @version V1.8.0
  * @date    04-November-2016
  * @brief   本文件包含杂项固件库函数（CMSIS 函数的补充）的所有函数原型，
  *          涵盖 NVIC 中断分组与配置、向量表偏移、低功耗内核模式及 SysTick 时钟源。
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
#ifndef __MISC_H
#define __MISC_H

#ifdef __cplusplus
 extern "C" {
#endif

/* 头文件包含 ----------------------------------------------------------------*/
#include "stm32f4xx.h"

/** @addtogroup STM32F4xx_StdPeriph_Driver   STM32F4xx 标准外设驱动
  * @{
  */

/** @addtogroup MISC   杂项驱动（NVIC / SysTick）
  * @{
  */

/* 导出类型 ------------------------------------------------------------------*/

/**
  * @brief  NVIC 中断控制器初始化结构体定义
  */

typedef struct
{
  uint8_t NVIC_IRQChannel;                    /*!< 指定要使能或禁用的 IRQ 中断通道。
                                                   取值范围为 @ref IRQn_Type 枚举值（完整中断通道列表见 stm32f4xx.h）。 */

  uint8_t NVIC_IRQChannelPreemptionPriority;  /*!< 指定 NVIC_IRQChannel 的抢占优先级。
                                                   取值范围为 0~15（实际有效位数取决于 NVIC 优先级分组 @ref MISC_Preemption_Priority_Group），
                                                   数值越小优先级越高。 */

  uint8_t NVIC_IRQChannelSubPriority;         /*!< 指定 NVIC_IRQChannel 的响应（子）优先级。
                                                   取值范围为 0~15（实际有效位数取决于 NVIC 优先级分组），
                                                   数值越小优先级越高。 */

  FunctionalState NVIC_IRQChannelCmd;         /*!< 指定是否使能 NVIC_IRQChannel 对应的中断通道。
                                                   可取值为 ENABLE 或 DISABLE。 */
} NVIC_InitTypeDef;

/* 导出常量 ------------------------------------------------------------------*/

/** @defgroup MISC_Exported_Constants   MISC 导出常量
  * @{
  */

/** @defgroup MISC_Vector_Table_Base   中断向量表基地址
  * @{
  */

/** @brief 将中断向量表基地址重定位至内部 SRAM（0x20000000） */
#define NVIC_VectTab_RAM             ((uint32_t)0x20000000)
/** @brief 将中断向量表基地址重定位至内部 Flash（0x08000000） */
#define NVIC_VectTab_FLASH           ((uint32_t)0x08000000)
#define IS_NVIC_VECTTAB(VECTTAB) (((VECTTAB) == NVIC_VectTab_RAM) || \
                                  ((VECTTAB) == NVIC_VectTab_FLASH))
/**
  * @}
  */

/** @defgroup MISC_System_Low_Power   系统低功耗内核模式
  * @{
  */

/** @brief 任何挂起中断（含未使能中断）均可产生事件唤醒内核（WFE） */
#define NVIC_LP_SEVONPEND            ((uint8_t)0x10)
/** @brief 进入深度睡眠模式（STOP / STANDBY 的内核前提位） */
#define NVIC_LP_SLEEPDEEP            ((uint8_t)0x04)
/** @brief 中断服务函数退出返回线程模式时自动重新进入睡眠 */
#define NVIC_LP_SLEEPONEXIT          ((uint8_t)0x02)
#define IS_NVIC_LP(LP) (((LP) == NVIC_LP_SEVONPEND) || \
                        ((LP) == NVIC_LP_SLEEPDEEP) || \
                        ((LP) == NVIC_LP_SLEEPONEXIT))
/**
  * @}
  */

/** @defgroup MISC_Preemption_Priority_Group   抢占优先级分组
  * @{
  */

/** @brief 优先级分组 0：0 位抢占优先级（无抢占），4 位响应优先级（0~15） */
#define NVIC_PriorityGroup_0         ((uint32_t)0x700)
/** @brief 优先级分组 1：1 位抢占优先级（0~1），3 位响应优先级（0~7） */
#define NVIC_PriorityGroup_1         ((uint32_t)0x600)
/** @brief 优先级分组 2：2 位抢占优先级（0~3），2 位响应优先级（0~3） */
#define NVIC_PriorityGroup_2         ((uint32_t)0x500)
/** @brief 优先级分组 3：3 位抢占优先级（0~7），1 位响应优先级（0~1） */
#define NVIC_PriorityGroup_3         ((uint32_t)0x400)
/** @brief 优先级分组 4：4 位抢占优先级（0~15），0 位响应优先级（FreeRTOS 等 RTOS 常用） */
#define NVIC_PriorityGroup_4         ((uint32_t)0x300)

#define IS_NVIC_PRIORITY_GROUP(GROUP) (((GROUP) == NVIC_PriorityGroup_0) || \
                                       ((GROUP) == NVIC_PriorityGroup_1) || \
                                       ((GROUP) == NVIC_PriorityGroup_2) || \
                                       ((GROUP) == NVIC_PriorityGroup_3) || \
                                       ((GROUP) == NVIC_PriorityGroup_4))

#define IS_NVIC_PREEMPTION_PRIORITY(PRIORITY)  ((PRIORITY) < 0x10)

#define IS_NVIC_SUB_PRIORITY(PRIORITY)  ((PRIORITY) < 0x10)

#define IS_NVIC_OFFSET(OFFSET)  ((OFFSET) < 0x000FFFFF)

/**
  * @}
  */

/** @defgroup MISC_SysTick_clock_source   SysTick 时钟源
  * @{
  */

/** @brief SysTick 时钟源选择为 HCLK/8 */
#define SysTick_CLKSource_HCLK_Div8    ((uint32_t)0xFFFFFFFB)
/** @brief SysTick 时钟源选择为 HCLK（内核主频，168MHz） */
#define SysTick_CLKSource_HCLK         ((uint32_t)0x00000004)
#define IS_SYSTICK_CLK_SOURCE(SOURCE) (((SOURCE) == SysTick_CLKSource_HCLK) || \
                                       ((SOURCE) == SysTick_CLKSource_HCLK_Div8))
/**
  * @}
  */

/**
  * @}
  */

/* 导出宏 --------------------------------------------------------------------*/
/* 导出函数 ------------------------------------------------------------------*/

void NVIC_PriorityGroupConfig(uint32_t NVIC_PriorityGroup);
void NVIC_Init(NVIC_InitTypeDef* NVIC_InitStruct);
void NVIC_SetVectorTable(uint32_t NVIC_VectTab, uint32_t Offset);
void NVIC_SystemLPConfig(uint8_t LowPowerMode, FunctionalState NewState);
void SysTick_CLKSourceConfig(uint32_t SysTick_CLKSource);

#ifdef __cplusplus
}
#endif

#endif /* __MISC_H */

/**
  * @}
  */

/**
  * @}
  */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
