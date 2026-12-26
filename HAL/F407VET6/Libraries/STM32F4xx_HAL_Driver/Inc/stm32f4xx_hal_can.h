/**
  ******************************************************************************
  * @file    stm32f4xx_hal_can.h
  * @author  MCD Application Team
  * @brief   CAN HAL 模块头文件。
  * @note    【STM32F407 双 CAN 架构与波特率公式】
  *          - STM32F407 具备双 CAN 控制器：CAN1（主）/ CAN2（从），均挂载于 APB1（最高 42MHz），
  *            二者共享 28 组验收滤波器（FilterBank 0~27）。
  *          - @warning 使能 CAN2 时钟前必须先开启 CAN1 时钟（__HAL_RCC_CAN1_CLK_ENABLE()），
  *            否则 CAN2 无法访问共享滤波器 RAM 并导致收发异常。
  *          - APB1 = 42MHz 下的典型波特率计算公式：
  *            Baud = 42MHz / (Prescaler * (1 + BS1 + BS2))
  *            示例：
  *            - 1Mbps   ：Prescaler = 3,  BS1 = 10TQ, BS2 = 3TQ（采样点 11/14 ≈ 78.6%）
  *            - 500kbps ：Prescaler = 7,  BS1 = 8TQ,  BS2 = 3TQ（采样点 9/12  = 75.0%）
  *            - 250kbps ：Prescaler = 14, BS1 = 8TQ,  BS2 = 3TQ（采样点 9/12  = 75.0%）
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2016 STMicroelectronics.
  * 保留所有权利。
  *
  * 本软件根据可在该软件组件根目录下的 LICENSE 文件中找到的条款获得许可。
  * 如果本软件未随附 LICENSE 文件，则按“原样 (AS-IS)”提供。
  *
  ******************************************************************************
  */

/* 防止递归包含的宏定义 ------------------------------------------------------*/
#ifndef STM32F4xx_HAL_CAN_H
#define STM32F4xx_HAL_CAN_H

