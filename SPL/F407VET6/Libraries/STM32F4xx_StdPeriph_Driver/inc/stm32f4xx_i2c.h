/**
  ******************************************************************************
  * @file    stm32f4xx_i2c.h
  * @author  MCD Application Team
  * @version V1.8.0
  * @date    04-November-2016
  * @brief   本文件包含 I2C 固件库的所有函数原型。
  * @note    STM32F407 的 I2C1/I2C2/I2C3 均挂载在 APB1 总线（最高 42MHz）。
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
#ifndef __STM32F4xx_I2C_H
#define __STM32F4xx_I2C_H

#ifdef __cplusplus
 extern "C" {
#endif

/* 头文件包含 ------------------------------------------------------------------*/
#include "stm32f4xx.h"

/** @addtogroup STM32F4xx_StdPeriph_Driver   STM32F4xx 标准外设驱动
  * @{
  */

/** @addtogroup I2C   I2C 驱动模块
  * @{
  */

/* 导出类型 --------------------------------------------------------------------*/

/**
  * @brief  I2C 初始化结构体定义
  */

typedef struct
{
  uint32_t I2C_ClockSpeed;          /*!< 指定 I2C SCL 时钟频率（单位 Hz）。
                                         该参数必须小于等于 400kHz（标准模式 <= 100kHz，快速模式 <= 400kHz）。 */

  uint16_t I2C_Mode;                /*!< 指定 I2C 工作模式（标准 I2C / SMBus 设备 / SMBus 主机）。
                                         取值参考 @ref I2C_mode */

  uint16_t I2C_DutyCycle;           /*!< 指定 I2C 快速模式下的时钟占空比（Tlow/Thigh）。
                                         取值参考 @ref I2C_duty_cycle_in_fast_mode */

  uint16_t I2C_OwnAddress1;         /*!< 指定本设备的第 1 个自身地址（从机模式匹配用）。
                                         可为 7 位或 10 位地址。 */

  uint16_t I2C_Ack;                 /*!< 使能或禁用硬件应答（ACK）。
                                         取值参考 @ref I2C_acknowledgement */

  uint16_t I2C_AcknowledgedAddress; /*!< 指定响应 7 位还是 10 位从机地址。
                                         取值参考 @ref I2C_acknowledged_address */
}I2C_InitTypeDef;

/* 导出常量 --------------------------------------------------------------------*/


/** @defgroup I2C_Exported_Constants   I2C 导出常量
  * @{
  */
#define IS_I2C_ALL_PERIPH(PERIPH) (((PERIPH) == I2C1) || \
                                   ((PERIPH) == I2C2) || \
                                   ((PERIPH) == I2C3))
/** @defgroup I2C_Digital_Filter   I2C 数字滤波系数
  * @{
  */

#define IS_I2C_DIGITAL_FILTER(FILTER)   ((FILTER) <= 0x0000000F)
/**
  * @}
  */


/** @defgroup I2C_mode   I2C 工作模式
  * @{
  */

/** @brief 标准 I2C 模式 */
#define I2C_Mode_I2C                    ((uint16_t)0x0000)
/** @brief SMBus 从设备模式 */
#define I2C_Mode_SMBusDevice            ((uint16_t)0x0002)
/** @brief SMBus 主机模式 */
#define I2C_Mode_SMBusHost              ((uint16_t)0x000A)
#define IS_I2C_MODE(MODE) (((MODE) == I2C_Mode_I2C) || \
                           ((MODE) == I2C_Mode_SMBusDevice) || \
                           ((MODE) == I2C_Mode_SMBusHost))
/**
  * @}
  */

/** @defgroup I2C_duty_cycle_in_fast_mode   I2C 快速模式占空比
  * @{
  */

/** @brief I2C 快速模式占空比 Tlow/Thigh = 16/9 */
#define I2C_DutyCycle_16_9              ((uint16_t)0x4000)
/** @brief I2C 快速模式占空比 Tlow/Thigh = 2 */
#define I2C_DutyCycle_2                 ((uint16_t)0xBFFF)
#define IS_I2C_DUTY_CYCLE(CYCLE) (((CYCLE) == I2C_DutyCycle_16_9) || \
                                  ((CYCLE) == I2C_DutyCycle_2))
/**
  * @}
  */

/** @defgroup I2C_acknowledgement   I2C 应答（ACK）控制
  * @{
  */

