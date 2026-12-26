/**
  ******************************************************************************
  * @file    stm32f4xx_dma.h
  * @author  MCD Application Team
  * @version V1.8.0
  * @date    04-November-2016
  * @brief   本文件包含 DMA 固件库的所有函数原型。
  * @note    STM32F407 的 DMA 采用 Stream + Channel 架构（DMA1/DMA2 各 8 个数据流，
  *          每个数据流可选 8 个通道请求）。
  * @warning 严禁将 CCMRAM（0x10000000 ~ 0x1000FFFF）地址作为 DMA 缓冲区！
  *          CCMRAM 仅直接挂载在内核 D-Bus 上，DMA 控制器无法访问，否则会触发传输错误。
  *          仅 DMA2 支持存储器到存储器（M2M）传输。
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
#ifndef __STM32F4xx_DMA_H
#define __STM32F4xx_DMA_H

#ifdef __cplusplus
 extern "C" {
#endif

/* 头文件包含 ------------------------------------------------------------------*/
#include "stm32f4xx.h"

/** @addtogroup STM32F4xx_StdPeriph_Driver   STM32F4xx 标准外设驱动
  * @{
  */

/** @addtogroup DMA   DMA 驱动模块
  * @{
  */

/* 导出类型 --------------------------------------------------------------------*/

/**
  * @brief  DMA 初始化结构体定义
  */

typedef struct
{
  uint32_t DMA_Channel;            /*!< 指定所选数据流（Stream）使用的硬件请求通道。
                                        取值参考 @ref DMA_channel */

  uint32_t DMA_PeripheralBaseAddr; /*!< 指定 DMAy Streamx 关联的外设数据寄存器基地址（如 (uint32_t)&USART1->DR）。 */

  uint32_t DMA_Memory0BaseAddr;    /*!< 指定 DMAy Streamx 的存储器 0 基地址（SRAM 缓冲区首地址）。
                                        未启用双缓冲模式时，默认使用该存储器地址。
                                        @warning 严禁传入 CCMRAM（0x10000000）地址或局部临时变量指针！
                                                 缓冲区必须位于主 SRAM 且在传输期间持续有效（global/static）。 */

  uint32_t DMA_DIR;                /*!< 指定数据传输方向（外设->存储器、存储器->外设、存储器->存储器）。
                                        取值参考 @ref DMA_data_transfer_direction
                                        @note 仅 DMA2 支持 DMA_DIR_MemoryToMemory（M2M）。 */

  uint32_t DMA_BufferSize;         /*!< 指定所选数据流单次传输的数据单元数目（1 ~ 65535）。
                                        数据单元宽度由 DMA_PeripheralDataSize 或 DMA_MemoryDataSize 决定
                                        （取决于传输方向）。 */

  uint32_t DMA_PeripheralInc;      /*!< 指定外设地址寄存器在每次传输后是否自增。
                                        取值参考 @ref DMA_peripheral_incremented_mode */

  uint32_t DMA_MemoryInc;          /*!< 指定存储器地址寄存器在每次传输后是否自增。
                                        取值参考 @ref DMA_memory_incremented_mode */

  uint32_t DMA_PeripheralDataSize; /*!< 指定外设端数据宽度（Byte / HalfWord / Word）。
                                        取值参考 @ref DMA_peripheral_data_size */

  uint32_t DMA_MemoryDataSize;     /*!< 指定存储器端数据宽度（Byte / HalfWord / Word）。
                                        取值参考 @ref DMA_memory_data_size */

  uint32_t DMA_Mode;               /*!< 指定 DMAy Streamx 的工作模式（Normal / Circular）。
                                        取值参考 @ref DMA_circular_normal_mode
                                        @note 当所选数据流配置为存储器到存储器（M2M）传输时，
                                              不能使用循环缓冲模式（DMA_Mode_Circular）。 */

  uint32_t DMA_Priority;           /*!< 指定 DMAy Streamx 的软件仲裁优先级。
                                        取值参考 @ref DMA_priority_level */

  uint32_t DMA_FIFOMode;          /*!< 指定所选数据流使用 FIFO 模式还是直接模式（Direct mode）。
                                        取值参考 @ref DMA_fifo_direct_mode
                                        @note 当配置为存储器到存储器（M2M）传输时，
                                              不能使用直接模式（即必须使能 FIFO 模式）。 */

  uint32_t DMA_FIFOThreshold;      /*!< 指定 FIFO 阈值水位。
                                        取值参考 @ref DMA_fifo_threshold_level */

  uint32_t DMA_MemoryBurst;        /*!< 指定存储器端突发传输（Burst）配置，即单次不可中断事务中传输的数据个数。
                                        取值参考 @ref DMA_memory_burst
                                        @note 突发传输仅在对应地址自增模式使能时有效。 */

  uint32_t DMA_PeripheralBurst;    /*!< 指定外设端突发传输（Burst）配置，即单次不可中断事务中传输的数据个数。
                                        取值参考 @ref DMA_peripheral_burst
                                        @note 突发传输仅在对应地址自增模式使能时有效。 */
}DMA_InitTypeDef;