#ifdef __cplusplus
extern "C" {
#endif

/* 包含的头文件 --------------------------------------------------------------*/
#include "stm32f4xx_hal_def.h"

/** @addtogroup STM32F4xx_HAL_Driver
  * @{
  */

#if defined (CAN1)
/** @addtogroup CAN
  * @{
  */

/* 导出类型 ------------------------------------------------------------------*/
/** @defgroup CAN_Exported_Types CAN 导出类型
  * @{
  */
/**
  * @brief  HAL CAN 状态结构体定义
  */
typedef enum
{
  HAL_CAN_STATE_RESET             = 0x00U,  /*!< CAN 尚未初始化或已禁用       */
  HAL_CAN_STATE_READY             = 0x01U,  /*!< CAN 已初始化并就绪可用       */
  HAL_CAN_STATE_LISTENING         = 0x02U,  /*!< CAN 已启动并处于监听接收状态 */
  HAL_CAN_STATE_SLEEP_PENDING     = 0x03U,  /*!< CAN 睡眠请求挂起中           */
  HAL_CAN_STATE_SLEEP_ACTIVE      = 0x04U,  /*!< CAN 已进入睡眠模式           */
  HAL_CAN_STATE_ERROR             = 0x05U   /*!< CAN 错误状态                 */

} HAL_CAN_StateTypeDef;

/**
  * @brief  CAN 初始化结构体定义
  * @note   APB1 = 42MHz 时波特率公式：Baud = 42MHz / (Prescaler * (1 + BS1 + BS2))
  */
typedef struct
{
  uint32_t Prescaler;                  /*!< 指定单个时间量子（TQ）的时钟分频系数。
                                            该参数必须为 Min_Data = 1 至 Max_Data = 1024 之间的整数。 */

  uint32_t Mode;                       /*!< 指定 CAN 工作模式。
                                            该参数可以是 @ref CAN_operating_mode 的取值之一 */

  uint32_t SyncJumpWidth;              /*!< 指定再同步时 CAN 硬件允许延长或缩短位时间的最大时间量子数（SJW）。
                                            该参数可以是 @ref CAN_synchronisation_jump_width 的取值之一 */

  uint32_t TimeSeg1;                   /*!< 指定位段 1（BS1）包含的时间量子数。
                                            该参数可以是 @ref CAN_time_quantum_in_bit_segment_1 的取值之一 */

  uint32_t TimeSeg2;                   /*!< 指定位段 2（BS2）包含的时间量子数。
                                            该参数可以是 @ref CAN_time_quantum_in_bit_segment_2 的取值之一 */

  FunctionalState TimeTriggeredMode;   /*!< 使能或禁用时间触发通信模式（TTCM）。
                                            该参数可设为 ENABLE 或 DISABLE。 */

  FunctionalState AutoBusOff;          /*!< 使能或禁用自动离线管理（ABOM）。
                                            该参数可设为 ENABLE 或 DISABLE。 */

  FunctionalState AutoWakeUp;          /*!< 使能或禁用自动唤醒模式（AWUM）。
                                            该参数可设为 ENABLE 或 DISABLE。 */

  FunctionalState AutoRetransmission;  /*!< 使能或禁用报文自动重传（DISABLE 即非自动重传 NART=1）。
                                            该参数可设为 ENABLE 或 DISABLE。 */

  FunctionalState ReceiveFifoLocked;   /*!< 使能或禁用接收 FIFO 锁定模式（RFLM，溢出时丢弃新报文而非覆盖旧报文）。
                                            该参数可设为 ENABLE 或 DISABLE。 */

  FunctionalState TransmitFifoPriority;/*!< 使能或禁用发送 FIFO 优先级模式（TXFP，按请求顺序发送而非按 ID 优先级）。
                                            该参数可设为 ENABLE 或 DISABLE。 */

} CAN_InitTypeDef;

/**
  * @brief  CAN 验收滤波器配置结构体定义
  */
typedef struct
{
  uint32_t FilterIdHigh;          /*!< 指定滤波器 ID 高半字（32 位配置的高 16 位，或 16 位配置的第 1 个 ID）。
                                       该参数必须为 Min_Data = 0x0000 至 Max_Data = 0xFFFF 之间的数值。 */

  uint32_t FilterIdLow;           /*!< 指定滤波器 ID 低半字（32 位配置的低 16 位，或 16 位配置的第 2 个 ID）。
                                       该参数必须为 Min_Data = 0x0000 至 Max_Data = 0xFFFF 之间的数值。 */

  uint32_t FilterMaskIdHigh;      /*!< 指定滤波器掩码或 ID 高半字（取决于掩码/列表模式；
                                       32 位配置的高 16 位，或 16 位配置的第 1 个掩码/ID）。
                                       该参数必须为 Min_Data = 0x0000 至 Max_Data = 0xFFFF 之间的数值。 */

  uint32_t FilterMaskIdLow;       /*!< 指定滤波器掩码或 ID 低半字（取决于掩码/列表模式；
                                       32 位配置的低 16 位，或 16 位配置的第 2 个掩码/ID）。
                                       该参数必须为 Min_Data = 0x0000 至 Max_Data = 0xFFFF 之间的数值。 */

  uint32_t FilterFIFOAssignment;  /*!< 指定该滤波器匹配后的报文送入的接收 FIFO（0 或 1）。
                                       该参数可以是 @ref CAN_filter_FIFO 的取值之一 */

  uint32_t FilterBank;            /*!< 指定要初始化的滤波器组编号。
                                       单 CAN 实例（14 组独立滤波器）：Min_Data = 0 至 Max_Data = 13。
                                       F407 双 CAN 实例（CAN1/CAN2 共享 28 组滤波器）：Min_Data = 0 至 Max_Data = 27。 */

  uint32_t FilterMode;            /*!< 指定滤波器模式（掩码模式或列表模式）。
                                       该参数可以是 @ref CAN_filter_mode 的取值之一 */

  uint32_t FilterScale;           /*!< 指定滤波器位宽（双 16 位或单 32 位）。
                                       该参数可以是 @ref CAN_filter_scale 的取值之一 */

  uint32_t FilterActivation;      /*!< 使能或禁用该滤波器组。
                                       该参数可以是 @ref CAN_filter_activation 的取值之一 */

  uint32_t SlaveStartFilterBank;  /*!< 选择从 CAN 实例（CAN2）的起始滤波器组编号。
                                       单 CAN 实例下该参数无意义；
                                       F407 双 CAN 实例下，编号小于该值的滤波器组分配给主实例（CAN1），
                                       编号大于等于该值的滤波器组分配给从实例（CAN2）。
                                       该参数必须为 Min_Data = 0 至 Max_Data = 27 之间的数值。 */

} CAN_FilterTypeDef;

/**
  * @brief  CAN 发送报文头结构体定义
  */
typedef struct
{
  uint32_t StdId;    /*!< 指定标准帧标识符（11 位）。
                          该参数必须为 Min_Data = 0 至 Max_Data = 0x7FF 之间的数值。 */

  uint32_t ExtId;    /*!< 指定扩展帧标识符（29 位）。
                          该参数必须为 Min_Data = 0 至 Max_Data = 0x1FFFFFFF 之间的数值。 */

  uint32_t IDE;      /*!< 指定待发送报文的标识符类型（标准帧或扩展帧）。
                          该参数可以是 @ref CAN_identifier_type 的取值之一 */

  uint32_t RTR;      /*!< 指定待发送报文的帧类型（数据帧或远程帧）。
                          该参数可以是 @ref CAN_remote_transmission_request 的取值之一 */

  uint32_t DLC;      /*!< 指定待发送报文的数据场长度（字节数）。
                          该参数必须为 Min_Data = 0 至 Max_Data = 8 之间的数值。 */

  FunctionalState TransmitGlobalTime; /*!< 指定是否在帧起始时捕获时间戳计数器值，
                          并在 DATA6/DATA7 中替代 pData[6]/pData[7] 发送。
                          @note 必须先使能时间触发通信模式（TimeTriggeredMode）。
                          @note DLC 必须设为 8 字节才能发送该 2 字节时间戳。
                          该参数可设为 ENABLE 或 DISABLE。 */

} CAN_TxHeaderTypeDef;

/**
  * @brief  CAN 接收报文头结构体定义
  */
typedef struct
{
  uint32_t StdId;    /*!< 标准帧标识符（11 位）。
                          取值范围：Min_Data = 0 至 Max_Data = 0x7FF。 */

  uint32_t ExtId;    /*!< 扩展帧标识符（29 位）。
                          取值范围：Min_Data = 0 至 Max_Data = 0x1FFFFFFF。 */

  uint32_t IDE;      /*!< 接收报文的标识符类型。
                          该参数可以是 @ref CAN_identifier_type 的取值之一 */

  uint32_t RTR;      /*!< 接收报文的帧类型。
                          该参数可以是 @ref CAN_remote_transmission_request 的取值之一 */

  uint32_t DLC;      /*!< 接收报文的数据场长度（字节数）。
                          取值范围：Min_Data = 0 至 Max_Data = 8。 */

  uint32_t Timestamp; /*!< 帧起始接收时捕获的时间戳计数器值。
                          @note 必须使能时间触发通信模式（TimeTriggeredMode）。
                          取值范围：Min_Data = 0 至 Max_Data = 0xFFFF。 */

  uint32_t FilterMatchIndex; /*!< 命中的验收滤波器条目索引。
                          取值范围：Min_Data = 0 至 Max_Data = 0xFF。 */

} CAN_RxHeaderTypeDef;

/**
  * @brief  CAN 句柄结构体定义
  */
#if USE_HAL_CAN_REGISTER_CALLBACKS == 1
typedef struct __CAN_HandleTypeDef
#else
typedef struct
#endif /* USE_HAL_CAN_REGISTER_CALLBACKS */
{
  CAN_TypeDef                 *Instance;                 /*!< 寄存器基地址 */

  CAN_InitTypeDef             Init;                      /*!< CAN 初始化参数 */

  __IO HAL_CAN_StateTypeDef   State;                     /*!< CAN 通信状态 */

  __IO uint32_t               ErrorCode;                 /*!< CAN 错误代码。
                                                              该参数可以是 @ref CAN_Error_Code 的取值之一 */

#if USE_HAL_CAN_REGISTER_CALLBACKS == 1
  void (* TxMailbox0CompleteCallback)(struct __CAN_HandleTypeDef *hcan);/*!< CAN 发送邮箱 0 完成回调函数        */
  void (* TxMailbox1CompleteCallback)(struct __CAN_HandleTypeDef *hcan);/*!< CAN 发送邮箱 1 完成回调函数        */
  void (* TxMailbox2CompleteCallback)(struct __CAN_HandleTypeDef *hcan);/*!< CAN 发送邮箱 2 完成回调函数        */
  void (* TxMailbox0AbortCallback)(struct __CAN_HandleTypeDef *hcan);   /*!< CAN 发送邮箱 0 中止回调函数        */
  void (* TxMailbox1AbortCallback)(struct __CAN_HandleTypeDef *hcan);   /*!< CAN 发送邮箱 1 中止回调函数        */
  void (* TxMailbox2AbortCallback)(struct __CAN_HandleTypeDef *hcan);   /*!< CAN 发送邮箱 2 中止回调函数        */
  void (* RxFifo0MsgPendingCallback)(struct __CAN_HandleTypeDef *hcan); /*!< CAN 接收 FIFO0 有报文挂起回调函数  */
  void (* RxFifo0FullCallback)(struct __CAN_HandleTypeDef *hcan);       /*!< CAN 接收 FIFO0 满回调函数          */
  void (* RxFifo1MsgPendingCallback)(struct __CAN_HandleTypeDef *hcan); /*!< CAN 接收 FIFO1 有报文挂起回调函数  */
  void (* RxFifo1FullCallback)(struct __CAN_HandleTypeDef *hcan);       /*!< CAN 接收 FIFO1 满回调函数          */
  void (* SleepCallback)(struct __CAN_HandleTypeDef *hcan);             /*!< CAN 睡眠回调函数                   */
  void (* WakeUpFromRxMsgCallback)(struct __CAN_HandleTypeDef *hcan);   /*!< CAN 收到报文唤醒回调函数           */
  void (* ErrorCallback)(struct __CAN_HandleTypeDef *hcan);             /*!< CAN 错误回调函数                   */

  void (* MspInitCallback)(struct __CAN_HandleTypeDef *hcan);           /*!< CAN Msp 初始化回调函数             */
  void (* MspDeInitCallback)(struct __CAN_HandleTypeDef *hcan);         /*!< CAN Msp 反初始化回调函数           */

#endif /* (USE_HAL_CAN_REGISTER_CALLBACKS) */
} CAN_HandleTypeDef;

#if USE_HAL_CAN_REGISTER_CALLBACKS == 1
/**
  * @brief  HAL CAN 通用回调函数 ID 枚举定义
  */
typedef enum
{
  HAL_CAN_TX_MAILBOX0_COMPLETE_CB_ID       = 0x00U,    /*!< CAN 发送邮箱 0 完成回调函数 ID          */
  HAL_CAN_TX_MAILBOX1_COMPLETE_CB_ID       = 0x01U,    /*!< CAN 发送邮箱 1 完成回调函数 ID          */
  HAL_CAN_TX_MAILBOX2_COMPLETE_CB_ID       = 0x02U,    /*!< CAN 发送邮箱 2 完成回调函数 ID          */
  HAL_CAN_TX_MAILBOX0_ABORT_CB_ID          = 0x03U,    /*!< CAN 发送邮箱 0 中止回调函数 ID          */
  HAL_CAN_TX_MAILBOX1_ABORT_CB_ID          = 0x04U,    /*!< CAN 发送邮箱 1 中止回调函数 ID          */
  HAL_CAN_TX_MAILBOX2_ABORT_CB_ID          = 0x05U,    /*!< CAN 发送邮箱 2 中止回调函数 ID          */
  HAL_CAN_RX_FIFO0_MSG_PENDING_CB_ID       = 0x06U,    /*!< CAN 接收 FIFO0 有报文挂起回调函数 ID    */
  HAL_CAN_RX_FIFO0_FULL_CB_ID              = 0x07U,    /*!< CAN 接收 FIFO0 满回调函数 ID            */
  HAL_CAN_RX_FIFO1_MSG_PENDING_CB_ID       = 0x08U,    /*!< CAN 接收 FIFO1 有报文挂起回调函数 ID    */
  HAL_CAN_RX_FIFO1_FULL_CB_ID              = 0x09U,    /*!< CAN 接收 FIFO1 满回调函数 ID            */
  HAL_CAN_SLEEP_CB_ID                      = 0x0AU,    /*!< CAN 睡眠回调函数 ID                     */
  HAL_CAN_WAKEUP_FROM_RX_MSG_CB_ID         = 0x0BU,    /*!< CAN 收到报文唤醒回调函数 ID             */
  HAL_CAN_ERROR_CB_ID                      = 0x0CU,    /*!< CAN 错误回调函数 ID                     */

  HAL_CAN_MSPINIT_CB_ID                    = 0x0DU,    /*!< CAN MspInit 回调函数 ID                 */
  HAL_CAN_MSPDEINIT_CB_ID                  = 0x0EU,    /*!< CAN MspDeInit 回调函数 ID               */

} HAL_CAN_CallbackIDTypeDef;

/**
  * @brief  HAL CAN 回调函数指针定义
  */
typedef  void (*pCAN_CallbackTypeDef)(CAN_HandleTypeDef *hcan); /*!< 指向 CAN 回调函数的指针 */

#endif /* USE_HAL_CAN_REGISTER_CALLBACKS */
/**
  * @}
  */

/* 导出常量 ------------------------------------------------------------------*/

/** @defgroup CAN_Exported_Constants CAN 导出常量
  * @{
  */

/** @defgroup CAN_Error_Code CAN 错误代码
  * @{
  */
/** @brief 无错误 */
#define HAL_CAN_ERROR_NONE            (0x00000000U)
/** @brief 协议错误警告（EWG） */
#define HAL_CAN_ERROR_EWG             (0x00000001U)
/** @brief 错误被动状态（EPV） */
#define HAL_CAN_ERROR_EPV             (0x00000002U)
/** @brief 总线离线错误（Bus-Off） */
#define HAL_CAN_ERROR_BOF             (0x00000004U)
/** @brief 位填充错误（Stuff Error） */
#define HAL_CAN_ERROR_STF             (0x00000008U)
/** @brief 格式错误（Form Error） */
#define HAL_CAN_ERROR_FOR             (0x00000010U)
/** @brief 应答错误（ACK Error，常见于无其他节点应答或终端电阻缺失） */
#define HAL_CAN_ERROR_ACK             (0x00000020U)
/** @brief 隐性位错误（Bit Recessive Error） */
#define HAL_CAN_ERROR_BR              (0x00000040U)
/** @brief 显性位错误（Bit Dominant Error） */
#define HAL_CAN_ERROR_BD              (0x00000080U)
/** @brief CRC 校验错误 */
#define HAL_CAN_ERROR_CRC             (0x00000100U)
/** @brief 接收 FIFO0 溢出错误 */
#define HAL_CAN_ERROR_RX_FOV0         (0x00000200U)
/** @brief 接收 FIFO1 溢出错误 */
#define HAL_CAN_ERROR_RX_FOV1         (0x00000400U)
/** @brief 发送邮箱 0 因仲裁丢失导致发送失败 */
#define HAL_CAN_ERROR_TX_ALST0        (0x00000800U)
/** @brief 发送邮箱 0 因发送错误导致发送失败 */
#define HAL_CAN_ERROR_TX_TERR0        (0x00001000U)
/** @brief 发送邮箱 1 因仲裁丢失导致发送失败 */
#define HAL_CAN_ERROR_TX_ALST1        (0x00002000U)
/** @brief 发送邮箱 1 因发送错误导致发送失败 */
#define HAL_CAN_ERROR_TX_TERR1        (0x00004000U)
/** @brief 发送邮箱 2 因仲裁丢失导致发送失败 */
#define HAL_CAN_ERROR_TX_ALST2        (0x00008000U)
/** @brief 发送邮箱 2 因发送错误导致发送失败 */
#define HAL_CAN_ERROR_TX_TERR2        (0x00010000U)
/** @brief 超时错误 */
#define HAL_CAN_ERROR_TIMEOUT         (0x00020000U)
/** @brief 外设未初始化 */
#define HAL_CAN_ERROR_NOT_INITIALIZED (0x00040000U)
/** @brief 外设未就绪 */
#define HAL_CAN_ERROR_NOT_READY       (0x00080000U)
/** @brief 外设未启动（未调用 HAL_CAN_Start） */
#define HAL_CAN_ERROR_NOT_STARTED     (0x00100000U)
/** @brief 参数错误 */
#define HAL_CAN_ERROR_PARAM           (0x00200000U)

#if USE_HAL_CAN_REGISTER_CALLBACKS == 1
/** @brief 无效回调错误 */
#define HAL_CAN_ERROR_INVALID_CALLBACK (0x00400000U)
#endif /* USE_HAL_CAN_REGISTER_CALLBACKS */
/** @brief 内部错误 */
#define HAL_CAN_ERROR_INTERNAL        (0x00800000U)

/**
  * @}
  */

/** @defgroup CAN_InitStatus CAN 初始化状态
  * @{
  */
/** @brief CAN 初始化失败 */
#define CAN_INITSTATUS_FAILED       (0x00000000U)
/** @brief CAN 初始化成功 */
#define CAN_INITSTATUS_SUCCESS      (0x00000001U)
/**
  * @}
  */

/** @defgroup CAN_operating_mode CAN 工作模式
  * @{
  */
/** @brief 正常收发模式 */
#define CAN_MODE_NORMAL             (0x00000000U)
/** @brief 回环模式（内部自发自收，同时也输出到 TX 引脚） */
#define CAN_MODE_LOOPBACK           ((uint32_t)CAN_BTR_LBKM)
/** @brief 静默模式（只收不发，用于总线监听分析） */
#define CAN_MODE_SILENT             ((uint32_t)CAN_BTR_SILM)
/** @brief 静默回环模式（纯内部自检，不干扰外部总线） */
#define CAN_MODE_SILENT_LOOPBACK    ((uint32_t)(CAN_BTR_LBKM | CAN_BTR_SILM))
/**
  * @}
  */


/** @defgroup CAN_synchronisation_jump_width CAN 同步跳转宽度（SJW）
  * @{
  */
/** @brief 1 个时间量子（TQ） */
#define CAN_SJW_1TQ                 (0x00000000U)
/** @brief 2 个时间量子（TQ） */
#define CAN_SJW_2TQ                 ((uint32_t)CAN_BTR_SJW_0)
/** @brief 3 个时间量子（TQ） */
#define CAN_SJW_3TQ                 ((uint32_t)CAN_BTR_SJW_1)
/** @brief 4 个时间量子（TQ） */
#define CAN_SJW_4TQ                 ((uint32_t)CAN_BTR_SJW)
/**
  * @}
  */

/** @defgroup CAN_time_quantum_in_bit_segment_1 CAN 位段 1（BS1）时间量子数
  * @{
  */
/** @brief 1 个时间量子（TQ） */
#define CAN_BS1_1TQ                 (0x00000000U)
/** @brief 2 个时间量子（TQ） */
#define CAN_BS1_2TQ                 ((uint32_t)CAN_BTR_TS1_0)
/** @brief 3 个时间量子（TQ） */
#define CAN_BS1_3TQ                 ((uint32_t)CAN_BTR_TS1_1)
/** @brief 4 个时间量子（TQ） */
#define CAN_BS1_4TQ                 ((uint32_t)(CAN_BTR_TS1_1 | CAN_BTR_TS1_0))
/** @brief 5 个时间量子（TQ） */
#define CAN_BS1_5TQ                 ((uint32_t)CAN_BTR_TS1_2)
/** @brief 6 个时间量子（TQ） */
#define CAN_BS1_6TQ                 ((uint32_t)(CAN_BTR_TS1_2 | CAN_BTR_TS1_0))
/** @brief 7 个时间量子（TQ） */
#define CAN_BS1_7TQ                 ((uint32_t)(CAN_BTR_TS1_2 | CAN_BTR_TS1_1))
/** @brief 8 个时间量子（TQ） */
#define CAN_BS1_8TQ                 ((uint32_t)(CAN_BTR_TS1_2 | CAN_BTR_TS1_1 | CAN_BTR_TS1_0))
/** @brief 9 个时间量子（TQ） */
#define CAN_BS1_9TQ                 ((uint32_t)CAN_BTR_TS1_3)
/** @brief 10 个时间量子（TQ） */
#define CAN_BS1_10TQ                ((uint32_t)(CAN_BTR_TS1_3 | CAN_BTR_TS1_0))
/** @brief 11 个时间量子（TQ） */
#define CAN_BS1_11TQ                ((uint32_t)(CAN_BTR_TS1_3 | CAN_BTR_TS1_1))
/** @brief 12 个时间量子（TQ） */
#define CAN_BS1_12TQ                ((uint32_t)(CAN_BTR_TS1_3 | CAN_BTR_TS1_1 | CAN_BTR_TS1_0))
/** @brief 13 个时间量子（TQ） */
#define CAN_BS1_13TQ                ((uint32_t)(CAN_BTR_TS1_3 | CAN_BTR_TS1_2))
/** @brief 14 个时间量子（TQ） */
#define CAN_BS1_14TQ                ((uint32_t)(CAN_BTR_TS1_3 | CAN_BTR_TS1_2 | CAN_BTR_TS1_0))
/** @brief 15 个时间量子（TQ） */
#define CAN_BS1_15TQ                ((uint32_t)(CAN_BTR_TS1_3 | CAN_BTR_TS1_2 | CAN_BTR_TS1_1))
/** @brief 16 个时间量子（TQ） */
#define CAN_BS1_16TQ                ((uint32_t)CAN_BTR_TS1)
/**
  * @}
  */

/** @defgroup CAN_time_quantum_in_bit_segment_2 CAN 位段 2（BS2）时间量子数
  * @{
  */
/** @brief 1 个时间量子（TQ） */
#define CAN_BS2_1TQ                 (0x00000000U)
/** @brief 2 个时间量子（TQ） */
#define CAN_BS2_2TQ                 ((uint32_t)CAN_BTR_TS2_0)
/** @brief 3 个时间量子（TQ） */
#define CAN_BS2_3TQ                 ((uint32_t)CAN_BTR_TS2_1)
/** @brief 4 个时间量子（TQ） */
#define CAN_BS2_4TQ                 ((uint32_t)(CAN_BTR_TS2_1 | CAN_BTR_TS2_0))
/** @brief 5 个时间量子（TQ） */
#define CAN_BS2_5TQ                 ((uint32_t)CAN_BTR_TS2_2)
/** @brief 6 个时间量子（TQ） */
#define CAN_BS2_6TQ                 ((uint32_t)(CAN_BTR_TS2_2 | CAN_BTR_TS2_0))
/** @brief 7 个时间量子（TQ） */
#define CAN_BS2_7TQ                 ((uint32_t)(CAN_BTR_TS2_2 | CAN_BTR_TS2_1))
/** @brief 8 个时间量子（TQ） */
#define CAN_BS2_8TQ                 ((uint32_t)CAN_BTR_TS2)
/**
  * @}
  */

/** @defgroup CAN_filter_mode CAN 滤波器模式
  * @{
  */
/** @brief 标识符掩码模式（掩码位为 1 表示必须匹配，0 表示关心无关） */
#define CAN_FILTERMODE_IDMASK       (0x00000000U)
/** @brief 标识符列表模式（仅精确匹配的 ID 可通过） */
#define CAN_FILTERMODE_IDLIST       (0x00000001U)
/**
  * @}
  */

/** @defgroup CAN_filter_scale CAN 滤波器位宽
  * @{
  */
/** @brief 双 16 位滤波器 */
#define CAN_FILTERSCALE_16BIT       (0x00000000U)
/** @brief 单 32 位滤波器 */
#define CAN_FILTERSCALE_32BIT       (0x00000001U)
/**
  * @}
  */

/** @defgroup CAN_filter_activation CAN 滤波器使能
  * @{
  */
/** @brief 禁用滤波器组 */
#define CAN_FILTER_DISABLE          (0x00000000U)
/** @brief 使能滤波器组 */
#define CAN_FILTER_ENABLE           (0x00000001U)
/**
  * @}
  */

/** @defgroup CAN_filter_FIFO CAN 滤波器关联 FIFO
  * @{
  */
/** @brief 将匹配的报文分配给接收 FIFO 0 */
#define CAN_FILTER_FIFO0            (0x00000000U)
/** @brief 将匹配的报文分配给接收 FIFO 1 */
#define CAN_FILTER_FIFO1            (0x00000001U)
/**
  * @}
  */

/** @defgroup CAN_identifier_type CAN 标识符类型
  * @{
  */
/** @brief 标准标识符（11 位） */
#define CAN_ID_STD                  (0x00000000U)
/** @brief 扩展标识符（29 位） */
#define CAN_ID_EXT                  (0x00000004U)
/**
  * @}
  */

/** @defgroup CAN_remote_transmission_request CAN 远程传输请求（帧类型）
  * @{
  */
/** @brief 数据帧 */
#define CAN_RTR_DATA                (0x00000000U)
/** @brief 远程帧 */
#define CAN_RTR_REMOTE              (0x00000002U)
/**
  * @}
  */

/** @defgroup CAN_receive_FIFO_number CAN 接收 FIFO 编号
  * @{
  */
/** @brief CAN 接收 FIFO 0 */
#define CAN_RX_FIFO0                (0x00000000U)
/** @brief CAN 接收 FIFO 1 */
#define CAN_RX_FIFO1                (0x00000001U)
/**
  * @}
  */

/** @defgroup CAN_Tx_Mailboxes CAN 发送邮箱
  * @{
  */
/** @brief 发送邮箱 0 */
#define CAN_TX_MAILBOX0             (0x00000001U)
/** @brief 发送邮箱 1 */
#define CAN_TX_MAILBOX1             (0x00000002U)
/** @brief 发送邮箱 2 */
#define CAN_TX_MAILBOX2             (0x00000004U)
/**
  * @}
  */

/** @defgroup CAN_flags CAN 标志位
  * @{
  */
/* 发送相关标志位 */
/** @brief 邮箱 0 发送请求完成标志位 */
#define CAN_FLAG_RQCP0              (0x00000500U)
/** @brief 邮箱 0 发送成功标志位 */
#define CAN_FLAG_TXOK0              (0x00000501U)
/** @brief 邮箱 0 仲裁丢失标志位 */
#define CAN_FLAG_ALST0              (0x00000502U)
/** @brief 邮箱 0 发送错误标志位 */
#define CAN_FLAG_TERR0              (0x00000503U)
/** @brief 邮箱 1 发送请求完成标志位 */
#define CAN_FLAG_RQCP1              (0x00000508U)
/** @brief 邮箱 1 发送成功标志位 */
#define CAN_FLAG_TXOK1              (0x00000509U)
/** @brief 邮箱 1 仲裁丢失标志位 */
#define CAN_FLAG_ALST1              (0x0000050AU)
/** @brief 邮箱 1 发送错误标志位 */
#define CAN_FLAG_TERR1              (0x0000050BU)
/** @brief 邮箱 2 发送请求完成标志位 */
#define CAN_FLAG_RQCP2              (0x00000510U)
/** @brief 邮箱 2 发送成功标志位 */
#define CAN_FLAG_TXOK2              (0x00000511U)
/** @brief 邮箱 2 仲裁丢失标志位 */
#define CAN_FLAG_ALST2              (0x00000512U)
/** @brief 邮箱 2 发送错误标志位 */
#define CAN_FLAG_TERR2              (0x00000513U)
/** @brief 发送邮箱 0 空标志位 */
#define CAN_FLAG_TME0               (0x0000051AU)
/** @brief 发送邮箱 1 空标志位 */
#define CAN_FLAG_TME1               (0x0000051BU)
/** @brief 发送邮箱 2 空标志位 */
#define CAN_FLAG_TME2               (0x0000051CU)
/** @brief 邮箱 0 最低优先级标志位 */
#define CAN_FLAG_LOW0               (0x0000051DU)
/** @brief 邮箱 1 最低优先级标志位 */
#define CAN_FLAG_LOW1               (0x0000051EU)
/** @brief 邮箱 2 最低优先级标志位 */
#define CAN_FLAG_LOW2               (0x0000051FU)

/* 接收相关标志位 */
/** @brief 接收 FIFO 0 满标志位 */
#define CAN_FLAG_FF0                (0x00000203U)
/** @brief 接收 FIFO 0 溢出标志位 */
#define CAN_FLAG_FOV0               (0x00000204U)
/** @brief 接收 FIFO 1 满标志位 */
#define CAN_FLAG_FF1                (0x00000403U)
/** @brief 接收 FIFO 1 溢出标志位 */
#define CAN_FLAG_FOV1               (0x00000404U)

/* 工作模式相关标志位 */
/** @brief 初始化模式确认标志位 */
#define CAN_FLAG_INAK               (0x00000100U)
/** @brief 睡眠模式确认标志位 */
#define CAN_FLAG_SLAK               (0x00000101U)
/** @brief 错误标志位 */
#define CAN_FLAG_ERRI               (0x00000102U)
/** @brief 唤醒中断标志位 */
#define CAN_FLAG_WKU                (0x00000103U)
/** @brief 睡眠确认中断标志位 */
#define CAN_FLAG_SLAKI              (0x00000104U)

/* 错误相关标志位 */
/** @brief 错误警告标志位（EWG） */
#define CAN_FLAG_EWG                (0x00000300U)
/** @brief 错误被动标志位（EPV） */
#define CAN_FLAG_EPV                (0x00000301U)
/** @brief 总线离线标志位（Bus-Off） */
#define CAN_FLAG_BOF                (0x00000302U)
/**
  * @}
  */


/** @defgroup CAN_Interrupts CAN 中断定义
  * @{
  */
/* 发送中断 */
/** @brief 发送邮箱空中断 */
#define CAN_IT_TX_MAILBOX_EMPTY     ((uint32_t)CAN_IER_TMEIE)

/* 接收中断 */
/** @brief FIFO 0 有报文挂起中断 */
#define CAN_IT_RX_FIFO0_MSG_PENDING ((uint32_t)CAN_IER_FMPIE0)
/** @brief FIFO 0 满中断 */
#define CAN_IT_RX_FIFO0_FULL        ((uint32_t)CAN_IER_FFIE0)
/** @brief FIFO 0 溢出中断 */
#define CAN_IT_RX_FIFO0_OVERRUN     ((uint32_t)CAN_IER_FOVIE0)
/** @brief FIFO 1 有报文挂起中断 */
#define CAN_IT_RX_FIFO1_MSG_PENDING ((uint32_t)CAN_IER_FMPIE1)
/** @brief FIFO 1 满中断 */
#define CAN_IT_RX_FIFO1_FULL        ((uint32_t)CAN_IER_FFIE1)
/** @brief FIFO 1 溢出中断 */
#define CAN_IT_RX_FIFO1_OVERRUN     ((uint32_t)CAN_IER_FOVIE1)

/* 工作模式中断 */
/** @brief 唤醒中断 */
#define CAN_IT_WAKEUP               ((uint32_t)CAN_IER_WKUIE)
/** @brief 睡眠确认中断 */
#define CAN_IT_SLEEP_ACK            ((uint32_t)CAN_IER_SLKIE)

/* 错误中断 */
/** @brief 错误警告中断 */
#define CAN_IT_ERROR_WARNING        ((uint32_t)CAN_IER_EWGIE)
/** @brief 错误被动中断 */
#define CAN_IT_ERROR_PASSIVE        ((uint32_t)CAN_IER_EPVIE)
/** @brief 总线离线中断 */
#define CAN_IT_BUSOFF               ((uint32_t)CAN_IER_BOFIE)
/** @brief 上次错误代码中断 */
#define CAN_IT_LAST_ERROR_CODE      ((uint32_t)CAN_IER_LECIE)
/** @brief 总错误中断使能 */
#define CAN_IT_ERROR                ((uint32_t)CAN_IER_ERRIE)
/**
  * @}
  */

/**
  * @}
  */

/* 导出宏 --------------------------------------------------------------------*/
/** @defgroup CAN_Exported_Macros CAN 导出宏
  * @{
  */

/** @brief  复位 CAN 句柄状态
  * @param  __HANDLE__ CAN 句柄。
  * @retval 无
  */
#if USE_HAL_CAN_REGISTER_CALLBACKS == 1
#define __HAL_CAN_RESET_HANDLE_STATE(__HANDLE__) do{                                              \
                                                     (__HANDLE__)->State = HAL_CAN_STATE_RESET;   \
                                                     (__HANDLE__)->MspInitCallback = NULL;        \
                                                     (__HANDLE__)->MspDeInitCallback = NULL;      \
                                                   } while(0)