/** @brief 使能 ACK 应答 */
#define I2C_Ack_Enable                  ((uint16_t)0x0400)
/** @brief 禁用 ACK 应答（发送 NACK） */
#define I2C_Ack_Disable                 ((uint16_t)0x0000)
#define IS_I2C_ACK_STATE(STATE) (((STATE) == I2C_Ack_Enable) || \
                                 ((STATE) == I2C_Ack_Disable))
/**
  * @}
  */

/** @defgroup I2C_transfer_direction   I2C 传输方向
  * @{
  */

/** @brief 主机发送方向（写） */
#define  I2C_Direction_Transmitter      ((uint8_t)0x00)
/** @brief 主机接收方向（读） */
#define  I2C_Direction_Receiver         ((uint8_t)0x01)
#define IS_I2C_DIRECTION(DIRECTION) (((DIRECTION) == I2C_Direction_Transmitter) || \
                                     ((DIRECTION) == I2C_Direction_Receiver))
/**
  * @}
  */

/** @defgroup I2C_acknowledged_address   I2C 应答地址位宽
  * @{
  */

/** @brief 响应 7 位地址 */
#define I2C_AcknowledgedAddress_7bit    ((uint16_t)0x4000)
/** @brief 响应 10 位地址 */
#define I2C_AcknowledgedAddress_10bit   ((uint16_t)0xC000)
#define IS_I2C_ACKNOWLEDGE_ADDRESS(ADDRESS) (((ADDRESS) == I2C_AcknowledgedAddress_7bit) || \
                                             ((ADDRESS) == I2C_AcknowledgedAddress_10bit))
/**
  * @}
  */

/** @defgroup I2C_registers   I2C 寄存器偏移定义
  * @{
  */

#define I2C_Register_CR1                ((uint8_t)0x00)
#define I2C_Register_CR2                ((uint8_t)0x04)
#define I2C_Register_OAR1               ((uint8_t)0x08)
#define I2C_Register_OAR2               ((uint8_t)0x0C)
#define I2C_Register_DR                 ((uint8_t)0x10)
#define I2C_Register_SR1                ((uint8_t)0x14)
#define I2C_Register_SR2                ((uint8_t)0x18)
#define I2C_Register_CCR                ((uint8_t)0x1C)
#define I2C_Register_TRISE              ((uint8_t)0x20)
#define IS_I2C_REGISTER(REGISTER) (((REGISTER) == I2C_Register_CR1) || \
                                   ((REGISTER) == I2C_Register_CR2) || \
                                   ((REGISTER) == I2C_Register_OAR1) || \
                                   ((REGISTER) == I2C_Register_OAR2) || \
                                   ((REGISTER) == I2C_Register_DR) || \
                                   ((REGISTER) == I2C_Register_SR1) || \
                                   ((REGISTER) == I2C_Register_SR2) || \
                                   ((REGISTER) == I2C_Register_CCR) || \
                                   ((REGISTER) == I2C_Register_TRISE))
/**
  * @}
  */

/** @defgroup I2C_NACK_position   I2C NACK 位置控制
  * @{
  */

/** @brief POS 位控制下一个接收字节发出 NACK（用于 2 字节接收） */
#define I2C_NACKPosition_Next           ((uint16_t)0x0800)
/** @brief POS 位控制当前接收字节发出 NACK */
#define I2C_NACKPosition_Current        ((uint16_t)0xF7FF)
#define IS_I2C_NACK_POSITION(POSITION)  (((POSITION) == I2C_NACKPosition_Next) || \
                                         ((POSITION) == I2C_NACKPosition_Current))
/**
  * @}
  */

/** @defgroup I2C_SMBus_alert_pin_level   SMBus 报警引脚电平
  * @{
  */

/** @brief 拉低 SMBA 报警引脚 */
#define I2C_SMBusAlert_Low              ((uint16_t)0x2000)
/** @brief 拉高 SMBA 报警引脚 */
#define I2C_SMBusAlert_High             ((uint16_t)0xDFFF)
#define IS_I2C_SMBUS_ALERT(ALERT) (((ALERT) == I2C_SMBusAlert_Low) || \
                                   ((ALERT) == I2C_SMBusAlert_High))
/**
  * @}
  */

/** @defgroup I2C_PEC_position   I2C PEC 校验字节位置
  * @{
  */