/* 导出常量 --------------------------------------------------------------------*/

/** @defgroup DMA_Exported_Constants   DMA 导出常量
  * @{
  */

#define IS_DMA_ALL_PERIPH(PERIPH) (((PERIPH) == DMA1_Stream0) || \
                                   ((PERIPH) == DMA1_Stream1) || \
                                   ((PERIPH) == DMA1_Stream2) || \
                                   ((PERIPH) == DMA1_Stream3) || \
                                   ((PERIPH) == DMA1_Stream4) || \
                                   ((PERIPH) == DMA1_Stream5) || \
                                   ((PERIPH) == DMA1_Stream6) || \
                                   ((PERIPH) == DMA1_Stream7) || \
                                   ((PERIPH) == DMA2_Stream0) || \
                                   ((PERIPH) == DMA2_Stream1) || \
                                   ((PERIPH) == DMA2_Stream2) || \
                                   ((PERIPH) == DMA2_Stream3) || \
                                   ((PERIPH) == DMA2_Stream4) || \
                                   ((PERIPH) == DMA2_Stream5) || \
                                   ((PERIPH) == DMA2_Stream6) || \
                                   ((PERIPH) == DMA2_Stream7))

#define IS_DMA_ALL_CONTROLLER(CONTROLLER) (((CONTROLLER) == DMA1) || \
                                           ((CONTROLLER) == DMA2))

/** @defgroup DMA_channel   DMA 通道选择
  * @{
  */
/** @brief DMA 请求通道 0 */
#define DMA_Channel_0                     ((uint32_t)0x00000000)
/** @brief DMA 请求通道 1 */
#define DMA_Channel_1                     ((uint32_t)0x02000000)
/** @brief DMA 请求通道 2 */
#define DMA_Channel_2                     ((uint32_t)0x04000000)
/** @brief DMA 请求通道 3 */
#define DMA_Channel_3                     ((uint32_t)0x06000000)
/** @brief DMA 请求通道 4 */
#define DMA_Channel_4                     ((uint32_t)0x08000000)
/** @brief DMA 请求通道 5 */
#define DMA_Channel_5                     ((uint32_t)0x0A000000)
/** @brief DMA 请求通道 6 */
#define DMA_Channel_6                     ((uint32_t)0x0C000000)
/** @brief DMA 请求通道 7 */
#define DMA_Channel_7                     ((uint32_t)0x0E000000)

#define IS_DMA_CHANNEL(CHANNEL) (((CHANNEL) == DMA_Channel_0) || \
                                 ((CHANNEL) == DMA_Channel_1) || \
                                 ((CHANNEL) == DMA_Channel_2) || \
                                 ((CHANNEL) == DMA_Channel_3) || \
                                 ((CHANNEL) == DMA_Channel_4) || \
                                 ((CHANNEL) == DMA_Channel_5) || \
                                 ((CHANNEL) == DMA_Channel_6) || \
                                 ((CHANNEL) == DMA_Channel_7))
/**
  * @}
  */


/** @defgroup DMA_data_transfer_direction   DMA 数据传输方向
  * @{
  */
/** @brief 外设到存储器（P2M，如串口接收 RX、ADC 采集） */
#define DMA_DIR_PeripheralToMemory        ((uint32_t)0x00000000)
/** @brief 存储器到外设（M2P，如串口发送 TX） */
#define DMA_DIR_MemoryToPeripheral        ((uint32_t)0x00000040)
/** @brief 存储器到存储器（M2M，仅 DMA2 支持，需开启 FIFO 模式） */
#define DMA_DIR_MemoryToMemory            ((uint32_t)0x00000080)

#define IS_DMA_DIRECTION(DIRECTION) (((DIRECTION) == DMA_DIR_PeripheralToMemory ) || \
                                     ((DIRECTION) == DMA_DIR_MemoryToPeripheral)  || \
                                     ((DIRECTION) == DMA_DIR_MemoryToMemory))
/**
  * @}
  */


/** @defgroup DMA_data_buffer_size   DMA 传输数据量范围
  * @{
  */
#define IS_DMA_BUFFER_SIZE(SIZE) (((SIZE) >= 0x1) && ((SIZE) < 0x10000))
/**
  * @}
  */


/** @defgroup DMA_peripheral_incremented_mode   DMA 外设地址自增模式
  * @{
  */