#else
#define __HAL_CAN_RESET_HANDLE_STATE(__HANDLE__) ((__HANDLE__)->State = HAL_CAN_STATE_RESET)
#endif /*USE_HAL_CAN_REGISTER_CALLBACKS */

/**
  * @brief  使能指定的 CAN 中断。
  * @param  __HANDLE__ CAN 句柄。
  * @param  __INTERRUPT__ 要使能的 CAN 中断源。
  *           该参数可以是 @arg CAN_Interrupts 的任意组合
  * @retval 无
  */
#define __HAL_CAN_ENABLE_IT(__HANDLE__, __INTERRUPT__) (((__HANDLE__)->Instance->IER) |= (__INTERRUPT__))

/**
  * @brief  禁用指定的 CAN 中断。
  * @param  __HANDLE__ CAN 句柄。
  * @param  __INTERRUPT__ 要禁用的 CAN 中断源。
  *           该参数可以是 @arg CAN_Interrupts 的任意组合
  * @retval 无
  */
#define __HAL_CAN_DISABLE_IT(__HANDLE__, __INTERRUPT__) (((__HANDLE__)->Instance->IER) &= ~(__INTERRUPT__))

/** @brief  检查指定的 CAN 中断源是否已使能。
  * @param  __HANDLE__ 指定 CAN 句柄。
  * @param  __INTERRUPT__ 指定要检查的 CAN 中断源。
  *           该参数可以是 @arg CAN_Interrupts 的取值之一
  * @retval __INTERRUPT__ 的状态（TRUE 或 FALSE）。
  */
