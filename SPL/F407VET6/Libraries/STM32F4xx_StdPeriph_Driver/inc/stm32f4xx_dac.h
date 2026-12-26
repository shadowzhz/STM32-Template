/**
  ******************************************************************************
  * @file    stm32f4xx_dac.h
  * @author  MCD Application Team
  * @version V1.8.0
  * @date    04-November-2016
  * @brief   本文件包含 DAC 固件库所有函数的原型。
  * @note    STM32F407 内置双通道 12 位 DAC（OUT1=PA4，OUT2=PA5），
  *          使用前需将对应 GPIO 配置为模拟模式（GPIO_Mode_AN）。
  *          开启输出缓冲可增强带载能力但输出无法严格到达 0V 与 VREF+ 轨到轨；
  *          关闭输出缓冲可更接近轨到轨，但驱动能力下降且需注意负载阻抗。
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
#ifndef __STM32F4xx_DAC_H
#define __STM32F4xx_DAC_H

#ifdef __cplusplus
 extern "C" {
#endif

/* 头文件包含 ----------------------------------------------------------------*/
#include "stm32f4xx.h"

/** @addtogroup STM32F4xx_StdPeriph_Driver  STM32F4xx 标准外设驱动
  * @{
  */

/** @addtogroup DAC  DAC 驱动模块
  * @{
  */

/* 导出类型 ------------------------------------------------------------------*/

/**
  * @brief  DAC 初始化结构体定义
  */

typedef struct
{
  uint32_t DAC_Trigger;                      /*!< 指定所选 DAC 通道的外部触发源。
                                                  该参数可为 @ref DAC_trigger_selection 中的取值 */

  uint32_t DAC_WaveGeneration;               /*!< 指定 DAC 通道是否生成噪声波、三角波，或不生成波形。
                                                  该参数可为 @ref DAC_wave_generation 中的取值 */

  uint32_t DAC_LFSRUnmask_TriangleAmplitude; /*!< 指定噪声波生成的 LFSR 屏蔽位，或三角波生成的最大幅值。
                                                  该参数可为 @ref DAC_lfsrunmask_triangleamplitude 中的取值 */

  uint32_t DAC_OutputBuffer;                 /*!< 指定是否使能 DAC 通道输出缓冲。
                                                  使能可提高驱动能力但会影响 0V/VREF+ 轨到轨输出范围；
                                                  关闭可获得更接近 0V/VREF+ 的输出范围。
                                                  该参数可为 @ref DAC_output_buffer 中的取值 */
}DAC_InitTypeDef;

/* 导出常量 ------------------------------------------------------------------*/

/** @defgroup DAC_Exported_Constants  DAC 导出常量
  * @{
  */

/** @defgroup DAC_trigger_selection  DAC 触发源选择
  * @{
  */

/** @brief 写入 DAC_DHRxxxx 寄存器后自动转换，不使用外部触发 */
#define DAC_Trigger_None                   ((uint32_t)0x00000000)
/** @brief 选择 TIM2 TRGO 作为 DAC 通道外部转换触发源 */
#define DAC_Trigger_T2_TRGO                ((uint32_t)0x00000024)
/** @brief 选择 TIM4 TRGO 作为 DAC 通道外部转换触发源 */
#define DAC_Trigger_T4_TRGO                ((uint32_t)0x0000002C)
/** @brief 选择 TIM5 TRGO 作为 DAC 通道外部转换触发源 */
#define DAC_Trigger_T5_TRGO                ((uint32_t)0x0000001C)
/** @brief 选择 TIM6 TRGO 作为 DAC 通道外部转换触发源 */
#define DAC_Trigger_T6_TRGO                ((uint32_t)0x00000004)
/** @brief 选择 TIM7 TRGO 作为 DAC 通道外部转换触发源 */
#define DAC_Trigger_T7_TRGO                ((uint32_t)0x00000014)
/** @brief 选择 TIM8 TRGO 作为 DAC 通道外部转换触发源 */
#define DAC_Trigger_T8_TRGO                ((uint32_t)0x0000000C)

/** @brief 选择 EXTI Line9 事件作为 DAC 通道外部转换触发源 */
#define DAC_Trigger_Ext_IT9                ((uint32_t)0x00000034)
/** @brief 使用软件触发启动 DAC 通道转换 */
#define DAC_Trigger_Software               ((uint32_t)0x0000003C)