/** @brief 使能外设地址自增（M2M 拷贝或连续外设地址） */
#define DMA_PeripheralInc_Enable          ((uint32_t)0x00000200)
/** @brief 禁用外设地址自增（固定读写单个外设 DR 寄存器，最常用） */
#define DMA_PeripheralInc_Disable         ((uint32_t)0x00000000)

#define IS_DMA_PERIPHERAL_INC_STATE(STATE) (((STATE) == DMA_PeripheralInc_Enable) || \
                                            ((STATE) == DMA_PeripheralInc_Disable))
/**
  * @}
  */


/** @defgroup DMA_memory_incremented_mode   DMA 存储器地址自增模式
  * @{
  */
/** @brief 使能存储器地址自增（顺序读写数组缓冲区，最常用） */
#define DMA_MemoryInc_Enable              ((uint32_t)0x00000400)
/** @brief 禁用存储器地址自增（固定访问单一变量地址） */
#define DMA_MemoryInc_Disable             ((uint32_t)0x00000000)

#define IS_DMA_MEMORY_INC_STATE(STATE) (((STATE) == DMA_MemoryInc_Enable) || \
                                        ((STATE) == DMA_MemoryInc_Disable))
/**
  * @}
  */


/** @defgroup DMA_peripheral_data_size   DMA 外设数据宽度
  * @{
  */
/** @brief 8 位字节（串口、I2C、8 位 SPI 等） */
#define DMA_PeripheralDataSize_Byte       ((uint32_t)0x00000000)
/** @brief 16 位半字（ADC 转换数据、16 位定时器/SPI 等） */
#define DMA_PeripheralDataSize_HalfWord   ((uint32_t)0x00000800)
/** @brief 32 位字 */
#define DMA_PeripheralDataSize_Word       ((uint32_t)0x00001000)

#define IS_DMA_PERIPHERAL_DATA_SIZE(SIZE) (((SIZE) == DMA_PeripheralDataSize_Byte)  || \
                                           ((SIZE) == DMA_PeripheralDataSize_HalfWord) || \
                                           ((SIZE) == DMA_PeripheralDataSize_Word))
/**
  * @}
  */


/** @defgroup DMA_memory_data_size   DMA 存储器数据宽度
  * @{
  */
/** @brief 8 位字节（uint8_t 数组） */
#define DMA_MemoryDataSize_Byte           ((uint32_t)0x00000000)
/** @brief 16 位半字（uint16_t 数组） */
#define DMA_MemoryDataSize_HalfWord       ((uint32_t)0x00002000)
/** @brief 32 位字（uint32_t 数组） */
#define DMA_MemoryDataSize_Word           ((uint32_t)0x00004000)

#define IS_DMA_MEMORY_DATA_SIZE(SIZE) (((SIZE) == DMA_MemoryDataSize_Byte)  || \
                                       ((SIZE) == DMA_MemoryDataSize_HalfWord) || \
                                       ((SIZE) == DMA_MemoryDataSize_Word ))
/**
  * @}
  */


/** @defgroup DMA_circular_normal_mode   DMA 传输模式（正常/循环）
  * @{
  */
/** @brief 正常单次模式（计数器减至 0 后自动停止） */
#define DMA_Mode_Normal                   ((uint32_t)0x00000000)
/** @brief 循环缓冲模式（计数器归零后自动重载，M2M 模式下禁止使用） */
#define DMA_Mode_Circular                 ((uint32_t)0x00000100)

#define IS_DMA_MODE(MODE) (((MODE) == DMA_Mode_Normal ) || \
                           ((MODE) == DMA_Mode_Circular))
/**
  * @}
  */


/** @defgroup DMA_priority_level   DMA 软件仲裁优先级
  * @{
  */
/** @brief 低优先级 */
#define DMA_Priority_Low                  ((uint32_t)0x00000000)
/** @brief 中优先级 */
#define DMA_Priority_Medium               ((uint32_t)0x00010000)
/** @brief 高优先级 */
#define DMA_Priority_High                 ((uint32_t)0x00020000)
/** @brief 非常高优先级 */
#define DMA_Priority_VeryHigh             ((uint32_t)0x00030000)

#define IS_DMA_PRIORITY(PRIORITY) (((PRIORITY) == DMA_Priority_Low )   || \
                                   ((PRIORITY) == DMA_Priority_Medium) || \
                                   ((PRIORITY) == DMA_Priority_High)   || \
                                   ((PRIORITY) == DMA_Priority_VeryHigh))
/**
  * @}
  */


/** @defgroup DMA_fifo_direct_mode   DMA FIFO / 直接模式
  * @{
  */