#define __HAL_CAN_GET_IT_SOURCE(__HANDLE__, __INTERRUPT__) (((__HANDLE__)->Instance->IER) & (__INTERRUPT__))

/** @brief  检查指定的 CAN 标志位是否置位。
  * @param  __HANDLE__ 指定 CAN 句柄。
  * @param  __FLAG__ 指定要检查的标志位。
  *         该参数可以是 @arg CAN_flags 的取值之一
  * @retval __FLAG__ 的状态（TRUE 或 FALSE）。
  */
#define __HAL_CAN_GET_FLAG(__HANDLE__, __FLAG__) \
  ((((__FLAG__) >> 8U) == 5U)? ((((__HANDLE__)->Instance->TSR) & (1U << ((__FLAG__) & CAN_FLAG_MASK))) == (1U << ((__FLAG__) & CAN_FLAG_MASK))): \
   (((__FLAG__) >> 8U) == 2U)? ((((__HANDLE__)->Instance->RF0R) & (1U << ((__FLAG__) & CAN_FLAG_MASK))) == (1U << ((__FLAG__) & CAN_FLAG_MASK))): \
   (((__FLAG__) >> 8U) == 4U)? ((((__HANDLE__)->Instance->RF1R) & (1U << ((__FLAG__) & CAN_FLAG_MASK))) == (1U << ((__FLAG__) & CAN_FLAG_MASK))): \
   (((__FLAG__) >> 8U) == 1U)? ((((__HANDLE__)->Instance->MSR) & (1U << ((__FLAG__) & CAN_FLAG_MASK))) == (1U << ((__FLAG__) & CAN_FLAG_MASK))): \
   (((__FLAG__) >> 8U) == 3U)? ((((__HANDLE__)->Instance->ESR) & (1U << ((__FLAG__) & CAN_FLAG_MASK))) == (1U << ((__FLAG__) & CAN_FLAG_MASK))): 0U)

