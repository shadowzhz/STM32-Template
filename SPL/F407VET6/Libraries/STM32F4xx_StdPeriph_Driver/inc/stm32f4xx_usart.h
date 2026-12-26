/**
  ******************************************************************************
  * @file    stm32f4xx_usart.h
  * @author  MCD Application Team
  * @version V1.8.0
  * @date    04-November-2016
  * @brief   本文件包含 USART 固件库的所有函数原型。
  * @note    STM32F407VET6 总线归属：
  *          - USART1、USART6 挂载在 APB2（最高 84MHz）；
  *          - USART2、USART3、UART4、UART5 挂载在 APB1（最高 42MHz）。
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
#ifndef __STM32F4xx_USART_H
#define __STM32F4xx_USART_H

#ifdef __cplusplus
 extern "C" {
#endif

/* 头文件包含 ------------------------------------------------------------------*/
#include "stm32f4xx.h"

/** @addtogroup STM32F4xx_StdPeriph_Driver   STM32F4xx 标准外设驱动
  * @{
  */

/** @addtogroup USART   USART 驱动模块
  * @{
  */

/* 导出类型 --------------------------------------------------------------------*/

/**
  * @brief  USART 初始化结构体定义
  */

typedef struct
{
  uint32_t USART_BaudRate;            /*!< 配置 USART 通信波特率。
                                           波特率按如下公式计算：
                                            - IntegerDivider = ((PCLKx) / (8 * (OVR8+1) * (USART_InitStruct->USART_BaudRate)))
                                            - FractionalDivider = ((IntegerDivider - ((u32) IntegerDivider)) * 8 * (OVR8+1)) + 0.5
                                           其中 OVR8 为 CR1 寄存器中的 8 倍过采样控制位。
                                           USART1/6 使用 APB2 时钟（84MHz），其余使用 APB1 时钟（42MHz）。 */

  uint16_t USART_WordLength;          /*!< 指定帧中发送或接收的数据位长度（8 位或 9 位）。
                                           取值参考 @ref USART_Word_Length */

  uint16_t USART_StopBits;            /*!< 指定停止位数量（1 / 0.5 / 2 / 1.5 位）。
                                           取值参考 @ref USART_Stop_Bits */

  uint16_t USART_Parity;              /*!< 指定奇偶校验模式（无 / 偶校验 / 奇校验）。
                                           取值参考 @ref USART_Parity
                                           @note 使能校验时，硬件计算出的校验位会插入到数据的最高位（MSB）：
                                                 9 位字长时占用第 9 位，8 位字长时占用第 8 位。 */

  uint16_t USART_Mode;                /*!< 指定使能发送（Tx）或接收（Rx）模式（可按位或组合）。
                                           取值参考 @ref USART_Mode */

  uint16_t USART_HardwareFlowControl; /*!< 指定是否使能硬件流控制（RTS/CTS）。
                                           取值参考 @ref USART_Hardware_Flow_Control */
} USART_InitTypeDef;

/**
  * @brief  USART 同步时钟初始化结构体定义
  */

typedef struct
{

  uint16_t USART_Clock;   /*!< 指定是否使能 USART 同步时钟输出。
                               取值参考 @ref USART_Clock */

  uint16_t USART_CPOL;    /*!< 指定同步串行时钟的空闲极性。
                               取值参考 @ref USART_Clock_Polarity */

  uint16_t USART_CPHA;    /*!< 指定数据采样的时钟边沿相位。
                               取值参考 @ref USART_Clock_Phase */

  uint16_t USART_LastBit; /*!< 指定同步模式下最后一个数据位（MSB）对应的时钟脉冲是否输出到 SCLK 引脚。
                               取值参考 @ref USART_Last_Bit */
} USART_ClockInitTypeDef;

/* 导出常量 --------------------------------------------------------------------*/

/** @defgroup USART_Exported_Constants   USART 导出常量
  * @{
  */

#define IS_USART_ALL_PERIPH(PERIPH) (((PERIPH) == USART1) || \
                                     ((PERIPH) == USART2) || \
                                     ((PERIPH) == USART3) || \
                                     ((PERIPH) == UART4)  || \
                                     ((PERIPH) == UART5)  || \
                                     ((PERIPH) == USART6) || \
                                     ((PERIPH) == UART7)  || \
                                     ((PERIPH) == UART8)  || \
                                     ((PERIPH) == UART9)  || \
                                     ((PERIPH) == UART10))