/** @brief 禁用 FIFO（直接模式，M2M 模式下不可用） */
#define DMA_FIFOMode_Disable              ((uint32_t)0x00000000)
/** @brief 使能 FIFO 模式（支持突发传输与数据宽度解耦） */
#define DMA_FIFOMode_Enable               ((uint32_t)0x00000004)

#define IS_DMA_FIFO_MODE_STATE(STATE) (((STATE) == DMA_FIFOMode_Disable ) || \
                                       ((STATE) == DMA_FIFOMode_Enable))
/**
  * @}
  */


/** @defgroup DMA_fifo_threshold_level   DMA FIFO 阈值水位
  * @{
  */
/** @brief FIFO 阈值：1/4 满 */
#define DMA_FIFOThreshold_1QuarterFull    ((uint32_t)0x00000000)
/** @brief FIFO 阈值：1/2 满 */
#define DMA_FIFOThreshold_HalfFull        ((uint32_t)0x00000001)
/** @brief FIFO 阈值：3/4 满 */
#define DMA_FIFOThreshold_3QuartersFull   ((uint32_t)0x00000002)
/** @brief FIFO 阈值：全满 */
#define DMA_FIFOThreshold_Full            ((uint32_t)0x00000003)

#define IS_DMA_FIFO_THRESHOLD(THRESHOLD) (((THRESHOLD) == DMA_FIFOThreshold_1QuarterFull ) || \
                                          ((THRESHOLD) == DMA_FIFOThreshold_HalfFull)      || \
                                          ((THRESHOLD) == DMA_FIFOThreshold_3QuartersFull) || \
                                          ((THRESHOLD) == DMA_FIFOThreshold_Full))
/**
  * @}
  */


/** @defgroup DMA_memory_burst   DMA 存储器突发传输长度
  * @{
  */
/** @brief 单次传输（无突发） */
#define DMA_MemoryBurst_Single            ((uint32_t)0x00000000)
/** @brief 4 拍递增突发传输（INC4） */
#define DMA_MemoryBurst_INC4              ((uint32_t)0x00800000)
/** @brief 8 拍递增突发传输（INC8） */
#define DMA_MemoryBurst_INC8              ((uint32_t)0x01000000)
/** @brief 16 拍递增突发传输（INC16） */
#define DMA_MemoryBurst_INC16             ((uint32_t)0x01800000)

#define IS_DMA_MEMORY_BURST(BURST) (((BURST) == DMA_MemoryBurst_Single) || \
                                    ((BURST) == DMA_MemoryBurst_INC4)  || \
                                    ((BURST) == DMA_MemoryBurst_INC8)  || \
                                    ((BURST) == DMA_MemoryBurst_INC16))
/**
  * @}
  */


/** @defgroup DMA_peripheral_burst   DMA 外设突发传输长度
  * @{
  */
/** @brief 单次传输（无突发） */
#define DMA_PeripheralBurst_Single        ((uint32_t)0x00000000)
/** @brief 4 拍递增突发传输（INC4） */
#define DMA_PeripheralBurst_INC4          ((uint32_t)0x00200000)
/** @brief 8 拍递增突发传输（INC8） */
#define DMA_PeripheralBurst_INC8          ((uint32_t)0x00400000)
/** @brief 16 拍递增突发传输（INC16） */
#define DMA_PeripheralBurst_INC16         ((uint32_t)0x00600000)

#define IS_DMA_PERIPHERAL_BURST(BURST) (((BURST) == DMA_PeripheralBurst_Single) || \
                                        ((BURST) == DMA_PeripheralBurst_INC4)  || \
                                        ((BURST) == DMA_PeripheralBurst_INC8)  || \
                                        ((BURST) == DMA_PeripheralBurst_INC16))
/**
  * @}
  */


/** @defgroup DMA_fifo_status_level   DMA FIFO 当前填充状态
  * @{
  */
/** @brief FIFO 状态：少于 1/4 满 */
#define DMA_FIFOStatus_Less1QuarterFull   ((uint32_t)0x00000000 << 3)
/** @brief FIFO 状态：1/4 满 ~ 1/2 满 */
#define DMA_FIFOStatus_1QuarterFull       ((uint32_t)0x00000001 << 3)
/** @brief FIFO 状态：1/2 满 ~ 3/4 满 */
#define DMA_FIFOStatus_HalfFull           ((uint32_t)0x00000002 << 3)
/** @brief FIFO 状态：3/4 满 ~ 全满 */
#define DMA_FIFOStatus_3QuartersFull      ((uint32_t)0x00000003 << 3)
/** @brief FIFO 状态：空 */
#define DMA_FIFOStatus_Empty              ((uint32_t)0x00000004 << 3)
/** @brief FIFO 状态：满 */
#define DMA_FIFOStatus_Full               ((uint32_t)0x00000005 << 3)