/** @brief  清除指定的 CAN 挂起标志位。
  * @param  __HANDLE__ 指定 CAN 句柄。
  * @param  __FLAG__ 指定要清除的标志位。
  *         该参数可以是以下取值之一：
  *            @arg CAN_FLAG_RQCP0: 邮箱 0 发送请求完成标志位
  *            @arg CAN_FLAG_TXOK0: 邮箱 0 发送成功标志位
  *            @arg CAN_FLAG_ALST0: 邮箱 0 仲裁丢失标志位
  *            @arg CAN_FLAG_TERR0: 邮箱 0 发送错误标志位
  *            @arg CAN_FLAG_RQCP1: 邮箱 1 发送请求完成标志位
  *            @arg CAN_FLAG_TXOK1: 邮箱 1 发送成功标志位
  *            @arg CAN_FLAG_ALST1: 邮箱 1 仲裁丢失标志位
  *            @arg CAN_FLAG_TERR1: 邮箱 1 发送错误标志位
  *            @arg CAN_FLAG_RQCP2: 邮箱 2 发送请求完成标志位
  *            @arg CAN_FLAG_TXOK2: 邮箱 2 发送成功标志位
  *            @arg CAN_FLAG_ALST2: 邮箱 2 仲裁丢失标志位
  *            @arg CAN_FLAG_TERR2: 邮箱 2 发送错误标志位
  *            @arg CAN_FLAG_FF0:   接收 FIFO 0 满标志位
  *            @arg CAN_FLAG_FOV0:  接收 FIFO 0 溢出标志位
  *            @arg CAN_FLAG_FF1:   接收 FIFO 1 满标志位
  *            @arg CAN_FLAG_FOV1:  接收 FIFO 1 溢出标志位
  *            @arg CAN_FLAG_WKUI:  唤醒中断标志位
  *            @arg CAN_FLAG_SLAKI: 睡眠确认中断标志位
  * @retval 无
  */