/** @brief PEC 位于下一个字节 */
#define I2C_PECPosition_Next            ((uint16_t)0x0800)
/** @brief PEC 位于当前字节 */
#define I2C_PECPosition_Current         ((uint16_t)0xF7FF)
#define IS_I2C_PEC_POSITION(POSITION) (((POSITION) == I2C_PECPosition_Next) || \
                                       ((POSITION) == I2C_PECPosition_Current))
/**
  * @}
  */

/** @defgroup I2C_interrupts_definition   I2C 中断使能位定义
  * @{
  */

/** @brief 缓冲中断使能（TXE/RXNE） */
#define I2C_IT_BUF                      ((uint16_t)0x0400)
/** @brief 事件中断使能 */
#define I2C_IT_EVT                      ((uint16_t)0x0200)
/** @brief 错误中断使能 */
#define I2C_IT_ERR                      ((uint16_t)0x0100)
#define IS_I2C_CONFIG_IT(IT) ((((IT) & (uint16_t)0xF8FF) == 0x00) && ((IT) != 0x00))
/**
  * @}
  */

/** @defgroup I2C_interrupts_definition   I2C 中断标志定义
  * @{
  */

/** @brief SMBus 报警中断标志 */
#define I2C_IT_SMBALERT                 ((uint32_t)0x01008000)
/** @brief 超时中断标志 */
#define I2C_IT_TIMEOUT                  ((uint32_t)0x01004000)
/** @brief PEC 校验错误中断标志 */
#define I2C_IT_PECERR                   ((uint32_t)0x01001000)
/** @brief 过载/下溢中断标志 */
#define I2C_IT_OVR                      ((uint32_t)0x01000800)
/** @brief 应答失败（NACK）中断标志 */
#define I2C_IT_AF                       ((uint32_t)0x01000400)
/** @brief 仲裁丢失中断标志 */
#define I2C_IT_ARLO                     ((uint32_t)0x01000200)
/** @brief 总线错误中断标志 */
#define I2C_IT_BERR                     ((uint32_t)0x01000100)
/** @brief 发送数据寄存器空中断标志 */
#define I2C_IT_TXE                      ((uint32_t)0x06000080)
/** @brief 接收数据寄存器非空中断标志 */
#define I2C_IT_RXNE                     ((uint32_t)0x06000040)
/** @brief 检测到停止条件中断标志（从模式） */
#define I2C_IT_STOPF                    ((uint32_t)0x02000010)
/** @brief 10 位地址头已发送中断标志（主模式） */
#define I2C_IT_ADD10                    ((uint32_t)0x02000008)
/** @brief 字节传输完成中断标志 */
#define I2C_IT_BTF                      ((uint32_t)0x02000004)
/** @brief 地址已发送/匹配中断标志 */
#define I2C_IT_ADDR                     ((uint32_t)0x02000002)
/** @brief 起始条件已产生中断标志（主模式） */
#define I2C_IT_SB                       ((uint32_t)0x02000001)

#define IS_I2C_CLEAR_IT(IT) ((((IT) & (uint16_t)0x20FF) == 0x00) && ((IT) != (uint16_t)0x00))

#define IS_I2C_GET_IT(IT) (((IT) == I2C_IT_SMBALERT) || ((IT) == I2C_IT_TIMEOUT) || \
                           ((IT) == I2C_IT_PECERR) || ((IT) == I2C_IT_OVR) || \
                           ((IT) == I2C_IT_AF) || ((IT) == I2C_IT_ARLO) || \
                           ((IT) == I2C_IT_BERR) || ((IT) == I2C_IT_TXE) || \
                           ((IT) == I2C_IT_RXNE) || ((IT) == I2C_IT_STOPF) || \
                           ((IT) == I2C_IT_ADD10) || ((IT) == I2C_IT_BTF) || \
                           ((IT) == I2C_IT_ADDR) || ((IT) == I2C_IT_SB))
/**
  * @}
  */

/** @defgroup I2C_flags_definition   I2C 状态标志位定义
  * @{
  */

/**
  * @brief  SR2 寄存器标志位
  */