#define IS_DMA_FIFO_STATUS(STATUS) (((STATUS) == DMA_FIFOStatus_Less1QuarterFull ) || \
                                    ((STATUS) == DMA_FIFOStatus_HalfFull)          || \
                                    ((STATUS) == DMA_FIFOStatus_1QuarterFull)      || \
                                    ((STATUS) == DMA_FIFOStatus_3QuartersFull)     || \
                                    ((STATUS) == DMA_FIFOStatus_Full)              || \
                                    ((STATUS) == DMA_FIFOStatus_Empty))
/**
  * @}
  */

/** @defgroup DMA_flags_definition   DMA 状态标志位定义
  * @{
  */
#define DMA_FLAG_FEIF0                    ((uint32_t)0x10800001)
#define DMA_FLAG_DMEIF0                   ((uint32_t)0x10800004)
#define DMA_FLAG_TEIF0                    ((uint32_t)0x10000008)
#define DMA_FLAG_HTIF0                    ((uint32_t)0x10000010)
#define DMA_FLAG_TCIF0                    ((uint32_t)0x10000020)
#define DMA_FLAG_FEIF1                    ((uint32_t)0x10000040)
#define DMA_FLAG_DMEIF1                   ((uint32_t)0x10000100)
#define DMA_FLAG_TEIF1                    ((uint32_t)0x10000200)
#define DMA_FLAG_HTIF1                    ((uint32_t)0x10000400)
#define DMA_FLAG_TCIF1                    ((uint32_t)0x10000800)
#define DMA_FLAG_FEIF2                    ((uint32_t)0x10010000)
#define DMA_FLAG_DMEIF2                   ((uint32_t)0x10040000)
#define DMA_FLAG_TEIF2                    ((uint32_t)0x10080000)
#define DMA_FLAG_HTIF2                    ((uint32_t)0x10100000)
#define DMA_FLAG_TCIF2                    ((uint32_t)0x10200000)
#define DMA_FLAG_FEIF3                    ((uint32_t)0x10400000)
#define DMA_FLAG_DMEIF3                   ((uint32_t)0x11000000)
#define DMA_FLAG_TEIF3                    ((uint32_t)0x12000000)
#define DMA_FLAG_HTIF3                    ((uint32_t)0x14000000)
#define DMA_FLAG_TCIF3                    ((uint32_t)0x18000000)
#define DMA_FLAG_FEIF4                    ((uint32_t)0x20000001)
#define DMA_FLAG_DMEIF4                   ((uint32_t)0x20000004)
#define DMA_FLAG_TEIF4                    ((uint32_t)0x20000008)
#define DMA_FLAG_HTIF4                    ((uint32_t)0x20000010)
#define DMA_FLAG_TCIF4                    ((uint32_t)0x20000020)
#define DMA_FLAG_FEIF5                    ((uint32_t)0x20000040)
#define DMA_FLAG_DMEIF5                   ((uint32_t)0x20000100)
#define DMA_FLAG_TEIF5                    ((uint32_t)0x20000200)
#define DMA_FLAG_HTIF5                    ((uint32_t)0x20000400)
#define DMA_FLAG_TCIF5                    ((uint32_t)0x20000800)
#define DMA_FLAG_FEIF6                    ((uint32_t)0x20010000)
#define DMA_FLAG_DMEIF6                   ((uint32_t)0x20040000)
#define DMA_FLAG_TEIF6                    ((uint32_t)0x20080000)
#define DMA_FLAG_HTIF6                    ((uint32_t)0x20100000)
#define DMA_FLAG_TCIF6                    ((uint32_t)0x20200000)
#define DMA_FLAG_FEIF7                    ((uint32_t)0x20400000)
#define DMA_FLAG_DMEIF7                   ((uint32_t)0x21000000)
#define DMA_FLAG_TEIF7                    ((uint32_t)0x22000000)
#define DMA_FLAG_HTIF7                    ((uint32_t)0x24000000)
#define DMA_FLAG_TCIF7                    ((uint32_t)0x28000000)

#define IS_DMA_CLEAR_FLAG(FLAG) ((((FLAG) & 0x30000000) != 0x30000000) && (((FLAG) & 0x30000000) != 0) && \
                                 (((FLAG) & 0xC002F082) == 0x00) && ((FLAG) != 0x00))