#define __HAL_CAN_CLEAR_FLAG(__HANDLE__, __FLAG__) \
  ((((__FLAG__) >> 8U) == 5U)? (((__HANDLE__)->Instance->TSR) = (1UL << ((__FLAG__) & CAN_FLAG_MASK))): \
   (((__FLAG__) >> 8U) == 2U)? (((__HANDLE__)->Instance->RF0R) = (1UL << ((__FLAG__) & CAN_FLAG_MASK))): \
   (((__FLAG__) >> 8U) == 4U)? (((__HANDLE__)->Instance->RF1R) = (1UL << ((__FLAG__) & CAN_FLAG_MASK))): \
   (((__FLAG__) >> 8U) == 1U)? (((__HANDLE__)->Instance->MSR) = (1UL << ((__FLAG__) & CAN_FLAG_MASK))): 0U)

/**
 * @}
 */

/* 导出函数 ------------------------------------------------------------------*/
/** @addtogroup CAN_Exported_Functions CAN 导出函数
  * @{
  */

/** @addtogroup CAN_Exported_Functions_Group1 初始化与反初始化函数
 *  @brief    初始化与配置函数
 * @{
 */

/* 初始化与反初始化函数 *******************************************************/
HAL_StatusTypeDef HAL_CAN_Init(CAN_HandleTypeDef *hcan);
HAL_StatusTypeDef HAL_CAN_DeInit(CAN_HandleTypeDef *hcan);
void HAL_CAN_MspInit(CAN_HandleTypeDef *hcan);
void HAL_CAN_MspDeInit(CAN_HandleTypeDef *hcan);