/** @brief 双地址标志（匹配 OAR2） */
#define I2C_FLAG_DUALF                  ((uint32_t)0x00800000)
/** @brief SMBus 主机头地址标志 */
#define I2C_FLAG_SMBHOST                ((uint32_t)0x00400000)
/** @brief SMBus 默认地址标志 */
#define I2C_FLAG_SMBDEFAULT             ((uint32_t)0x00200000)
/** @brief 广播呼叫地址（0x00）标志 */
#define I2C_FLAG_GENCALL                ((uint32_t)0x00100000)
/** @brief 发送/接收状态标志（1=发送，0=接收） */
#define I2C_FLAG_TRA                    ((uint32_t)0x00040000)
/** @brief 总线忙标志 */
#define I2C_FLAG_BUSY                   ((uint32_t)0x00020000)
/** @brief 主/从模式标志（1=主模式，0=从模式） */
#define I2C_FLAG_MSL                    ((uint32_t)0x00010000)

/**
  * @brief  SR1 寄存器标志位
  */

/** @brief SMBus 报警标志 */
#define I2C_FLAG_SMBALERT               ((uint32_t)0x10008000)
/** @brief 超时错误标志 */
#define I2C_FLAG_TIMEOUT                ((uint32_t)0x10004000)
/** @brief PEC 校验错误标志 */
#define I2C_FLAG_PECERR                 ((uint32_t)0x10001000)
/** @brief 过载/下溢错误标志 */
#define I2C_FLAG_OVR                    ((uint32_t)0x10000800)
/** @brief 应答失败（NACK）标志 */
#define I2C_FLAG_AF                     ((uint32_t)0x10000400)
/** @brief 仲裁丢失标志 */
#define I2C_FLAG_ARLO                   ((uint32_t)0x10000200)
/** @brief 总线错误标志 */
#define I2C_FLAG_BERR                   ((uint32_t)0x10000100)
/** @brief 发送数据寄存器空标志 */
#define I2C_FLAG_TXE                    ((uint32_t)0x10000080)
/** @brief 接收数据寄存器非空标志 */
#define I2C_FLAG_RXNE                   ((uint32_t)0x10000040)
/** @brief 检测到停止条件标志 */
#define I2C_FLAG_STOPF                  ((uint32_t)0x10000010)
/** @brief 10 位地址头已发送标志 */
#define I2C_FLAG_ADD10                  ((uint32_t)0x10000008)
/** @brief 字节传输完成标志 */
#define I2C_FLAG_BTF                    ((uint32_t)0x10000004)
/** @brief 地址已发送/匹配标志 */
#define I2C_FLAG_ADDR                   ((uint32_t)0x10000002)
/** @brief 起始条件已产生标志 */
#define I2C_FLAG_SB                     ((uint32_t)0x10000001)

#define IS_I2C_CLEAR_FLAG(FLAG) ((((FLAG) & (uint16_t)0x20FF) == 0x00) && ((FLAG) != (uint16_t)0x00))

#define IS_I2C_GET_FLAG(FLAG) (((FLAG) == I2C_FLAG_DUALF) || ((FLAG) == I2C_FLAG_SMBHOST) || \
                               ((FLAG) == I2C_FLAG_SMBDEFAULT) || ((FLAG) == I2C_FLAG_GENCALL) || \
                               ((FLAG) == I2C_FLAG_TRA) || ((FLAG) == I2C_FLAG_BUSY) || \
                               ((FLAG) == I2C_FLAG_MSL) || ((FLAG) == I2C_FLAG_SMBALERT) || \
                               ((FLAG) == I2C_FLAG_TIMEOUT) || ((FLAG) == I2C_FLAG_PECERR) || \
                               ((FLAG) == I2C_FLAG_OVR) || ((FLAG) == I2C_FLAG_AF) || \
                               ((FLAG) == I2C_FLAG_ARLO) || ((FLAG) == I2C_FLAG_BERR) || \
                               ((FLAG) == I2C_FLAG_TXE) || ((FLAG) == I2C_FLAG_RXNE) || \
                               ((FLAG) == I2C_FLAG_STOPF) || ((FLAG) == I2C_FLAG_ADD10) || \
                               ((FLAG) == I2C_FLAG_BTF) || ((FLAG) == I2C_FLAG_ADDR) || \
                               ((FLAG) == I2C_FLAG_SB))
/**
  * @}
  */

/** @defgroup I2C_Events   I2C 通信事件定义
  * @{
  */

/**
 ===============================================================================
               I2C 主机事件（按通信时序分组）
 ===============================================================================
 */