#define IS_DMA_GET_FLAG(FLAG) (((FLAG) == DMA_FLAG_TCIF0)  || ((FLAG) == DMA_FLAG_HTIF0)  || \
                               ((FLAG) == DMA_FLAG_TEIF0)  || ((FLAG) == DMA_FLAG_DMEIF0) || \
                               ((FLAG) == DMA_FLAG_FEIF0)  || ((FLAG) == DMA_FLAG_TCIF1)  || \
                               ((FLAG) == DMA_FLAG_HTIF1)  || ((FLAG) == DMA_FLAG_TEIF1)  || \
                               ((FLAG) == DMA_FLAG_DMEIF1) || ((FLAG) == DMA_FLAG_FEIF1)  || \
                               ((FLAG) == DMA_FLAG_TCIF2)  || ((FLAG) == DMA_FLAG_HTIF2)  || \
                               ((FLAG) == DMA_FLAG_TEIF2)  || ((FLAG) == DMA_FLAG_DMEIF2) || \
                               ((FLAG) == DMA_FLAG_FEIF2)  || ((FLAG) == DMA_FLAG_TCIF3)  || \
                               ((FLAG) == DMA_FLAG_HTIF3)  || ((FLAG) == DMA_FLAG_TEIF3)  || \
                               ((FLAG) == DMA_FLAG_DMEIF3) || ((FLAG) == DMA_FLAG_FEIF3)  || \
                               ((FLAG) == DMA_FLAG_TCIF4)  || ((FLAG) == DMA_FLAG_HTIF4)  || \
                               ((FLAG) == DMA_FLAG_TEIF4)  || ((FLAG) == DMA_FLAG_DMEIF4) || \
                               ((FLAG) == DMA_FLAG_FEIF4)  || ((FLAG) == DMA_FLAG_TCIF5)  || \
                               ((FLAG) == DMA_FLAG_HTIF5)  || ((FLAG) == DMA_FLAG_TEIF5)  || \
                               ((FLAG) == DMA_FLAG_DMEIF5) || ((FLAG) == DMA_FLAG_FEIF5)  || \
                               ((FLAG) == DMA_FLAG_TCIF6)  || ((FLAG) == DMA_FLAG_HTIF6)  || \
                               ((FLAG) == DMA_FLAG_TEIF6)  || ((FLAG) == DMA_FLAG_DMEIF6) || \
                               ((FLAG) == DMA_FLAG_FEIF6)  || ((FLAG) == DMA_FLAG_TCIF7)  || \
                               ((FLAG) == DMA_FLAG_HTIF7)  || ((FLAG) == DMA_FLAG_TEIF7)  || \
                               ((FLAG) == DMA_FLAG_DMEIF7) || ((FLAG) == DMA_FLAG_FEIF7))
/**
  * @}
  */


/** @defgroup DMA_interrupt_enable_definitions   DMA 中断使能位定义
  * @{
  */
/** @brief 传输完成中断（Transfer Complete） */
#define DMA_IT_TC                         ((uint32_t)0x00000010)
/** @brief 半传输完成中断（Half Transfer） */
#define DMA_IT_HT                         ((uint32_t)0x00000008)
/** @brief 传输错误中断（Transfer Error） */
#define DMA_IT_TE                         ((uint32_t)0x00000004)
/** @brief 直接模式错误中断（Direct Mode Error） */
#define DMA_IT_DME                        ((uint32_t)0x00000002)
/** @brief FIFO 错误中断（FIFO Error） */
#define DMA_IT_FE                         ((uint32_t)0x00000080)

#define IS_DMA_CONFIG_IT(IT) ((((IT) & 0xFFFFFF61) == 0x00) && ((IT) != 0x00))
/**
  * @}
  */


/** @defgroup DMA_interrupts_definitions   DMA 数据流中断标志定义
  * @{
  */