#if USE_HAL_CAN_REGISTER_CALLBACKS == 1
/* 回调函数注册/注销函数 ******************************************************/
HAL_StatusTypeDef HAL_CAN_RegisterCallback(CAN_HandleTypeDef *hcan, HAL_CAN_CallbackIDTypeDef CallbackID,
                                           void (* pCallback)(CAN_HandleTypeDef *_hcan));
HAL_StatusTypeDef HAL_CAN_UnRegisterCallback(CAN_HandleTypeDef *hcan, HAL_CAN_CallbackIDTypeDef CallbackID);

#endif /* (USE_HAL_CAN_REGISTER_CALLBACKS) */
/**
 * @}
 */

/** @addtogroup CAN_Exported_Functions_Group2 配置函数
 *  @brief    配置函数
 * @{
 */

/* 配置函数 *******************************************************************/
HAL_StatusTypeDef HAL_CAN_ConfigFilter(CAN_HandleTypeDef *hcan, const CAN_FilterTypeDef *sFilterConfig);

/**
 * @}
 */

/** @addtogroup CAN_Exported_Functions_Group3 控制函数
 *  @brief    控制函数
 * @{
 */

/* 控制函数 *******************************************************************/
HAL_StatusTypeDef HAL_CAN_Start(CAN_HandleTypeDef *hcan);
HAL_StatusTypeDef HAL_CAN_Stop(CAN_HandleTypeDef *hcan);
HAL_StatusTypeDef HAL_CAN_RequestSleep(CAN_HandleTypeDef *hcan);
HAL_StatusTypeDef HAL_CAN_WakeUp(CAN_HandleTypeDef *hcan);
uint32_t HAL_CAN_IsSleepActive(const CAN_HandleTypeDef *hcan);
HAL_StatusTypeDef HAL_CAN_AddTxMessage(CAN_HandleTypeDef *hcan, const CAN_TxHeaderTypeDef *pHeader,
                                       const uint8_t aData[], uint32_t *pTxMailbox);
HAL_StatusTypeDef HAL_CAN_AbortTxRequest(CAN_HandleTypeDef *hcan, uint32_t TxMailboxes);
uint32_t HAL_CAN_GetTxMailboxesFreeLevel(const CAN_HandleTypeDef *hcan);
uint32_t HAL_CAN_IsTxMessagePending(const CAN_HandleTypeDef *hcan, uint32_t TxMailboxes);
uint32_t HAL_CAN_GetTxTimestamp(const CAN_HandleTypeDef *hcan, uint32_t TxMailbox);
HAL_StatusTypeDef HAL_CAN_GetRxMessage(CAN_HandleTypeDef *hcan, uint32_t RxFifo,
                                       CAN_RxHeaderTypeDef *pHeader, uint8_t aData[]);
uint32_t HAL_CAN_GetRxFifoFillLevel(const CAN_HandleTypeDef *hcan, uint32_t RxFifo);

/**
 * @}
 */

/** @addtogroup CAN_Exported_Functions_Group4 中断管理
 *  @brief    中断管理函数
 * @{
 */
/* 中断管理函数 ***************************************************************/
HAL_StatusTypeDef HAL_CAN_ActivateNotification(CAN_HandleTypeDef *hcan, uint32_t ActiveITs);
HAL_StatusTypeDef HAL_CAN_DeactivateNotification(CAN_HandleTypeDef *hcan, uint32_t InactiveITs);
void HAL_CAN_IRQHandler(CAN_HandleTypeDef *hcan);

/**
 * @}
 */

/** @addtogroup CAN_Exported_Functions_Group5 回调函数
 *  @brief    回调函数
 * @{
 */
/* 回调函数 *******************************************************************/

void HAL_CAN_TxMailbox0CompleteCallback(CAN_HandleTypeDef *hcan);
void HAL_CAN_TxMailbox1CompleteCallback(CAN_HandleTypeDef *hcan);
void HAL_CAN_TxMailbox2CompleteCallback(CAN_HandleTypeDef *hcan);
void HAL_CAN_TxMailbox0AbortCallback(CAN_HandleTypeDef *hcan);
void HAL_CAN_TxMailbox1AbortCallback(CAN_HandleTypeDef *hcan);
void HAL_CAN_TxMailbox2AbortCallback(CAN_HandleTypeDef *hcan);
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan);
void HAL_CAN_RxFifo0FullCallback(CAN_HandleTypeDef *hcan);
void HAL_CAN_RxFifo1MsgPendingCallback(CAN_HandleTypeDef *hcan);
void HAL_CAN_RxFifo1FullCallback(CAN_HandleTypeDef *hcan);
void HAL_CAN_SleepCallback(CAN_HandleTypeDef *hcan);
void HAL_CAN_WakeUpFromRxMsgCallback(CAN_HandleTypeDef *hcan);
void HAL_CAN_ErrorCallback(CAN_HandleTypeDef *hcan);

/**
 * @}
 */