#define IS_USART_1236_PERIPH(PERIPH) (((PERIPH) == USART1) || \
                                      ((PERIPH) == USART2) || \
                                      ((PERIPH) == USART3) || \
                                      ((PERIPH) == USART6))

/** @defgroup USART_Word_Length   USART 数据字长
  * @{
  */

/** @brief 8 位数据字长 */
#define USART_WordLength_8b                  ((uint16_t)0x0000)
/** @brief 9 位数据字长（开启奇偶校验时通常使用 9 位以保留 8 位有效数据） */
#define USART_WordLength_9b                  ((uint16_t)0x1000)

#define IS_USART_WORD_LENGTH(LENGTH) (((LENGTH) == USART_WordLength_8b) || \
                                      ((LENGTH) == USART_WordLength_9b))
/**
  * @}
  */

/** @defgroup USART_Stop_Bits   USART 停止位
  * @{
  */

/** @brief 1 位停止位 */
#define USART_StopBits_1                     ((uint16_t)0x0000)
/** @brief 0.5 位停止位 */
#define USART_StopBits_0_5                   ((uint16_t)0x1000)
/** @brief 2 位停止位 */
#define USART_StopBits_2                     ((uint16_t)0x2000)
/** @brief 1.5 位停止位 */
#define USART_StopBits_1_5                   ((uint16_t)0x3000)
#define IS_USART_STOPBITS(STOPBITS) (((STOPBITS) == USART_StopBits_1) || \
                                     ((STOPBITS) == USART_StopBits_0_5) || \
                                     ((STOPBITS) == USART_StopBits_2) || \
                                     ((STOPBITS) == USART_StopBits_1_5))
/**
  * @}
  */

/** @defgroup USART_Parity   USART 奇偶校验
  * @{
  */

/** @brief 无奇偶校验 */
#define USART_Parity_No                      ((uint16_t)0x0000)
/** @brief 偶校验 */
#define USART_Parity_Even                    ((uint16_t)0x0400)
/** @brief 奇校验 */
#define USART_Parity_Odd                     ((uint16_t)0x0600)
#define IS_USART_PARITY(PARITY) (((PARITY) == USART_Parity_No) || \
                                 ((PARITY) == USART_Parity_Even) || \
                                 ((PARITY) == USART_Parity_Odd))
/**
  * @}
  */

/** @defgroup USART_Mode   USART 收发模式
  * @{
  */

/** @brief 使能接收（RX） */
#define USART_Mode_Rx                        ((uint16_t)0x0004)
/** @brief 使能发送（TX） */
#define USART_Mode_Tx                        ((uint16_t)0x0008)
#define IS_USART_MODE(MODE) ((((MODE) & (uint16_t)0xFFF3) == 0x00) && ((MODE) != (uint16_t)0x00))
/**
  * @}
  */

/** @defgroup USART_Hardware_Flow_Control   USART 硬件流控制
  * @{
  */
/** @brief 不使用硬件流控制 */
#define USART_HardwareFlowControl_None       ((uint16_t)0x0000)
/** @brief 仅使能 RTS 流控制 */
#define USART_HardwareFlowControl_RTS        ((uint16_t)0x0100)
/** @brief 仅使能 CTS 流控制 */
#define USART_HardwareFlowControl_CTS        ((uint16_t)0x0200)
/** @brief 同时使能 RTS 和 CTS 流控制 */
#define USART_HardwareFlowControl_RTS_CTS    ((uint16_t)0x0300)
#define IS_USART_HARDWARE_FLOW_CONTROL(CONTROL)\
                              (((CONTROL) == USART_HardwareFlowControl_None) || \
                               ((CONTROL) == USART_HardwareFlowControl_RTS) || \
                               ((CONTROL) == USART_HardwareFlowControl_CTS) || \
                               ((CONTROL) == USART_HardwareFlowControl_RTS_CTS))
/**
  * @}
  */

/** @defgroup USART_Clock   USART 同步时钟使能
  * @{
  */
/** @brief 禁用同步时钟输出 */
#define USART_Clock_Disable                  ((uint16_t)0x0000)
/** @brief 使能同步时钟输出 */
#define USART_Clock_Enable                   ((uint16_t)0x0800)
#define IS_USART_CLOCK(CLOCK) (((CLOCK) == USART_Clock_Disable) || \
                               ((CLOCK) == USART_Clock_Enable))