#define IS_DAC_TRIGGER(TRIGGER) (((TRIGGER) == DAC_Trigger_None) || \
                                 ((TRIGGER) == DAC_Trigger_T6_TRGO) || \
                                 ((TRIGGER) == DAC_Trigger_T8_TRGO) || \
                                 ((TRIGGER) == DAC_Trigger_T7_TRGO) || \
                                 ((TRIGGER) == DAC_Trigger_T5_TRGO) || \
                                 ((TRIGGER) == DAC_Trigger_T2_TRGO) || \
                                 ((TRIGGER) == DAC_Trigger_T4_TRGO) || \
                                 ((TRIGGER) == DAC_Trigger_Ext_IT9) || \
                                 ((TRIGGER) == DAC_Trigger_Software))

/**
  * @}
  */

/** @defgroup DAC_wave_generation  DAC 波形生成模式
  * @{
  */

#define DAC_WaveGeneration_None            ((uint32_t)0x00000000)
#define DAC_WaveGeneration_Noise           ((uint32_t)0x00000040)
#define DAC_WaveGeneration_Triangle        ((uint32_t)0x00000080)
#define IS_DAC_GENERATE_WAVE(WAVE) (((WAVE) == DAC_WaveGeneration_None) || \
                                    ((WAVE) == DAC_WaveGeneration_Noise) || \
                                    ((WAVE) == DAC_WaveGeneration_Triangle))
/**
  * @}
  */

/** @defgroup DAC_lfsrunmask_triangleamplitude  DAC 噪声 LFSR 掩码与三角波幅值
  * @{
  */

/** @brief 取消屏蔽 DAC 通道 LFSR 的 bit0，用于噪声波生成 */
#define DAC_LFSRUnmask_Bit0                ((uint32_t)0x00000000)
/** @brief 取消屏蔽 DAC 通道 LFSR 的 bit[1:0]，用于噪声波生成 */
#define DAC_LFSRUnmask_Bits1_0             ((uint32_t)0x00000100)
/** @brief 取消屏蔽 DAC 通道 LFSR 的 bit[2:0]，用于噪声波生成 */
#define DAC_LFSRUnmask_Bits2_0             ((uint32_t)0x00000200)
/** @brief 取消屏蔽 DAC 通道 LFSR 的 bit[3:0]，用于噪声波生成 */
#define DAC_LFSRUnmask_Bits3_0             ((uint32_t)0x00000300)
/** @brief 取消屏蔽 DAC 通道 LFSR 的 bit[4:0]，用于噪声波生成 */
#define DAC_LFSRUnmask_Bits4_0             ((uint32_t)0x00000400)
/** @brief 取消屏蔽 DAC 通道 LFSR 的 bit[5:0]，用于噪声波生成 */
#define DAC_LFSRUnmask_Bits5_0             ((uint32_t)0x00000500)
/** @brief 取消屏蔽 DAC 通道 LFSR 的 bit[6:0]，用于噪声波生成 */
#define DAC_LFSRUnmask_Bits6_0             ((uint32_t)0x00000600)
/** @brief 取消屏蔽 DAC 通道 LFSR 的 bit[7:0]，用于噪声波生成 */
#define DAC_LFSRUnmask_Bits7_0             ((uint32_t)0x00000700)
/** @brief 取消屏蔽 DAC 通道 LFSR 的 bit[8:0]，用于噪声波生成 */
#define DAC_LFSRUnmask_Bits8_0             ((uint32_t)0x00000800)
/** @brief 取消屏蔽 DAC 通道 LFSR 的 bit[9:0]，用于噪声波生成 */
#define DAC_LFSRUnmask_Bits9_0             ((uint32_t)0x00000900)
/** @brief 取消屏蔽 DAC 通道 LFSR 的 bit[10:0]，用于噪声波生成 */
#define DAC_LFSRUnmask_Bits10_0            ((uint32_t)0x00000A00)
/** @brief 取消屏蔽 DAC 通道 LFSR 的 bit[11:0]，用于噪声波生成 */
#define DAC_LFSRUnmask_Bits11_0            ((uint32_t)0x00000B00)
/** @brief 选择三角波最大幅值为 1 */
#define DAC_TriangleAmplitude_1            ((uint32_t)0x00000000)
/** @brief 选择三角波最大幅值为 3 */
#define DAC_TriangleAmplitude_3            ((uint32_t)0x00000100)
/** @brief 选择三角波最大幅值为 7 */
#define DAC_TriangleAmplitude_7            ((uint32_t)0x00000200)
/** @brief 选择三角波最大幅值为 15 */
#define DAC_TriangleAmplitude_15           ((uint32_t)0x00000300)
/** @brief 选择三角波最大幅值为 31 */
#define DAC_TriangleAmplitude_31           ((uint32_t)0x00000400)
/** @brief 选择三角波最大幅值为 63 */
#define DAC_TriangleAmplitude_63           ((uint32_t)0x00000500)
/** @brief 选择三角波最大幅值为 127 */
#define DAC_TriangleAmplitude_127          ((uint32_t)0x00000600)
/** @brief 选择三角波最大幅值为 255 */
#define DAC_TriangleAmplitude_255          ((uint32_t)0x00000700)
/** @brief 选择三角波最大幅值为 511 */
#define DAC_TriangleAmplitude_511          ((uint32_t)0x00000800)
/** @brief 选择三角波最大幅值为 1023 */
#define DAC_TriangleAmplitude_1023         ((uint32_t)0x00000900)
/** @brief 选择三角波最大幅值为 2047 */
#define DAC_TriangleAmplitude_2047         ((uint32_t)0x00000A00)
/** @brief 选择三角波最大幅值为 4095 */
#define DAC_TriangleAmplitude_4095         ((uint32_t)0x00000B00)