#define DMA_IT_FEIF0                      ((uint32_t)0x90000001)
#define DMA_IT_DMEIF0                     ((uint32_t)0x10001004)
#define DMA_IT_TEIF0                      ((uint32_t)0x10002008)
#define DMA_IT_HTIF0                      ((uint32_t)0x10004010)
#define DMA_IT_TCIF0                      ((uint32_t)0x10008020)
#define DMA_IT_FEIF1                      ((uint32_t)0x90000040)
#define DMA_IT_DMEIF1                     ((uint32_t)0x10001100)
#define DMA_IT_TEIF1                      ((uint32_t)0x10002200)
#define DMA_IT_HTIF1                      ((uint32_t)0x10004400)
#define DMA_IT_TCIF1                      ((uint32_t)0x10008800)
#define DMA_IT_FEIF2                      ((uint32_t)0x90010000)
#define DMA_IT_DMEIF2                     ((uint32_t)0x10041000)
#define DMA_IT_TEIF2                      ((uint32_t)0x10082000)
#define DMA_IT_HTIF2                      ((uint32_t)0x10104000)
#define DMA_IT_TCIF2                      ((uint32_t)0x10208000)
#define DMA_IT_FEIF3                      ((uint32_t)0x90400000)
#define DMA_IT_DMEIF3                     ((uint32_t)0x11001000)
#define DMA_IT_TEIF3                      ((uint32_t)0x12002000)
#define DMA_IT_HTIF3                      ((uint32_t)0x14004000)
#define DMA_IT_TCIF3                      ((uint32_t)0x18008000)
#define DMA_IT_FEIF4                      ((uint32_t)0xA0000001)
#define DMA_IT_DMEIF4                     ((uint32_t)0x20001004)
#define DMA_IT_TEIF4                      ((uint32_t)0x20002008)
#define DMA_IT_HTIF4                      ((uint32_t)0x20004010)
#define DMA_IT_TCIF4                      ((uint32_t)0x20008020)
#define DMA_IT_FEIF5                      ((uint32_t)0xA0000040)
#define DMA_IT_DMEIF5                     ((uint32_t)0x20001100)
#define DMA_IT_TEIF5                      ((uint32_t)0x20002200)
#define DMA_IT_HTIF5                      ((uint32_t)0x20004400)
#define DMA_IT_TCIF5                      ((uint32_t)0x20008800)
#define DMA_IT_FEIF6                      ((uint32_t)0xA0010000)
#define DMA_IT_DMEIF6                     ((uint32_t)0x20041000)
#define DMA_IT_TEIF6                      ((uint32_t)0x20082000)
#define DMA_IT_HTIF6                      ((uint32_t)0x20104000)
#define DMA_IT_TCIF6                      ((uint32_t)0x20208000)
#define DMA_IT_FEIF7                      ((uint32_t)0xA0400000)
#define DMA_IT_DMEIF7                     ((uint32_t)0x21001000)
#define DMA_IT_TEIF7                      ((uint32_t)0x22002000)
#define DMA_IT_HTIF7                      ((uint32_t)0x24004000)
#define DMA_IT_TCIF7                      ((uint32_t)0x28008000)

#define IS_DMA_CLEAR_IT(IT) ((((IT) & 0x30000000) != 0x30000000) && \
                             (((IT) & 0x30000000) != 0) && ((IT) != 0x00) && \
                             (((IT) & 0x40820082) == 0x00))

#define IS_DMA_GET_IT(IT) (((IT) == DMA_IT_TCIF0) || ((IT) == DMA_IT_HTIF0)  || \
                           ((IT) == DMA_IT_TEIF0) || ((IT) == DMA_IT_DMEIF0) || \
                           ((IT) == DMA_IT_FEIF0) || ((IT) == DMA_IT_TCIF1)  || \
                           ((IT) == DMA_IT_HTIF1) || ((IT) == DMA_IT_TEIF1)  || \
                           ((IT) == DMA_IT_DMEIF1)|| ((IT) == DMA_IT_FEIF1)  || \
                           ((IT) == DMA_IT_TCIF2) || ((IT) == DMA_IT_HTIF2)  || \
                           ((IT) == DMA_IT_TEIF2) || ((IT) == DMA_IT_DMEIF2) || \
                           ((IT) == DMA_IT_FEIF2) || ((IT) == DMA_IT_TCIF3)  || \
                           ((IT) == DMA_IT_HTIF3) || ((IT) == DMA_IT_TEIF3)  || \
                           ((IT) == DMA_IT_DMEIF3)|| ((IT) == DMA_IT_FEIF3)  || \
                           ((IT) == DMA_IT_TCIF4) || ((IT) == DMA_IT_HTIF4)  || \
                           ((IT) == DMA_IT_TEIF4) || ((IT) == DMA_IT_DMEIF4) || \
                           ((IT) == DMA_IT_FEIF4) || ((IT) == DMA_IT_TCIF5)  || \
                           ((IT) == DMA_IT_HTIF5) || ((IT) == DMA_IT_TEIF5)  || \
                           ((IT) == DMA_IT_DMEIF5)|| ((IT) == DMA_IT_FEIF5)  || \
                           ((IT) == DMA_IT_TCIF6) || ((IT) == DMA_IT_HTIF6)  || \
                           ((IT) == DMA_IT_TEIF6) || ((IT) == DMA_IT_DMEIF6) || \
                           ((IT) == DMA_IT_FEIF6) || ((IT) == DMA_IT_TCIF7)  || \
                           ((IT) == DMA_IT_HTIF7) || ((IT) == DMA_IT_TEIF7)  || \
                           ((IT) == DMA_IT_DMEIF7)|| ((IT) == DMA_IT_FEIF7))
/**
  * @}
  */


/** @defgroup DMA_peripheral_increment_offset   DMA 外设地址自增偏移量
  * @{
  */
/** @brief 外设地址偏移量由 PSIZE 决定 */
#define DMA_PINCOS_Psize                  ((uint32_t)0x00000000)
/** @brief 外设地址固定按字（32 位 / 4 字节）对齐递增 */
#define DMA_PINCOS_WordAligned            ((uint32_t)0x00008000)