/**
  * @}
  */

/** @defgroup USART_Clock_Polarity   USART 同步时钟极性
  * @{
  */

/** @brief 空闲状态时钟为低电平 */
#define USART_CPOL_Low                       ((uint16_t)0x0000)
/** @brief 空闲状态时钟为高电平 */
#define USART_CPOL_High                      ((uint16_t)0x0400)
#define IS_USART_CPOL(CPOL) (((CPOL) == USART_CPOL_Low) || ((CPOL) == USART_CPOL_High))

/**
  * @}
  */

/** @defgroup USART_Clock_Phase   USART 同步时钟相位
  * @{
  */

/** @brief 第 1 个时钟边沿采样 */
#define USART_CPHA_1Edge                     ((uint16_t)0x0000)
/** @brief 第 2 个时钟边沿采样 */
#define USART_CPHA_2Edge                     ((uint16_t)0x0200)
#define IS_USART_CPHA(CPHA) (((CPHA) == USART_CPHA_1Edge) || ((CPHA) == USART_CPHA_2Edge))

/**
  * @}
  */

/** @defgroup USART_Last_Bit   USART 末位时钟脉冲控制
  * @{
  */

/** @brief 不输出最后一位数据的时钟脉冲 */
#define USART_LastBit_Disable                ((uint16_t)0x0000)
/** @brief 输出最后一位数据的时钟脉冲 */
#define USART_LastBit_Enable                 ((uint16_t)0x0100)
#define IS_USART_LASTBIT(LASTBIT) (((LASTBIT) == USART_LastBit_Disable) || \
                                   ((LASTBIT) == USART_LastBit_Enable))
/**
  * @}
  */

/** @defgroup USART_Interrupt_definition   USART 中断源定义
  * @{
  */

/** @brief 奇偶校验错误中断 */
#define USART_IT_PE                          ((uint16_t)0x0028)
/** @brief 发送数据寄存器空中断 */
#define USART_IT_TXE                         ((uint16_t)0x0727)
/** @brief 发送完成中断 */
#define USART_IT_TC                          ((uint16_t)0x0626)
/** @brief 接收数据寄存器非空中断 */
#define USART_IT_RXNE                        ((uint16_t)0x0525)
/** @brief 过载错误中断（RXNEIE 置位时产生） */
#define USART_IT_ORE_RX                      ((uint16_t)0x0325)
/** @brief 总线空闲中断（常配合 DMA 实现不定长帧接收） */
#define USART_IT_IDLE                        ((uint16_t)0x0424)
/** @brief LIN 断开检测中断 */
#define USART_IT_LBD                         ((uint16_t)0x0846)
/** @brief CTS 硬件流控变化中断 */
#define USART_IT_CTS                         ((uint16_t)0x096A)
/** @brief 错误中断总使能（多缓冲通信用） */
#define USART_IT_ERR                         ((uint16_t)0x0060)
/** @brief 过载错误中断（EIE 置位时产生） */
#define USART_IT_ORE_ER                      ((uint16_t)0x0360)
/** @brief 噪声错误中断 */
#define USART_IT_NE                          ((uint16_t)0x0260)
/** @brief 帧错误中断 */
#define USART_IT_FE                          ((uint16_t)0x0160)

/** @defgroup USART_Legacy   USART 兼容旧宏
  * @{
  */
#define USART_IT_ORE                          USART_IT_ORE_ER
/**
  * @}
  */

#define IS_USART_CONFIG_IT(IT) (((IT) == USART_IT_PE) || ((IT) == USART_IT_TXE) || \
                                ((IT) == USART_IT_TC) || ((IT) == USART_IT_RXNE) || \
                                ((IT) == USART_IT_IDLE) || ((IT) == USART_IT_LBD) || \
                                ((IT) == USART_IT_CTS) || ((IT) == USART_IT_ERR))
#define IS_USART_GET_IT(IT) (((IT) == USART_IT_PE) || ((IT) == USART_IT_TXE) || \
                             ((IT) == USART_IT_TC) || ((IT) == USART_IT_RXNE) || \
                             ((IT) == USART_IT_IDLE) || ((IT) == USART_IT_LBD) || \
                             ((IT) == USART_IT_CTS) || ((IT) == USART_IT_ORE) || \
                             ((IT) == USART_IT_ORE_RX) || ((IT) == USART_IT_ORE_ER) || \
                             ((IT) == USART_IT_NE) || ((IT) == USART_IT_FE))
