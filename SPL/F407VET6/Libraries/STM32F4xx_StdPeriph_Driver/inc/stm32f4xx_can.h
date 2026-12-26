/**
  ******************************************************************************
  * @file    stm32f4xx_can.h
  * @author  MCD Application Team
  * @version V1.8.0
  * @date    04-November-2016
  * @brief   本文件包含 CAN 固件库的所有函数原型。
  * @note    STM32F407 的 CAN1/CAN2 均挂载在 APB1 总线（最高 42MHz）。
  * @warning CAN2 为从控制器，与 CAN1 共享 28 组滤波器（Filter Bank 0~27）；
  *          在使能或初始化 CAN2 之前，必须先使能 CAN1 的时钟（RCC_APB1Periph_CAN1）！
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
#ifndef __STM32F4xx_CAN_H
#define __STM32F4xx_CAN_H

#ifdef __cplusplus
 extern "C" {
#endif

/* 头文件包含 ------------------------------------------------------------------*/
#include "stm32f4xx.h"

/** @addtogroup STM32F4xx_StdPeriph_Driver   STM32F4xx 标准外设驱动
  * @{
  */

/** @addtogroup CAN   CAN 驱动模块
  * @{
  */

/* 导出类型 --------------------------------------------------------------------*/
#if defined(STM32F413_423xx)
#define IS_CAN_ALL_PERIPH(PERIPH) (((PERIPH) == CAN1) || \
                                   ((PERIPH) == CAN2) || \
                                   ((PERIPH) == CAN3))
#else
#define IS_CAN_ALL_PERIPH(PERIPH) (((PERIPH) == CAN1) || \
                                   ((PERIPH) == CAN2))
#endif /* STM32F413_423xx */

/**
  * @brief  CAN 初始化结构体定义
  */
typedef struct
{
  uint16_t CAN_Prescaler;   /*!< 指定时间量子（tq）的长度分频值，取值范围 1 ~ 1024。
                                 波特率 = APB1_CLK / (CAN_Prescaler * (1 + BS1 + BS2))。 */

  uint8_t CAN_Mode;         /*!< 指定 CAN 工作模式（正常/回环/静默/静默回环）。
                                 取值参考 @ref CAN_operating_mode */

  uint8_t CAN_SJW;          /*!< 指定重新同步跳跃宽度（允许硬件延长或缩短的最大 tq 数）。
                                 取值参考 @ref CAN_synchronisation_jump_width */

  uint8_t CAN_BS1;          /*!< 指定位段 1（BS1）包含的时间量子数（1~16 tq）。
                                 取值参考 @ref CAN_time_quantum_in_bit_segment_1 */

  uint8_t CAN_BS2;          /*!< 指定位段 2（BS2）包含的时间量子数（1~8 tq）。
                                 取值参考 @ref CAN_time_quantum_in_bit_segment_2 */

  FunctionalState CAN_TTCM; /*!< 使能或禁用时间触发通信模式（TTCM），取值 ENABLE 或 DISABLE。 */

  FunctionalState CAN_ABOM;  /*!< 使能或禁用自动离线恢复管理（ABOM），取值 ENABLE 或 DISABLE。 */

  FunctionalState CAN_AWUM;  /*!< 使能或禁用自动唤醒模式（AWUM），取值 ENABLE 或 DISABLE。 */

  FunctionalState CAN_NART;  /*!< 使能或禁用非自动重传模式（NART，置 ENABLE 则仅发送一次），取值 ENABLE 或 DISABLE。 */

  FunctionalState CAN_RFLM;  /*!< 使能或禁用接收 FIFO 锁定模式（RFLM，溢出时丢弃新报文），取值 ENABLE 或 DISABLE。 */

  FunctionalState CAN_TXFP;  /*!< 使能或禁用发送 FIFO 优先级（ENABLE=按请求先后顺序，DISABLE=按报文 ID 优先级）。 */
} CAN_InitTypeDef;

/**
  * @brief  CAN 滤波器初始化结构体定义
  */