#define IS_DMA_PINCOS_SIZE(SIZE) (((SIZE) == DMA_PINCOS_Psize) || \
                                  ((SIZE) == DMA_PINCOS_WordAligned))
/**
  * @}
  */


/** @defgroup DMA_flow_controller_definitions   DMA 流控器选择
  * @{
  */
/** @brief DMA 自身作为流控器（由 NDTR 计数器决定传输长度） */
#define DMA_FlowCtrl_Memory               ((uint32_t)0x00000000)
/** @brief 外设作为流控器（如 SDIO） */
#define DMA_FlowCtrl_Peripheral           ((uint32_t)0x00000020)

#define IS_DMA_FLOW_CTRL(CTRL) (((CTRL) == DMA_FlowCtrl_Memory) || \
                                ((CTRL) == DMA_FlowCtrl_Peripheral))
/**
  * @}
  */


/** @defgroup DMA_memory_targets_definitions   DMA 双缓冲目标存储器
  * @{
  */
/** @brief 选择存储器 0 作为当前目标缓冲区 */
#define DMA_Memory_0                      ((uint32_t)0x00000000)
/** @brief 选择存储器 1 作为当前目标缓冲区 */
#define DMA_Memory_1                      ((uint32_t)0x00080000)

#define IS_DMA_CURRENT_MEM(MEM) (((MEM) == DMA_Memory_0) || ((MEM) == DMA_Memory_1))
/**
  * @}
  */

/**
  * @}
  */

/* 导出宏 ----------------------------------------------------------------------*/
/* 导出函数 --------------------------------------------------------------------*/

/* 将 DMA 配置恢复为默认复位状态的函数 ***************************************/
void DMA_DeInit(DMA_Stream_TypeDef* DMAy_Streamx);

/* 初始化与基本配置函数 *******************************************************/
void DMA_Init(DMA_Stream_TypeDef* DMAy_Streamx, DMA_InitTypeDef* DMA_InitStruct);
void DMA_StructInit(DMA_InitTypeDef* DMA_InitStruct);
void DMA_Cmd(DMA_Stream_TypeDef* DMAy_Streamx, FunctionalState NewState);

/* 可选配置函数（外设自增偏移与流控器） ***************************************/
void DMA_PeriphIncOffsetSizeConfig(DMA_Stream_TypeDef* DMAy_Streamx, uint32_t DMA_Pincos);
void DMA_FlowControllerConfig(DMA_Stream_TypeDef* DMAy_Streamx, uint32_t DMA_FlowCtrl);

/* 数据计数器操作函数 *********************************************************/
void DMA_SetCurrDataCounter(DMA_Stream_TypeDef* DMAy_Streamx, uint16_t Counter);
uint16_t DMA_GetCurrDataCounter(DMA_Stream_TypeDef* DMAy_Streamx);

/* 双缓冲模式函数 *************************************************************/
void DMA_DoubleBufferModeConfig(DMA_Stream_TypeDef* DMAy_Streamx, uint32_t Memory1BaseAddr,
                                uint32_t DMA_CurrentMemory);
void DMA_DoubleBufferModeCmd(DMA_Stream_TypeDef* DMAy_Streamx, FunctionalState NewState);
void DMA_MemoryTargetConfig(DMA_Stream_TypeDef* DMAy_Streamx, uint32_t MemoryBaseAddr,
                            uint32_t DMA_MemoryTarget);
uint32_t DMA_GetCurrentMemoryTarget(DMA_Stream_TypeDef* DMAy_Streamx);

/* 中断与标志位管理函数 *******************************************************/
FunctionalState DMA_GetCmdStatus(DMA_Stream_TypeDef* DMAy_Streamx);
uint32_t DMA_GetFIFOStatus(DMA_Stream_TypeDef* DMAy_Streamx);
FlagStatus DMA_GetFlagStatus(DMA_Stream_TypeDef* DMAy_Streamx, uint32_t DMA_FLAG);
void DMA_ClearFlag(DMA_Stream_TypeDef* DMAy_Streamx, uint32_t DMA_FLAG);
void DMA_ITConfig(DMA_Stream_TypeDef* DMAy_Streamx, uint32_t DMA_IT, FunctionalState NewState);
ITStatus DMA_GetITStatus(DMA_Stream_TypeDef* DMAy_Streamx, uint32_t DMA_IT);
void DMA_ClearITPendingBit(DMA_Stream_TypeDef* DMAy_Streamx, uint32_t DMA_IT);

#ifdef __cplusplus
}
#endif

#endif /*__STM32F4xx_DMA_H */

/**
  * @}
  */

/**
  * @}
  */


/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