/**
  * @brief  通信起始（EV5）
  *
  * 发送 START 起始条件（调用 I2C_GenerateSTART()）后，主机必须等待该事件。
  * 该事件表示起始条件已正确释放到 I2C 总线上（总线空闲，无其他设备占用）。
  */
/* --EV5 */
#define  I2C_EVENT_MASTER_MODE_SELECT                      ((uint32_t)0x00030001)  /* BUSY, MSL and SB flag */

/**
  * @brief  地址应答（EV6 / EV9）
  *
  * 检测到 EV5（起始条件已释放）后，主机发送目标从机地址
  * （调用 I2C_Send7bitAddress()，同时决定通信方向：主发或主收），
  * 然后等待从机应答。若总线收到 ACK，将置位以下事件之一：
  *
  *  1) 主机接收模式（7 位地址）：置位 I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED。
  *
  *  2) 主机发送模式（7 位地址）：置位 I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED。
  *
  *  3) 10 位地址模式：主机在检测到 EV5 后先发送 10 位地址头（I2C_SendData()），
  *     然后等待 EV9（表示 10 位地址头已正确发送）；随后发送低 8 位地址
  *     （I2C_Send7bitAddress()），并等待 EV6。
  */

/* --EV6 */
#define  I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED        ((uint32_t)0x00070082)  /* BUSY, MSL, ADDR, TXE and TRA flags */
#define  I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED           ((uint32_t)0x00030002)  /* BUSY, MSL and ADDR flags */
/* --EV9 */
#define  I2C_EVENT_MASTER_MODE_ADDRESS10                   ((uint32_t)0x00030008)  /* BUSY, MSL and ADD10 flags */

/**
  * @brief 通信数据收发事件（EV7 / EV8 / EV8_2）
  *
  * 通信建立（START 已发出且从机地址已应答）后，主机需按模式检查以下事件：
  *
  * 1) 主机接收模式：等待 EV7 事件，再读取从机发来的数据（I2C_ReceiveData()）。
  *
  * 2) 主机发送模式：发送数据（I2C_SendData()）后等待 EV8 或 EV8_2 事件。
  *    二者含义相近：
  *     - EV8   表示数据已写入 DR 寄存器，正在移位发送中；
  *     - EV8_2 表示数据已物理移位完毕并输出到总线上（BTF 置位）。
  *    多数场景使用 EV8 即可；在发送最后一个字节并准备产生 STOP 条件前，
  *    使用 EV8_2 更可靠（但速度略慢）。
  *
  *  @note 若软件无法保证在当前字节传输完成前及时处理 EV7，可同时检查
  *        EV7 和 BTF 标志（即 I2C_EVENT_MASTER_BYTE_RECEIVED | I2C_FLAG_BTF）。
  */

/* 主机接收模式 -------------------------------------*/
/* --EV7 */
#define  I2C_EVENT_MASTER_BYTE_RECEIVED                    ((uint32_t)0x00030040)  /* BUSY, MSL and RXNE flags */

/* 主机发送模式 -------------------------------------*/
/* --EV8 */
#define I2C_EVENT_MASTER_BYTE_TRANSMITTING                 ((uint32_t)0x00070080) /* TRA, BUSY, MSL, TXE flags */
/* --EV8_2 */
#define  I2C_EVENT_MASTER_BYTE_TRANSMITTED                 ((uint32_t)0x00070084)  /* TRA, BUSY, MSL, TXE and BTF flags */


/**
 ===============================================================================
               I2C 从机事件（按通信时序分组）
 ===============================================================================
 */


/**
  * @brief  从机通信起始事件（EV1）
  *
  * 在从机通信开始时等待下列事件之一，表示检测到主机发出的 START 条件
  * 且地址与本设备匹配（若通过 I2C_AcknowledgeConfig() 使能了 ACK，硬件自动应答）：
  *
  * 1) 单地址模式：主机地址匹配 I2C_OwnAddress1 时，置位
  *    I2C_EVENT_SLAVE_XXX_ADDRESS_MATCHED（XXX 为 TRANSMITTER 或 RECEIVER）。
  *
  * 2) 双地址模式：主机地址匹配第 2 地址（I2C_OwnAddress2Config() 配置并由
  *    I2C_DualAddressCmd() 使能）时，置位
  *    I2C_EVENT_SLAVE_XXX_SECONDADDRESS_MATCHED。
  *
  * 3) 广播呼叫模式：主机发送 0x00 且通过 I2C_GeneralCallCmd() 使能广播呼叫时，
  *    置位 I2C_EVENT_SLAVE_GENERALCALLADDRESS_MATCHED。
  */