typedef struct
{
  uint16_t CAN_FilterIdHigh;         /*!< 滤波器标识符高 16 位（32 位模式下为高半字，16 位模式下为第 1 个 ID）。
                                          取值范围 0x0000 ~ 0xFFFF。 */

  uint16_t CAN_FilterIdLow;          /*!< 滤波器标识符低 16 位（32 位模式下为低半字，16 位模式下为第 2 个 ID）。
                                          取值范围 0x0000 ~ 0xFFFF。 */

  uint16_t CAN_FilterMaskIdHigh;     /*!< 滤波器屏蔽码高 16 位（掩码模式）或 ID 值（列表模式）。
                                          取值范围 0x0000 ~ 0xFFFF。 */

  uint16_t CAN_FilterMaskIdLow;      /*!< 滤波器屏蔽码低 16 位（掩码模式）或 ID 值（列表模式）。
                                          取值范围 0x0000 ~ 0xFFFF。 */

  uint16_t CAN_FilterFIFOAssignment; /*!< 指定该滤波器匹配到的报文存入哪个接收 FIFO（FIFO0 或 FIFO1）。
                                          取值参考 @ref CAN_filter_FIFO */

  uint8_t CAN_FilterNumber;          /*!< 指定要初始化的滤波器组编号（单 CAN 0~13，双 CAN 共享 0~27）。 */

  uint8_t CAN_FilterMode;            /*!< 指定滤波器工作模式（标识符屏蔽位模式 / 标识符列表模式）。
                                          取值参考 @ref CAN_filter_mode */

  uint8_t CAN_FilterScale;           /*!< 指定滤波器位宽（两个 16 位或一个 32 位）。
                                          取值参考 @ref CAN_filter_scale */

  FunctionalState CAN_FilterActivation; /*!< 使能或禁用该滤波器组，取值 ENABLE 或 DISABLE。 */
} CAN_FilterInitTypeDef;

/**
  * @brief  CAN 发送报文结构体定义
  */
typedef struct
{
  uint32_t StdId;  /*!< 标准帧标识符（11 位），取值范围 0 ~ 0x7FF。 */

  uint32_t ExtId;  /*!< 扩展帧标识符（29 位），取值范围 0 ~ 0x1FFFFFFF。 */

  uint8_t IDE;     /*!< 标识符类型（标准帧 / 扩展帧），取值参考 @ref CAN_identifier_type */

  uint8_t RTR;     /*!< 帧类型（数据帧 / 遥控帧），取值参考 @ref CAN_remote_transmission_request */

  uint8_t DLC;     /*!< 数据场字节长度（0 ~ 8 字节）。 */

  uint8_t Data[8]; /*!< 待发送的数据内容（每字节 0 ~ 0xFF）。 */
} CanTxMsg;

/**
  * @brief  CAN 接收报文结构体定义
  */
typedef struct
{
  uint32_t StdId;  /*!< 标准帧标识符（11 位），取值范围 0 ~ 0x7FF。 */

  uint32_t ExtId;  /*!< 扩展帧标识符（29 位），取值范围 0 ~ 0x1FFFFFFF。 */

  uint8_t IDE;     /*!< 标识符类型（标准帧 / 扩展帧），取值参考 @ref CAN_identifier_type */

  uint8_t RTR;     /*!< 帧类型（数据帧 / 遥控帧），取值参考 @ref CAN_remote_transmission_request */

  uint8_t DLC;     /*!< 接收到的数据场字节长度（0 ~ 8 字节）。 */

  uint8_t Data[8]; /*!< 接收到的数据内容（每字节 0 ~ 0xFF）。 */

  uint8_t FMI;     /*!< 报文通过的滤波器索引号（Filter Match Index），取值范围 0 ~ 0xFF。 */
} CanRxMsg;

/* 导出常量 --------------------------------------------------------------------*/

/** @defgroup CAN_Exported_Constants   CAN 导出常量
  * @{
  */

/** @defgroup CAN_InitStatus   CAN 初始化返回状态
  * @{
  */

/** @brief CAN 初始化失败 */
#define CAN_InitStatus_Failed              ((uint8_t)0x00)
/** @brief CAN 初始化成功 */
#define CAN_InitStatus_Success             ((uint8_t)0x01)


/* 兼容旧宏 */
#define CANINITFAILED    CAN_InitStatus_Failed
#define CANINITOK        CAN_InitStatus_Success
/**
  * @}
  */

/** @defgroup CAN_operating_mode   CAN 测试/工作模式
  * @{
  */