#define IS_DAC_LFSR_UNMASK_TRIANGLE_AMPLITUDE(VALUE) (((VALUE) == DAC_LFSRUnmask_Bit0) || \
                                                      ((VALUE) == DAC_LFSRUnmask_Bits1_0) || \
                                                      ((VALUE) == DAC_LFSRUnmask_Bits2_0) || \
                                                      ((VALUE) == DAC_LFSRUnmask_Bits3_0) || \
                                                      ((VALUE) == DAC_LFSRUnmask_Bits4_0) || \
                                                      ((VALUE) == DAC_LFSRUnmask_Bits5_0) || \
                                                      ((VALUE) == DAC_LFSRUnmask_Bits6_0) || \
                                                      ((VALUE) == DAC_LFSRUnmask_Bits7_0) || \
                                                      ((VALUE) == DAC_LFSRUnmask_Bits8_0) || \
                                                      ((VALUE) == DAC_LFSRUnmask_Bits9_0) || \
                                                      ((VALUE) == DAC_LFSRUnmask_Bits10_0) || \
                                                      ((VALUE) == DAC_LFSRUnmask_Bits11_0) || \
                                                      ((VALUE) == DAC_TriangleAmplitude_1) || \
                                                      ((VALUE) == DAC_TriangleAmplitude_3) || \
                                                      ((VALUE) == DAC_TriangleAmplitude_7) || \
                                                      ((VALUE) == DAC_TriangleAmplitude_15) || \
                                                      ((VALUE) == DAC_TriangleAmplitude_31) || \
                                                      ((VALUE) == DAC_TriangleAmplitude_63) || \
                                                      ((VALUE) == DAC_TriangleAmplitude_127) || \
                                                      ((VALUE) == DAC_TriangleAmplitude_255) || \
                                                      ((VALUE) == DAC_TriangleAmplitude_511) || \
                                                      ((VALUE) == DAC_TriangleAmplitude_1023) || \
                                                      ((VALUE) == DAC_TriangleAmplitude_2047) || \
                                                      ((VALUE) == DAC_TriangleAmplitude_4095))
/**
  * @}
  */

/** @defgroup DAC_output_buffer  DAC 输出缓冲配置
  * @note 使能缓冲可减小输出阻抗但略微收缩 0V/VREF+ 轨到轨范围；
  *       关闭缓冲可更接近轨到轨输出。
  * @{
  */

#define DAC_OutputBuffer_Enable            ((uint32_t)0x00000000)
#define DAC_OutputBuffer_Disable           ((uint32_t)0x00000002)
#define IS_DAC_OUTPUT_BUFFER_STATE(STATE) (((STATE) == DAC_OutputBuffer_Enable) || \
                                           ((STATE) == DAC_OutputBuffer_Disable))
/**
  * @}
  */

/** @defgroup DAC_Channel_selection  DAC 通道选择（CH1=PA4，CH2=PA5）
  * @{
  */