/* --EV1（以下所有事件均为 EV1 的变体） */
/* 1) 从机单地址模式 */
#define  I2C_EVENT_SLAVE_RECEIVER_ADDRESS_MATCHED          ((uint32_t)0x00020002) /* BUSY and ADDR flags */
#define  I2C_EVENT_SLAVE_TRANSMITTER_ADDRESS_MATCHED       ((uint32_t)0x00060082) /* TRA, BUSY, TXE and ADDR flags */

/* 2) 从机双地址模式 */
#define  I2C_EVENT_SLAVE_RECEIVER_SECONDADDRESS_MATCHED    ((uint32_t)0x00820000)  /* DUALF and BUSY flags */
#define  I2C_EVENT_SLAVE_TRANSMITTER_SECONDADDRESS_MATCHED ((uint32_t)0x00860080)  /* DUALF, TRA, BUSY and TXE flags */

/* 3) 从机广播呼叫模式 */
#define  I2C_EVENT_SLAVE_GENERALCALLADDRESS_MATCHED        ((uint32_t)0x00120000)  /* GENCALL and BUSY flags */

/**
  * @brief  从机通信数据事件（EV2 / EV3 / EV3_2 / EV4）
  *
  * 确认 EV1 后，等待以下事件：
  *
  * - 从机接收模式：
  *     - EV2：预期接收到一个数据字节（RXNE）。
  *     - EV4：预期通信结束，主机发出 STOP 条件。
  *
  * - 从机发送模式：
  *     - EV3：从机已发出一个字节，等待传输完成。
  *       I2C_EVENT_SLAVE_BYTE_TRANSMITTED 与 I2C_EVENT_SLAVE_BYTE_TRANSMITTING 类似，
  *       后者可在软件无法确保在字节结束前响应 EV3 时选用。
  *     - EV3_2：主机返回 NACK 以通知从机结束发送（在 STOP 条件之前），
  *       此时从机应停止发送并等待 STOP 条件。
  *
  *  @note 若软件无法保证在字节传输完成前及时处理 EV2，可同时检查
  *        EV2 和 BTF 标志（即 I2C_EVENT_SLAVE_BYTE_RECEIVED | I2C_FLAG_BTF）。
  */

/* 从机接收模式 -------------------------------------*/
/* --EV2 */
#define  I2C_EVENT_SLAVE_BYTE_RECEIVED                     ((uint32_t)0x00020040)  /* BUSY and RXNE flags */
/* --EV4 */
#define  I2C_EVENT_SLAVE_STOP_DETECTED                     ((uint32_t)0x00000010)  /* STOPF flag */

/* 从机发送模式 -------------------------------------*/
/* --EV3 */
#define  I2C_EVENT_SLAVE_BYTE_TRANSMITTED                  ((uint32_t)0x00060084)  /* TRA, BUSY, TXE and BTF flags */
#define  I2C_EVENT_SLAVE_BYTE_TRANSMITTING                 ((uint32_t)0x00060080)  /* TRA, BUSY and TXE flags */
/* --EV3_2 */
#define  I2C_EVENT_SLAVE_ACK_FAILURE                       ((uint32_t)0x00000400)  /* AF flag */

/*
 ===============================================================================
                          事件说明结束
 ===============================================================================
 */