/** @brief 正常通信模式 */
#define CAN_Mode_Normal             ((uint8_t)0x00)
/** @brief 回环模式（自发自收，用于内部测试） */
#define CAN_Mode_LoopBack           ((uint8_t)0x01)
/** @brief 静默模式（只收不发，总线监听） */
#define CAN_Mode_Silent             ((uint8_t)0x02)
/** @brief 静默回环模式（不干扰外部总线的内部自测） */
#define CAN_Mode_Silent_LoopBack    ((uint8_t)0x03)

#define IS_CAN_MODE(MODE) (((MODE) == CAN_Mode_Normal) || \
                           ((MODE) == CAN_Mode_LoopBack)|| \
                           ((MODE) == CAN_Mode_Silent) || \
                           ((MODE) == CAN_Mode_Silent_LoopBack))
/**
  * @}
  */


 /**
  * @defgroup CAN_operating_mode   CAN 运行状态切换请求
  * @{
  */
/** @brief 请求进入初始化模式 */
#define CAN_OperatingMode_Initialization  ((uint8_t)0x00)
/** @brief 请求进入正常模式 */
#define CAN_OperatingMode_Normal          ((uint8_t)0x01)
/** @brief 请求进入睡眠模式 */
#define CAN_OperatingMode_Sleep           ((uint8_t)0x02)


#define IS_CAN_OPERATING_MODE(MODE) (((MODE) == CAN_OperatingMode_Initialization) ||\
                                    ((MODE) == CAN_OperatingMode_Normal)|| \
                                    ((MODE) == CAN_OperatingMode_Sleep))
/**
  * @}
  */

/**
  * @defgroup CAN_operating_mode_status   CAN 模式切换状态
  * @{
  */

/** @brief 进入指定模式失败 */
#define CAN_ModeStatus_Failed    ((uint8_t)0x00)
/** @brief 进入指定模式成功 */
#define CAN_ModeStatus_Success   ((uint8_t)!CAN_ModeStatus_Failed)
/**
  * @}
  */

/** @defgroup CAN_synchronisation_jump_width   CAN 再同步跳跃宽度（SJW）
  * @{
  */
/** @brief 1 个时间量子（tq） */
#define CAN_SJW_1tq                 ((uint8_t)0x00)
/** @brief 2 个时间量子（tq） */
#define CAN_SJW_2tq                 ((uint8_t)0x01)
/** @brief 3 个时间量子（tq） */
#define CAN_SJW_3tq                 ((uint8_t)0x02)
/** @brief 4 个时间量子（tq） */
#define CAN_SJW_4tq                 ((uint8_t)0x03)

#define IS_CAN_SJW(SJW) (((SJW) == CAN_SJW_1tq) || ((SJW) == CAN_SJW_2tq)|| \
                         ((SJW) == CAN_SJW_3tq) || ((SJW) == CAN_SJW_4tq))
/**
  * @}
  */

/** @defgroup CAN_time_quantum_in_bit_segment_1   CAN 位段 1（BS1）时间量子数
  * @{
  */
#define CAN_BS1_1tq                 ((uint8_t)0x00)  /*!< 1 个时间量子 */
#define CAN_BS1_2tq                 ((uint8_t)0x01)  /*!< 2 个时间量子 */
#define CAN_BS1_3tq                 ((uint8_t)0x02)  /*!< 3 个时间量子 */
#define CAN_BS1_4tq                 ((uint8_t)0x03)  /*!< 4 个时间量子 */
#define CAN_BS1_5tq                 ((uint8_t)0x04)  /*!< 5 个时间量子 */
#define CAN_BS1_6tq                 ((uint8_t)0x05)  /*!< 6 个时间量子 */
#define CAN_BS1_7tq                 ((uint8_t)0x06)  /*!< 7 个时间量子 */
#define CAN_BS1_8tq                 ((uint8_t)0x07)  /*!< 8 个时间量子 */
#define CAN_BS1_9tq                 ((uint8_t)0x08)  /*!< 9 个时间量子 */
#define CAN_BS1_10tq                ((uint8_t)0x09)  /*!< 10 个时间量子 */
#define CAN_BS1_11tq                ((uint8_t)0x0A)  /*!< 11 个时间量子 */
#define CAN_BS1_12tq                ((uint8_t)0x0B)  /*!< 12 个时间量子 */
#define CAN_BS1_13tq                ((uint8_t)0x0C)  /*!< 13 个时间量子 */
#define CAN_BS1_14tq                ((uint8_t)0x0D)  /*!< 14 个时间量子 */
#define CAN_BS1_15tq                ((uint8_t)0x0E)  /*!< 15 个时间量子 */
#define CAN_BS1_16tq                ((uint8_t)0x0F)  /*!< 16 个时间量子 */