#define IS_USART_CLEAR_IT(IT) (((IT) == USART_IT_TC) || ((IT) == USART_IT_RXNE) || \
                               ((IT) == USART_IT_LBD) || ((IT) == USART_IT_CTS))
/**
  * @}
  */

/** @defgroup USART_DMA_Requests   USART DMA 请求使能
  * @{
  */

/** @brief 使能 USART 发送 DMA 请求 */
#define USART_DMAReq_Tx                      ((uint16_t)0x0080)
/** @brief 使能 USART 接收 DMA 请求 */
#define USART_DMAReq_Rx                      ((uint16_t)0x0040)
#define IS_USART_DMAREQ(DMAREQ) ((((DMAREQ) & (uint16_t)0xFF3F) == 0x00) && ((DMAREQ) != (uint16_t)0x00))

/**
  * @}
  */

/** @defgroup USART_WakeUp_methods   USART 多处理器唤醒方式
  * @{
  */

/** @brief 空闲线唤醒 */
#define USART_WakeUp_IdleLine                ((uint16_t)0x0000)
/** @brief 地址标记唤醒 */
#define USART_WakeUp_AddressMark             ((uint16_t)0x0800)
#define IS_USART_WAKEUP(WAKEUP) (((WAKEUP) == USART_WakeUp_IdleLine) || \
                                 ((WAKEUP) == USART_WakeUp_AddressMark))
/**
  * @}
  */

/** @defgroup USART_LIN_Break_Detection_Length   USART LIN 断开检测长度
  * @{
  */

/** @brief 10 位断开检测 */
#define USART_LINBreakDetectLength_10b      ((uint16_t)0x0000)
/** @brief 11 位断开检测 */
#define USART_LINBreakDetectLength_11b      ((uint16_t)0x0020)
#define IS_USART_LIN_BREAK_DETECT_LENGTH(LENGTH) \
                               (((LENGTH) == USART_LINBreakDetectLength_10b) || \
                                ((LENGTH) == USART_LINBreakDetectLength_11b))
/**
  * @}
  */

/** @defgroup USART_IrDA_Low_Power   USART IrDA 红外低功耗模式
  * @{
  */

/** @brief IrDA 低功耗模式 */
#define USART_IrDAMode_LowPower              ((uint16_t)0x0004)
/** @brief IrDA 普通模式 */
#define USART_IrDAMode_Normal                ((uint16_t)0x0000)
#define IS_USART_IRDA_MODE(MODE) (((MODE) == USART_IrDAMode_LowPower) || \
                                  ((MODE) == USART_IrDAMode_Normal))
/**
  * @}
  */

/** @defgroup USART_Flags   USART 状态标志位定义
  * @{
  */

/** @brief CTS 标志 */
#define USART_FLAG_CTS                       ((uint16_t)0x0200)
/** @brief LIN 断开检测标志 */
#define USART_FLAG_LBD                       ((uint16_t)0x0100)
/** @brief 发送数据寄存器空标志 */
#define USART_FLAG_TXE                       ((uint16_t)0x0080)
/** @brief 发送完成标志 */
#define USART_FLAG_TC                        ((uint16_t)0x0040)
/** @brief 接收数据寄存器非空标志 */
#define USART_FLAG_RXNE                      ((uint16_t)0x0020)
/** @brief 检测到总线空闲标志 */
#define USART_FLAG_IDLE                      ((uint16_t)0x0010)
/** @brief 过载错误标志 */
#define USART_FLAG_ORE                       ((uint16_t)0x0008)
/** @brief 噪声错误标志 */
#define USART_FLAG_NE                        ((uint16_t)0x0004)
/** @brief 帧错误标志 */
#define USART_FLAG_FE                        ((uint16_t)0x0002)
/** @brief 奇偶校验错误标志 */
#define USART_FLAG_PE                        ((uint16_t)0x0001)
#define IS_USART_FLAG(FLAG) (((FLAG) == USART_FLAG_PE) || ((FLAG) == USART_FLAG_TXE) || \
                             ((FLAG) == USART_FLAG_TC) || ((FLAG) == USART_FLAG_RXNE) || \
                             ((FLAG) == USART_FLAG_IDLE) || ((FLAG) == USART_FLAG_LBD) || \
                             ((FLAG) == USART_FLAG_CTS) || ((FLAG) == USART_FLAG_ORE) || \
                             ((FLAG) == USART_FLAG_NE) || ((FLAG) == USART_FLAG_FE))