/** @addtogroup CAN_Exported_Functions_Group6 外设状态与错误函数
 *  @brief   CAN 外设状态与错误函数
 * @{
 */
/* 外设状态与错误函数 *********************************************************/
HAL_CAN_StateTypeDef HAL_CAN_GetState(const CAN_HandleTypeDef *hcan);
uint32_t HAL_CAN_GetError(const CAN_HandleTypeDef *hcan);
HAL_StatusTypeDef HAL_CAN_ResetError(CAN_HandleTypeDef *hcan);

/**
 * @}
 */

/**
 * @}
 */

/* 私有类型 ------------------------------------------------------------------*/
/** @defgroup CAN_Private_Types CAN 私有类型
  * @{
  */

/**
  * @}
  */

/* 私有变量 ------------------------------------------------------------------*/
/** @defgroup CAN_Private_Variables CAN 私有变量
  * @{
  */

/**
  * @}
  */

/* 私有常量 ------------------------------------------------------------------*/
/** @defgroup CAN_Private_Constants CAN 私有常量
  * @{
  */
#define CAN_FLAG_MASK  (0x000000FFU)
/**
  * @}
  */

/* 私有宏 --------------------------------------------------------------------*/
/** @defgroup CAN_Private_Macros CAN 私有宏
  * @{
  */

#define IS_CAN_MODE(MODE) (((MODE) == CAN_MODE_NORMAL) || \
                           ((MODE) == CAN_MODE_LOOPBACK)|| \
                           ((MODE) == CAN_MODE_SILENT) || \
                           ((MODE) == CAN_MODE_SILENT_LOOPBACK))
#define IS_CAN_SJW(SJW) (((SJW) == CAN_SJW_1TQ) || ((SJW) == CAN_SJW_2TQ) || \
                         ((SJW) == CAN_SJW_3TQ) || ((SJW) == CAN_SJW_4TQ))
#define IS_CAN_BS1(BS1) (((BS1) == CAN_BS1_1TQ) || ((BS1) == CAN_BS1_2TQ) || \
                         ((BS1) == CAN_BS1_3TQ) || ((BS1) == CAN_BS1_4TQ) || \
                         ((BS1) == CAN_BS1_5TQ) || ((BS1) == CAN_BS1_6TQ) || \
                         ((BS1) == CAN_BS1_7TQ) || ((BS1) == CAN_BS1_8TQ) || \
                         ((BS1) == CAN_BS1_9TQ) || ((BS1) == CAN_BS1_10TQ)|| \
                         ((BS1) == CAN_BS1_11TQ)|| ((BS1) == CAN_BS1_12TQ)|| \
                         ((BS1) == CAN_BS1_13TQ)|| ((BS1) == CAN_BS1_14TQ)|| \
                         ((BS1) == CAN_BS1_15TQ)|| ((BS1) == CAN_BS1_16TQ))
#define IS_CAN_BS2(BS2) (((BS2) == CAN_BS2_1TQ) || ((BS2) == CAN_BS2_2TQ) || \
                         ((BS2) == CAN_BS2_3TQ) || ((BS2) == CAN_BS2_4TQ) || \
                         ((BS2) == CAN_BS2_5TQ) || ((BS2) == CAN_BS2_6TQ) || \
                         ((BS2) == CAN_BS2_7TQ) || ((BS2) == CAN_BS2_8TQ))
#define IS_CAN_PRESCALER(PRESCALER) (((PRESCALER) >= 1U) && ((PRESCALER) <= 1024U))
#define IS_CAN_FILTER_ID_HALFWORD(HALFWORD) ((HALFWORD) <= 0xFFFFU)
#define IS_CAN_FILTER_BANK_DUAL(BANK) ((BANK) <= 27U)
#define IS_CAN_FILTER_BANK_SINGLE(BANK) ((BANK) <= 13U)
#define IS_CAN_FILTER_MODE(MODE) (((MODE) == CAN_FILTERMODE_IDMASK) || \
                                  ((MODE) == CAN_FILTERMODE_IDLIST))
#define IS_CAN_FILTER_SCALE(SCALE) (((SCALE) == CAN_FILTERSCALE_16BIT) || \
                                    ((SCALE) == CAN_FILTERSCALE_32BIT))
#define IS_CAN_FILTER_ACTIVATION(ACTIVATION) (((ACTIVATION) == CAN_FILTER_DISABLE) || \
                                              ((ACTIVATION) == CAN_FILTER_ENABLE))
#define IS_CAN_FILTER_FIFO(FIFO) (((FIFO) == CAN_FILTER_FIFO0) || \
                                  ((FIFO) == CAN_FILTER_FIFO1))
#define IS_CAN_TX_MAILBOX(TRANSMITMAILBOX) (((TRANSMITMAILBOX) == CAN_TX_MAILBOX0 ) || \
                                            ((TRANSMITMAILBOX) == CAN_TX_MAILBOX1 ) || \
                                            ((TRANSMITMAILBOX) == CAN_TX_MAILBOX2 ))
#define IS_CAN_TX_MAILBOX_LIST(TRANSMITMAILBOX) ((TRANSMITMAILBOX) <= (CAN_TX_MAILBOX0 | CAN_TX_MAILBOX1 | \
                                                                       CAN_TX_MAILBOX2))
#define IS_CAN_STDID(STDID)   ((STDID) <= 0x7FFU)
#define IS_CAN_EXTID(EXTID)   ((EXTID) <= 0x1FFFFFFFU)
#define IS_CAN_DLC(DLC)       ((DLC) <= 8U)
#define IS_CAN_IDTYPE(IDTYPE)  (((IDTYPE) == CAN_ID_STD) || \
                                ((IDTYPE) == CAN_ID_EXT))
#define IS_CAN_RTR(RTR) (((RTR) == CAN_RTR_DATA) || ((RTR) == CAN_RTR_REMOTE))
#define IS_CAN_RX_FIFO(FIFO) (((FIFO) == CAN_RX_FIFO0) || ((FIFO) == CAN_RX_FIFO1))
#define IS_CAN_IT(IT) ((IT) <= (CAN_IT_TX_MAILBOX_EMPTY     | CAN_IT_RX_FIFO0_MSG_PENDING      | \
                                CAN_IT_RX_FIFO0_FULL        | CAN_IT_RX_FIFO0_OVERRUN          | \
                                CAN_IT_RX_FIFO1_MSG_PENDING | CAN_IT_RX_FIFO1_FULL             | \
                                CAN_IT_RX_FIFO1_OVERRUN     | CAN_IT_WAKEUP                    | \
                                CAN_IT_SLEEP_ACK            | CAN_IT_ERROR_WARNING             | \
                                CAN_IT_ERROR_PASSIVE        | CAN_IT_BUSOFF                    | \
                                CAN_IT_LAST_ERROR_CODE      | CAN_IT_ERROR))

/**
  * @}
  */
/* 私有宏结束 ----------------------------------------------------------------*/

/**
  * @}
  */


#endif /* CAN1 */
/**
  * @}
  */

#ifdef __cplusplus
}
#endif

#endif /* STM32F4xx_HAL_CAN_H */