#define IS_CAN_BS1(BS1) ((BS1) <= CAN_BS1_16tq)
/**
  * @}
  */

/** @defgroup CAN_time_quantum_in_bit_segment_2   CAN 位段 2（BS2）时间量子数
  * @{
  */
#define CAN_BS2_1tq                 ((uint8_t)0x00)  /*!< 1 个时间量子 */
#define CAN_BS2_2tq                 ((uint8_t)0x01)  /*!< 2 个时间量子 */
#define CAN_BS2_3tq                 ((uint8_t)0x02)  /*!< 3 个时间量子 */
#define CAN_BS2_4tq                 ((uint8_t)0x03)  /*!< 4 个时间量子 */
#define CAN_BS2_5tq                 ((uint8_t)0x04)  /*!< 5 个时间量子 */
#define CAN_BS2_6tq                 ((uint8_t)0x05)  /*!< 6 个时间量子 */
#define CAN_BS2_7tq                 ((uint8_t)0x06)  /*!< 7 个时间量子 */
#define CAN_BS2_8tq                 ((uint8_t)0x07)  /*!< 8 个时间量子 */

#define IS_CAN_BS2(BS2) ((BS2) <= CAN_BS2_8tq)
/**
  * @}
  */

/** @defgroup CAN_clock_prescaler   CAN 预分频范围校验
  * @{
  */
#define IS_CAN_PRESCALER(PRESCALER) (((PRESCALER) >= 1) && ((PRESCALER) <= 1024))
/**
  * @}
  */

/** @defgroup CAN_filter_number   CAN 滤波器编号范围校验
  * @{
  */
#define IS_CAN_FILTER_NUMBER(NUMBER) ((NUMBER) <= 27)
/**
  * @}
  */

/** @defgroup CAN_filter_mode   CAN 滤波器模式
  * @{
  */
/** @brief 标识符屏蔽位（掩码）模式 */
#define CAN_FilterMode_IdMask       ((uint8_t)0x00)
/** @brief 标识符列表（白名单）模式 */
#define CAN_FilterMode_IdList       ((uint8_t)0x01)

#define IS_CAN_FILTER_MODE(MODE) (((MODE) == CAN_FilterMode_IdMask) || \
                                  ((MODE) == CAN_FilterMode_IdList))
/**
  * @}
  */

/** @defgroup CAN_filter_scale   CAN 滤波器位宽
  * @{
  */
/** @brief 两个 16 位滤波器 */
#define CAN_FilterScale_16bit       ((uint8_t)0x00)
/** @brief 单个 32 位滤波器 */
#define CAN_FilterScale_32bit       ((uint8_t)0x01)

#define IS_CAN_FILTER_SCALE(SCALE) (((SCALE) == CAN_FilterScale_16bit) || \
                                    ((SCALE) == CAN_FilterScale_32bit))
/**
  * @}
  */

/** @defgroup CAN_filter_FIFO   CAN 滤波器关联接收 FIFO
  * @{
  */
/** @brief 分配至接收 FIFO 0 */
#define CAN_Filter_FIFO0             ((uint8_t)0x00)
/** @brief 分配至接收 FIFO 1 */
#define CAN_Filter_FIFO1             ((uint8_t)0x01)
#define IS_CAN_FILTER_FIFO(FIFO) (((FIFO) == CAN_FilterFIFO0) || \
                                  ((FIFO) == CAN_FilterFIFO1))

/* 兼容旧宏 */
#define CAN_FilterFIFO0  CAN_Filter_FIFO0
#define CAN_FilterFIFO1  CAN_Filter_FIFO1
/**
  * @}
  */

/** @defgroup CAN_Start_bank_filter_for_slave_CAN   从 CAN2 起始滤波器编号校验
  * @{
  */