#define IS_I2C_EVENT(EVENT) (((EVENT) == I2C_EVENT_SLAVE_TRANSMITTER_ADDRESS_MATCHED) || \
                             ((EVENT) == I2C_EVENT_SLAVE_RECEIVER_ADDRESS_MATCHED) || \
                             ((EVENT) == I2C_EVENT_SLAVE_TRANSMITTER_SECONDADDRESS_MATCHED) || \
                             ((EVENT) == I2C_EVENT_SLAVE_RECEIVER_SECONDADDRESS_MATCHED) || \
                             ((EVENT) == I2C_EVENT_SLAVE_GENERALCALLADDRESS_MATCHED) || \
                             ((EVENT) == I2C_EVENT_SLAVE_BYTE_RECEIVED) || \
                             ((EVENT) == (I2C_EVENT_SLAVE_BYTE_RECEIVED | I2C_FLAG_DUALF)) || \
                             ((EVENT) == (I2C_EVENT_SLAVE_BYTE_RECEIVED | I2C_FLAG_GENCALL)) || \
                             ((EVENT) == I2C_EVENT_SLAVE_BYTE_TRANSMITTED) || \
                             ((EVENT) == (I2C_EVENT_SLAVE_BYTE_TRANSMITTED | I2C_FLAG_DUALF)) || \
                             ((EVENT) == (I2C_EVENT_SLAVE_BYTE_TRANSMITTED | I2C_FLAG_GENCALL)) || \
                             ((EVENT) == I2C_EVENT_SLAVE_STOP_DETECTED) || \
                             ((EVENT) == I2C_EVENT_MASTER_MODE_SELECT) || \
                             ((EVENT) == I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED) || \
                             ((EVENT) == I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED) || \
                             ((EVENT) == I2C_EVENT_MASTER_BYTE_RECEIVED) || \
                             ((EVENT) == I2C_EVENT_MASTER_BYTE_TRANSMITTED) || \
                             ((EVENT) == I2C_EVENT_MASTER_BYTE_TRANSMITTING) || \
                             ((EVENT) == I2C_EVENT_MASTER_MODE_ADDRESS10) || \
                             ((EVENT) == I2C_EVENT_SLAVE_ACK_FAILURE))
/**
  * @}
  */

/** @defgroup I2C_own_address1   I2C 自身地址 1 范围校验
  * @{
  */

#define IS_I2C_OWN_ADDRESS1(ADDRESS1) ((ADDRESS1) <= 0x3FF)
/**
  * @}
  */

/** @defgroup I2C_clock_speed   I2C 时钟速率范围校验
  * @{
  */

#define IS_I2C_CLOCK_SPEED(SPEED) (((SPEED) >= 0x1) && ((SPEED) <= 400000))
/**
  * @}
  */

/**
  * @}
  */

/* 导出宏 ----------------------------------------------------------------------*/
/* 导出函数 --------------------------------------------------------------------*/

/* 将 I2C 配置恢复为默认复位状态的函数 ***************************************/
void I2C_DeInit(I2C_TypeDef* I2Cx);

/* 初始化与配置函数 ***********************************************************/
void I2C_Init(I2C_TypeDef* I2Cx, I2C_InitTypeDef* I2C_InitStruct);
void I2C_StructInit(I2C_InitTypeDef* I2C_InitStruct);
void I2C_Cmd(I2C_TypeDef* I2Cx, FunctionalState NewState);
void I2C_DigitalFilterConfig(I2C_TypeDef* I2Cx, uint16_t I2C_DigitalFilter);
void I2C_AnalogFilterCmd(I2C_TypeDef* I2Cx, FunctionalState NewState);
void I2C_GenerateSTART(I2C_TypeDef* I2Cx, FunctionalState NewState);
void I2C_GenerateSTOP(I2C_TypeDef* I2Cx, FunctionalState NewState);
void I2C_Send7bitAddress(I2C_TypeDef* I2Cx, uint8_t Address, uint8_t I2C_Direction);
void I2C_AcknowledgeConfig(I2C_TypeDef* I2Cx, FunctionalState NewState);
void I2C_OwnAddress2Config(I2C_TypeDef* I2Cx, uint8_t Address);
void I2C_DualAddressCmd(I2C_TypeDef* I2Cx, FunctionalState NewState);
void I2C_GeneralCallCmd(I2C_TypeDef* I2Cx, FunctionalState NewState);
void I2C_SoftwareResetCmd(I2C_TypeDef* I2Cx, FunctionalState NewState);
void I2C_StretchClockCmd(I2C_TypeDef* I2Cx, FunctionalState NewState);
void I2C_FastModeDutyCycleConfig(I2C_TypeDef* I2Cx, uint16_t I2C_DutyCycle);
void I2C_NACKPositionConfig(I2C_TypeDef* I2Cx, uint16_t I2C_NACKPosition);
void I2C_SMBusAlertConfig(I2C_TypeDef* I2Cx, uint16_t I2C_SMBusAlert);
void I2C_ARPCmd(I2C_TypeDef* I2Cx, FunctionalState NewState);

/* 数据收发函数 ***************************************************************/
void I2C_SendData(I2C_TypeDef* I2Cx, uint8_t Data);
uint8_t I2C_ReceiveData(I2C_TypeDef* I2Cx);