#define IS_USART_CLEAR_FLAG(FLAG) ((((FLAG) & (uint16_t)0xFC9F) == 0x00) && ((FLAG) != (uint16_t)0x00))

#define IS_USART_BAUDRATE(BAUDRATE) (((BAUDRATE) > 0) && ((BAUDRATE) < 7500001))
#define IS_USART_ADDRESS(ADDRESS) ((ADDRESS) <= 0xF)
#define IS_USART_DATA(DATA) ((DATA) <= 0x1FF)

/**
  * @}
  */

/**
  * @}
  */

/* 导出宏 ----------------------------------------------------------------------*/
/* 导出函数 --------------------------------------------------------------------*/

/* 将 USART 配置恢复为默认复位状态的函数 *************************************/
void USART_DeInit(USART_TypeDef* USARTx);

/* 初始化与配置函数 ***********************************************************/
void USART_Init(USART_TypeDef* USARTx, USART_InitTypeDef* USART_InitStruct);
void USART_StructInit(USART_InitTypeDef* USART_InitStruct);
void USART_ClockInit(USART_TypeDef* USARTx, USART_ClockInitTypeDef* USART_ClockInitStruct);
void USART_ClockStructInit(USART_ClockInitTypeDef* USART_ClockInitStruct);
void USART_Cmd(USART_TypeDef* USARTx, FunctionalState NewState);
void USART_SetPrescaler(USART_TypeDef* USARTx, uint8_t USART_Prescaler);
void USART_OverSampling8Cmd(USART_TypeDef* USARTx, FunctionalState NewState);
void USART_OneBitMethodCmd(USART_TypeDef* USARTx, FunctionalState NewState);

/* 数据收发函数 ***************************************************************/
void USART_SendData(USART_TypeDef* USARTx, uint16_t Data);
uint16_t USART_ReceiveData(USART_TypeDef* USARTx);

/* 多处理器通信函数 ***********************************************************/
void USART_SetAddress(USART_TypeDef* USARTx, uint8_t USART_Address);
void USART_WakeUpConfig(USART_TypeDef* USARTx, uint16_t USART_WakeUp);
void USART_ReceiverWakeUpCmd(USART_TypeDef* USARTx, FunctionalState NewState);

/* LIN 模式函数 ***************************************************************/
void USART_LINBreakDetectLengthConfig(USART_TypeDef* USARTx, uint16_t USART_LINBreakDetectLength);
void USART_LINCmd(USART_TypeDef* USARTx, FunctionalState NewState);
void USART_SendBreak(USART_TypeDef* USARTx);

/* 半双工模式函数 *************************************************************/
void USART_HalfDuplexCmd(USART_TypeDef* USARTx, FunctionalState NewState);

/* 智能卡模式函数 *************************************************************/
void USART_SmartCardCmd(USART_TypeDef* USARTx, FunctionalState NewState);
void USART_SmartCardNACKCmd(USART_TypeDef* USARTx, FunctionalState NewState);
void USART_SetGuardTime(USART_TypeDef* USARTx, uint8_t USART_GuardTime);

/* IrDA 红外模式函数 **********************************************************/
void USART_IrDAConfig(USART_TypeDef* USARTx, uint16_t USART_IrDAMode);
void USART_IrDACmd(USART_TypeDef* USARTx, FunctionalState NewState);

/* DMA 传输管理函数 ***********************************************************/
void USART_DMACmd(USART_TypeDef* USARTx, uint16_t USART_DMAReq, FunctionalState NewState);

/* 中断与标志位管理函数 *******************************************************/
void USART_ITConfig(USART_TypeDef* USARTx, uint16_t USART_IT, FunctionalState NewState);
FlagStatus USART_GetFlagStatus(USART_TypeDef* USARTx, uint16_t USART_FLAG);
void USART_ClearFlag(USART_TypeDef* USARTx, uint16_t USART_FLAG);
ITStatus USART_GetITStatus(USART_TypeDef* USARTx, uint16_t USART_IT);
void USART_ClearITPendingBit(USART_TypeDef* USARTx, uint16_t USART_IT);

#ifdef __cplusplus
}
#endif

#endif /* __STM32F4xx_USART_H */

/**
  * @}
  */

/**
  * @}
  */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