#define IS_CAN_BANKNUMBER(BANKNUMBER) (((BANKNUMBER) >= 1) && ((BANKNUMBER) <= 27))
/**
  * @}
  */

/** @defgroup CAN_Tx   CAN 发送参数范围校验
  * @{
  */
#define IS_CAN_TRANSMITMAILBOX(TRANSMITMAILBOX) ((TRANSMITMAILBOX) <= ((uint8_t)0x02))
#define IS_CAN_STDID(STDID)   ((STDID) <= ((uint32_t)0x7FF))
#define IS_CAN_EXTID(EXTID)   ((EXTID) <= ((uint32_t)0x1FFFFFFF))
#define IS_CAN_DLC(DLC)       ((DLC) <= ((uint8_t)0x08))
/**
  * @}
  */

/** @defgroup CAN_identifier_type   CAN 标识符类型
  * @{
  */
/** @brief 标准标识符（11 位） */
#define CAN_Id_Standard             ((uint32_t)0x00000000)
/** @brief 扩展标识符（29 位） */
#define CAN_Id_Extended             ((uint32_t)0x00000004)
#define IS_CAN_IDTYPE(IDTYPE) (((IDTYPE) == CAN_Id_Standard) || \
                               ((IDTYPE) == CAN_Id_Extended))

/* 兼容旧宏 */
#define CAN_ID_STD      CAN_Id_Standard
#define CAN_ID_EXT      CAN_Id_Extended
/**
  * @}
  */

/** @defgroup CAN_remote_transmission_request   CAN 帧类型（数据帧/遥控帧）
  * @{
  */
/** @brief 数据帧 */
#define CAN_RTR_Data                ((uint32_t)0x00000000)
/** @brief 遥控帧（远程请求帧） */
#define CAN_RTR_Remote              ((uint32_t)0x00000002)
#define IS_CAN_RTR(RTR) (((RTR) == CAN_RTR_Data) || ((RTR) == CAN_RTR_Remote))

/* 兼容旧宏 */
#define CAN_RTR_DATA     CAN_RTR_Data
#define CAN_RTR_REMOTE   CAN_RTR_Remote
/**
  * @}
  */

/** @defgroup CAN_transmit_constants   CAN 发送状态常量
  * @{
  */
/** @brief 发送失败 */
#define CAN_TxStatus_Failed         ((uint8_t)0x00)
/** @brief 发送成功 */
#define CAN_TxStatus_Ok             ((uint8_t)0x01)
/** @brief 发送挂起中 */
#define CAN_TxStatus_Pending        ((uint8_t)0x02)
/** @brief 无可用空闲发送邮箱 */
#define CAN_TxStatus_NoMailBox      ((uint8_t)0x04)
/* 兼容旧宏 */
#define CANTXFAILED                  CAN_TxStatus_Failed
#define CANTXOK                      CAN_TxStatus_Ok
#define CANTXPENDING                 CAN_TxStatus_Pending
#define CAN_NO_MB                    CAN_TxStatus_NoMailBox
/**
  * @}
  */

/** @defgroup CAN_receive_FIFO_number_constants   CAN 接收 FIFO 编号
  * @{
  */
/** @brief 接收 FIFO 0 */
#define CAN_FIFO0                 ((uint8_t)0x00)
/** @brief 接收 FIFO 1 */
#define CAN_FIFO1                 ((uint8_t)0x01)

#define IS_CAN_FIFO(FIFO) (((FIFO) == CAN_FIFO0) || ((FIFO) == CAN_FIFO1))
/**
  * @}
  */

/** @defgroup CAN_sleep_constants   CAN 睡眠状态常量
  * @{
  */
/** @brief 未能进入睡眠模式 */
#define CAN_Sleep_Failed     ((uint8_t)0x00)
/** @brief 已成功进入睡眠模式 */
#define CAN_Sleep_Ok         ((uint8_t)0x01)

/* 兼容旧宏 */
#define CANSLEEPFAILED   CAN_Sleep_Failed
#define CANSLEEPOK       CAN_Sleep_Ok
/**
  * @}
  */

/** @defgroup CAN_wake_up_constants   CAN 唤醒状态常量
  * @{
  */
/** @brief 未能退出睡眠模式 */
#define CAN_WakeUp_Failed        ((uint8_t)0x00)
/** @brief 已成功退出睡眠模式 */
#define CAN_WakeUp_Ok            ((uint8_t)0x01)