#define DAC_Channel_1                      ((uint32_t)0x00000000)
#define DAC_Channel_2                      ((uint32_t)0x00000010)
#define IS_DAC_CHANNEL(CHANNEL) (((CHANNEL) == DAC_Channel_1) || \
                                 ((CHANNEL) == DAC_Channel_2))
/**
  * @}
  */

/** @defgroup DAC_data_alignement  DAC 数据对齐方式
  * @{
  */

#define DAC_Align_12b_R                    ((uint32_t)0x00000000)
#define DAC_Align_12b_L                    ((uint32_t)0x00000004)
#define DAC_Align_8b_R                     ((uint32_t)0x00000008)
#define IS_DAC_ALIGN(ALIGN) (((ALIGN) == DAC_Align_12b_R) || \
                             ((ALIGN) == DAC_Align_12b_L) || \
                             ((ALIGN) == DAC_Align_8b_R))
/**
  * @}
  */

/** @defgroup DAC_wave_generation  DAC 波形类型定义
  * @{
  */

#define DAC_Wave_Noise                     ((uint32_t)0x00000040)
#define DAC_Wave_Triangle                  ((uint32_t)0x00000080)
#define IS_DAC_WAVE(WAVE) (((WAVE) == DAC_Wave_Noise) || \
                           ((WAVE) == DAC_Wave_Triangle))
/**
  * @}
  */

/** @defgroup DAC_data  DAC 数据范围校验
  * @{
  */

#define IS_DAC_DATA(DATA) ((DATA) <= 0xFFF0) 
/**
  * @}
  */
  
/** @defgroup DAC_interrupts_definition  DAC 中断定义
  * @{
  */   
#define DAC_IT_DMAUDR                      ((uint32_t)0x00002000)  
#define IS_DAC_IT(IT) (((IT) == DAC_IT_DMAUDR)) 

/**
  * @}
  */ 

/** @defgroup DAC_flags_definition  DAC 状态标志定义
  * @{
  */ 
  
#define DAC_FLAG_DMAUDR                    ((uint32_t)0x00002000)  
#define IS_DAC_FLAG(FLAG) (((FLAG) == DAC_FLAG_DMAUDR))  

/**
  * @}
  */

/**
  * @}
  */

/* 导出宏 --------------------------------------------------------------------*/
/* 导出函数 ------------------------------------------------------------------*/

/* 将 DAC 配置恢复为默认复位状态的函数 **************************************/
void DAC_DeInit(void);

/* DAC 通道配置函数：触发源、输出缓冲与数据格式 ******************************/
void DAC_Init(uint32_t DAC_Channel, DAC_InitTypeDef* DAC_InitStruct);
void DAC_StructInit(DAC_InitTypeDef* DAC_InitStruct);
void DAC_Cmd(uint32_t DAC_Channel, FunctionalState NewState);
void DAC_SoftwareTriggerCmd(uint32_t DAC_Channel, FunctionalState NewState);
void DAC_DualSoftwareTriggerCmd(FunctionalState NewState);
void DAC_WaveGenerationCmd(uint32_t DAC_Channel, uint32_t DAC_Wave, FunctionalState NewState);
void DAC_SetChannel1Data(uint32_t DAC_Align, uint16_t Data);
void DAC_SetChannel2Data(uint32_t DAC_Align, uint16_t Data);
void DAC_SetDualChannelData(uint32_t DAC_Align, uint16_t Data2, uint16_t Data1);
uint16_t DAC_GetDataOutputValue(uint32_t DAC_Channel);

/* DMA 管理函数 **************************************************************/
void DAC_DMACmd(uint32_t DAC_Channel, FunctionalState NewState);

/* 中断与标志位管理函数 ******************************************************/
void DAC_ITConfig(uint32_t DAC_Channel, uint32_t DAC_IT, FunctionalState NewState);
FlagStatus DAC_GetFlagStatus(uint32_t DAC_Channel, uint32_t DAC_FLAG);
void DAC_ClearFlag(uint32_t DAC_Channel, uint32_t DAC_FLAG);
ITStatus DAC_GetITStatus(uint32_t DAC_Channel, uint32_t DAC_IT);
void DAC_ClearITPendingBit(uint32_t DAC_Channel, uint32_t DAC_IT);

#ifdef __cplusplus
}
#endif

#endif /*__STM32F4xx_DAC_H */

/**
  * @}
  */

/**
  * @}
  */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