/* PEC 校验管理函数 ***********************************************************/
void I2C_TransmitPEC(I2C_TypeDef* I2Cx, FunctionalState NewState);
void I2C_PECPositionConfig(I2C_TypeDef* I2Cx, uint16_t I2C_PECPosition);
void I2C_CalculatePEC(I2C_TypeDef* I2Cx, FunctionalState NewState);
uint8_t I2C_GetPEC(I2C_TypeDef* I2Cx);

/* DMA 传输管理函数 ***********************************************************/
void I2C_DMACmd(I2C_TypeDef* I2Cx, FunctionalState NewState);
void I2C_DMALastTransferCmd(I2C_TypeDef* I2Cx, FunctionalState NewState);

/* 中断、事件与标志位管理函数 *************************************************/
uint16_t I2C_ReadRegister(I2C_TypeDef* I2Cx, uint8_t I2C_Register);
void I2C_ITConfig(I2C_TypeDef* I2Cx, uint16_t I2C_IT, FunctionalState NewState);

/*
 ===============================================================================
                          I2C 状态监测函数说明
 ===============================================================================
  本 I2C 驱动提供三种不同粒度的状态监测方式，按应用需求选用：

     1. 基础状态监测（使用 I2C_CheckEvent()）
     -----------------------------------------------------------
        将当前 SR1/SR2 状态寄存器组合值与指定事件比较。
        若当前状态包含指定事件的全部标志位则返回 SUCCESS，否则返回 ERROR。

          - 适用场景：大多数应用及入门开发（与参考手册 RM0090 事件描述一致），
            也支持自定义事件组合值。
          - 局限性：若在等待某事件的同时发生错误标志置位，I2C_CheckEvent()
            仍可能返回 SUCCESS，建议配合错误中断（I2C_IT_ERR）及时处理异常。

     提示（错误管理推荐流程）：
       - 调用 I2C_ITConfig() 使能错误中断（I2C_IT_ERR）；
       - 在 I2Cx_ER_IRQHandler() 中调用 I2C_GetFlagStatus() 或 I2C_GetITStatus()
         定位具体错误源；
       - 调用 I2C_ClearFlag() / I2C_ClearITPendingBit()，必要时配合
         I2C_SoftwareResetCmd() 或 I2C_GenerateSTOP() 恢复总线。

     2. 高级状态监测（使用 I2C_GetLastEvent()）
     --------------------------------------------------------------------
        将 SR2 左移 16 位后与 SR1 拼接成一个 uint32_t 状态字返回，
        可一次性检查多个标志位并严格判断是否存在多余错误标志。

          - 适用场景：需要同时检测多个标志位且希望避免 I2C_CheckEvent()
            忽略其他置位标志的场合。
          - 局限性：若仅比对常规事件位而忽略错误位，仍需独立管理错误标志。

     3. 单标志位监测（使用 I2C_GetFlagStatus()）
     -----------------------------------------------------------------------
        仅返回单个标志位的状态（例如 I2C_FLAG_RXNE）。

          - 适用场景：特定逻辑或调试阶段仅需判断单个标志位。
          - 局限性：部分状态寄存器读取操作会顺带清除其他标志位，
            且监测复合事件时可能需要多次调用。
 */

/*
 ===============================================================================
                          1. 基础状态监测
 ===============================================================================
 */
ErrorStatus I2C_CheckEvent(I2C_TypeDef* I2Cx, uint32_t I2C_EVENT);
/*
 ===============================================================================
                          2. 高级状态监测
 ===============================================================================
 */
uint32_t I2C_GetLastEvent(I2C_TypeDef* I2Cx);
/*
 ===============================================================================
                          3. 单标志位监测
 ===============================================================================
 */
FlagStatus I2C_GetFlagStatus(I2C_TypeDef* I2Cx, uint32_t I2C_FLAG);


void I2C_ClearFlag(I2C_TypeDef* I2Cx, uint32_t I2C_FLAG);
ITStatus I2C_GetITStatus(I2C_TypeDef* I2Cx, uint32_t I2C_IT);
void I2C_ClearITPendingBit(I2C_TypeDef* I2Cx, uint32_t I2C_IT);

#ifdef __cplusplus
}
#endif

#endif /*__STM32F4xx_I2C_H */

/**
  * @}
  */

/**
  * @}
  */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