/* 兼容旧宏 */
#define CANWAKEUPFAILED   CAN_WakeUp_Failed
#define CANWAKEUPOK       CAN_WakeUp_Ok
/**
  * @}
  */

/**
  * @defgroup CAN_Error_Code_constants   CAN 最近错误码（LEC）定义
  * @{
  */
/** @brief 无错误 */
#define CAN_ErrorCode_NoErr           ((uint8_t)0x00)
/** @brief 位填充错误（Stuff Error） */
#define CAN_ErrorCode_StuffErr        ((uint8_t)0x10)
/** @brief 格式错误（Form Error） */
#define CAN_ErrorCode_FormErr         ((uint8_t)0x20)
/** @brief 应答错误（ACK Error） */
#define CAN_ErrorCode_ACKErr          ((uint8_t)0x30)
/** @brief 隐性位错误（Bit Recessive Error） */
#define CAN_ErrorCode_BitRecessiveErr ((uint8_t)0x40)
/** @brief 显性位错误（Bit Dominant Error） */
#define CAN_ErrorCode_BitDominantErr  ((uint8_t)0x50)
/** @brief CRC 校验错误 */
#define CAN_ErrorCode_CRCErr          ((uint8_t)0x60)
/** @brief 软件置位错误标志 */
#define CAN_ErrorCode_SoftwareSetErr  ((uint8_t)0x70)
/**
  * @}
  */

/** @defgroup CAN_flags   CAN 状态标志位定义
  * @{
  */
/* 最高半字节为 0x3XXXXXXX 的标志位可同时用于 CAN_GetFlagStatus() 与 CAN_ClearFlag()； */
/* 最高半字节为 0x1XXXXXXX 的标志位仅可用于 CAN_GetFlagStatus()。 */

/* 发送标志位 */
/** @brief 发送邮箱 0 请求完成标志 */
#define CAN_FLAG_RQCP0             ((uint32_t)0x38000001)
/** @brief 发送邮箱 1 请求完成标志 */
#define CAN_FLAG_RQCP1             ((uint32_t)0x38000100)
/** @brief 发送邮箱 2 请求完成标志 */
#define CAN_FLAG_RQCP2             ((uint32_t)0x38010000)

/* 接收标志位 */
/** @brief FIFO 0 有挂起报文标志 */
#define CAN_FLAG_FMP0              ((uint32_t)0x12000003)
/** @brief FIFO 0 满标志 */
#define CAN_FLAG_FF0               ((uint32_t)0x32000008)
/** @brief FIFO 0 溢出标志 */
#define CAN_FLAG_FOV0              ((uint32_t)0x32000010)
/** @brief FIFO 1 有挂起报文标志 */
#define CAN_FLAG_FMP1              ((uint32_t)0x14000003)
/** @brief FIFO 1 满标志 */
#define CAN_FLAG_FF1               ((uint32_t)0x34000008)
/** @brief FIFO 1 溢出标志 */
#define CAN_FLAG_FOV1              ((uint32_t)0x34000010)

/* 运行模式标志位 */
/** @brief 唤醒标志 */
#define CAN_FLAG_WKU               ((uint32_t)0x31000008)
/** @brief 睡眠应答标志（当 SLKIE=0 禁用中断时，需轮询 SLAK 位而非 SLAKI） */
#define CAN_FLAG_SLAK              ((uint32_t)0x31000012)

/* 错误标志位 */
/** @brief 错误警告标志（EWG） */
#define CAN_FLAG_EWG               ((uint32_t)0x10F00001)
/** @brief 错误被动标志（EPV） */
#define CAN_FLAG_EPV               ((uint32_t)0x10F00002)
/** @brief 离线标志（Bus-Off） */
#define CAN_FLAG_BOF               ((uint32_t)0x10F00004)
/** @brief 最近错误码标志（LEC） */
#define CAN_FLAG_LEC               ((uint32_t)0x30F00070)

#define IS_CAN_GET_FLAG(FLAG) (((FLAG) == CAN_FLAG_LEC)  || ((FLAG) == CAN_FLAG_BOF)   || \
                               ((FLAG) == CAN_FLAG_EPV)  || ((FLAG) == CAN_FLAG_EWG)   || \
                               ((FLAG) == CAN_FLAG_WKU)  || ((FLAG) == CAN_FLAG_FOV0)  || \
                               ((FLAG) == CAN_FLAG_FF0)  || ((FLAG) == CAN_FLAG_FMP0)  || \
                               ((FLAG) == CAN_FLAG_FOV1) || ((FLAG) == CAN_FLAG_FF1)   || \
                               ((FLAG) == CAN_FLAG_FMP1) || ((FLAG) == CAN_FLAG_RQCP2) || \
                               ((FLAG) == CAN_FLAG_RQCP1)|| ((FLAG) == CAN_FLAG_RQCP0) || \
                               ((FLAG) == CAN_FLAG_SLAK ))

#define IS_CAN_CLEAR_FLAG(FLAG)(((FLAG) == CAN_FLAG_LEC) || ((FLAG) == CAN_FLAG_RQCP2) || \
                                ((FLAG) == CAN_FLAG_RQCP1)  || ((FLAG) == CAN_FLAG_RQCP0) || \
                                ((FLAG) == CAN_FLAG_FF0)  || ((FLAG) == CAN_FLAG_FOV0) ||\
                                ((FLAG) == CAN_FLAG_FF1) || ((FLAG) == CAN_FLAG_FOV1) || \
                                ((FLAG) == CAN_FLAG_WKU) || ((FLAG) == CAN_FLAG_SLAK))
/**
  * @}
  */


/** @defgroup CAN_interrupts   CAN 中断源定义
  * @{
  */
/** @brief 发送邮箱空中断 */
#define CAN_IT_TME                  ((uint32_t)0x00000001)

/* 接收中断 */
/** @brief FIFO 0 报文挂起中断 */
#define CAN_IT_FMP0                 ((uint32_t)0x00000002)
/** @brief FIFO 0 满中断 */
#define CAN_IT_FF0                  ((uint32_t)0x00000004)
/** @brief FIFO 0 溢出中断 */
#define CAN_IT_FOV0                 ((uint32_t)0x00000008)
/** @brief FIFO 1 报文挂起中断 */
#define CAN_IT_FMP1                 ((uint32_t)0x00000010)
/** @brief FIFO 1 满中断 */
#define CAN_IT_FF1                  ((uint32_t)0x00000020)
/** @brief FIFO 1 溢出中断 */
#define CAN_IT_FOV1                 ((uint32_t)0x00000040)

/* 运行模式中断 */
/** @brief 唤醒中断 */
#define CAN_IT_WKU                  ((uint32_t)0x00010000)
/** @brief 睡眠应答中断 */
#define CAN_IT_SLK                  ((uint32_t)0x00020000)

/* 错误中断 */
/** @brief 错误警告中断 */
#define CAN_IT_EWG                  ((uint32_t)0x00000100)
/** @brief 错误被动中断 */
#define CAN_IT_EPV                  ((uint32_t)0x00000200)
/** @brief 离线（Bus-Off）中断 */
#define CAN_IT_BOF                  ((uint32_t)0x00000400)
/** @brief 最近错误码中断 */
#define CAN_IT_LEC                  ((uint32_t)0x00000800)
/** @brief 错误总中断 */
#define CAN_IT_ERR                  ((uint32_t)0x00008000)

/* 以中断命名的旧标志宏（仅用于固件兼容） */
#define CAN_IT_RQCP0   CAN_IT_TME
#define CAN_IT_RQCP1   CAN_IT_TME
#define CAN_IT_RQCP2   CAN_IT_TME


#define IS_CAN_IT(IT)        (((IT) == CAN_IT_TME) || ((IT) == CAN_IT_FMP0)  ||\
                             ((IT) == CAN_IT_FF0)  || ((IT) == CAN_IT_FOV0)  ||\
                             ((IT) == CAN_IT_FMP1) || ((IT) == CAN_IT_FF1)   ||\
                             ((IT) == CAN_IT_FOV1) || ((IT) == CAN_IT_EWG)   ||\
                             ((IT) == CAN_IT_EPV)  || ((IT) == CAN_IT_BOF)   ||\
                             ((IT) == CAN_IT_LEC)  || ((IT) == CAN_IT_ERR)   ||\
                             ((IT) == CAN_IT_WKU)  || ((IT) == CAN_IT_SLK))

#define IS_CAN_CLEAR_IT(IT) (((IT) == CAN_IT_TME) || ((IT) == CAN_IT_FF0)    ||\
                             ((IT) == CAN_IT_FOV0)|| ((IT) == CAN_IT_FF1)    ||\
                             ((IT) == CAN_IT_FOV1)|| ((IT) == CAN_IT_EWG)    ||\
                             ((IT) == CAN_IT_EPV) || ((IT) == CAN_IT_BOF)    ||\
                             ((IT) == CAN_IT_LEC) || ((IT) == CAN_IT_ERR)    ||\
                             ((IT) == CAN_IT_WKU) || ((IT) == CAN_IT_SLK))
/**
  * @}
  */

/**
  * @}
  */

/* 导出宏 ----------------------------------------------------------------------*/
/* 导出函数 --------------------------------------------------------------------*/

/* 将 CAN 配置恢复为默认复位状态的函数 ***************************************/
void CAN_DeInit(CAN_TypeDef* CANx);

/* 初始化与配置函数 ***********************************************************/
uint8_t CAN_Init(CAN_TypeDef* CANx, CAN_InitTypeDef* CAN_InitStruct);
#if defined(STM32F413_423xx)
void CAN_FilterInit(CAN_TypeDef* CANx, CAN_FilterInitTypeDef* CAN_FilterInitStruct);
#else
void CAN_FilterInit(CAN_FilterInitTypeDef* CAN_FilterInitStruct);
#endif /* STM32F413_423xx */
void CAN_StructInit(CAN_InitTypeDef* CAN_InitStruct);
#if defined(STM32F413_423xx)
void CAN_SlaveStartBank(CAN_TypeDef* CANx, uint8_t CAN_BankNumber);
#else
void CAN_SlaveStartBank(uint8_t CAN_BankNumber);
#endif /* STM32F413_423xx */
void CAN_DBGFreeze(CAN_TypeDef* CANx, FunctionalState NewState);
void CAN_TTComModeCmd(CAN_TypeDef* CANx, FunctionalState NewState);

/* CAN 帧发送函数 *************************************************************/
uint8_t CAN_Transmit(CAN_TypeDef* CANx, CanTxMsg* TxMessage);
uint8_t CAN_TransmitStatus(CAN_TypeDef* CANx, uint8_t TransmitMailbox);
void CAN_CancelTransmit(CAN_TypeDef* CANx, uint8_t Mailbox);

/* CAN 帧接收函数 *************************************************************/
void CAN_Receive(CAN_TypeDef* CANx, uint8_t FIFONumber, CanRxMsg* RxMessage);
void CAN_FIFORelease(CAN_TypeDef* CANx, uint8_t FIFONumber);
uint8_t CAN_MessagePending(CAN_TypeDef* CANx, uint8_t FIFONumber);

/* 运行模式切换函数 ***********************************************************/
uint8_t CAN_OperatingModeRequest(CAN_TypeDef* CANx, uint8_t CAN_OperatingMode);
uint8_t CAN_Sleep(CAN_TypeDef* CANx);
uint8_t CAN_WakeUp(CAN_TypeDef* CANx);

/* CAN 总线错误管理函数 *******************************************************/
uint8_t CAN_GetLastErrorCode(CAN_TypeDef* CANx);
uint8_t CAN_GetReceiveErrorCounter(CAN_TypeDef* CANx);
uint8_t CAN_GetLSBTransmitErrorCounter(CAN_TypeDef* CANx);

/* 中断与标志位管理函数 *******************************************************/
void CAN_ITConfig(CAN_TypeDef* CANx, uint32_t CAN_IT, FunctionalState NewState);
FlagStatus CAN_GetFlagStatus(CAN_TypeDef* CANx, uint32_t CAN_FLAG);
void CAN_ClearFlag(CAN_TypeDef* CANx, uint32_t CAN_FLAG);
ITStatus CAN_GetITStatus(CAN_TypeDef* CANx, uint32_t CAN_IT);
void CAN_ClearITPendingBit(CAN_TypeDef* CANx, uint32_t CAN_IT);

#ifdef __cplusplus
}
#endif

#endif /* __STM32F4xx_CAN_H */

/**
  * @}
  */

/**
  * @}
  */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
