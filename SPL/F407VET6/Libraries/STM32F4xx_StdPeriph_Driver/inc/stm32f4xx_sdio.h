/**
  ******************************************************************************
  * @file    stm32f4xx_sdio.h
  * @author  MCD Application Team
  * @version V1.8.0
  * @date    04-November-2016
  * @brief   本文件包含安全数字输入输出接口（SDIO）固件库的所有函数原型、结构体与常量定义。
  *          STM32F407 的 SDIO 依赖 PLL48CLK（48MHz）作为 SDIOCLK，输出时钟公式：
  *          SDIO_CK = SDIOCLK / (ClockDiv + 2)。
  * @note    1. 卡识别/初始化阶段 SDIO_CK 必须 ≤ 400kHz（48MHz 下 ClockDiv ≥ 118）；
  *          2. 使用 DMA 传输时需配置 DMA2 Stream3 或 Stream6（Channel 4），
  *             且 DMA 缓冲区不可位于 CCMRAM（DMA 无法访问 CCMRAM）。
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
#ifndef __STM32F4xx_SDIO_H
#define __STM32F4xx_SDIO_H

#ifdef __cplusplus
 extern "C" {
#endif

/* 头文件包含 ----------------------------------------------------------------*/
#include "stm32f4xx.h"

/** @addtogroup STM32F4xx_StdPeriph_Driver STM32F4xx 标准外设驱动
  * @{
  */

/** @addtogroup SDIO SDIO 接口
  * @{
  */

/* 导出类型 ------------------------------------------------------------------*/

/**
  * @brief  SDIO 外设初始化结构体
  */
typedef struct
{
  uint32_t SDIO_ClockEdge;            /*!< 指定采样/捕获数据位的 SDIO_CK 时钟沿（上升沿或下降沿）。
                                           取值见 @ref SDIO_Clock_Edge */

  uint32_t SDIO_ClockBypass;          /*!< 指定是否旁路时钟分频器（使能后直接输出 SDIOCLK）。
                                           取值见 @ref SDIO_Clock_Bypass */

  uint32_t SDIO_ClockPowerSave;       /*!< 指定总线空闲时是否关闭 SDIO_CK 输出以节能。
                                           取值见 @ref SDIO_Clock_Power_Save */

  uint32_t SDIO_BusWide;              /*!< 指定 SDIO 数据总线宽度（1 位/4 位/8 位）。
                                           取值见 @ref SDIO_Bus_Wide */

  uint32_t SDIO_HardwareFlowControl;  /*!< 指定是否使能硬件流控（防止 FIFO 溢出/下溢）。
                                           取值见 @ref SDIO_Hardware_Flow_Control */

  uint8_t SDIO_ClockDiv;              /*!< 指定分频系数（0x00 ~ 0xFF），输出时钟为 SDIOCLK / (ClockDiv + 2)。
                                           @note 48MHz 下初始化阶段需 ≤ 400kHz，故 ClockDiv 建议设为 0x76(118)。 */

} SDIO_InitTypeDef;

/**
  * @brief  SDIO 命令路径状态机（CPSM）配置结构体
  */
typedef struct
{
  uint32_t SDIO_Argument;  /*!< 发送给卡的 32 位命令参数。若命令带参数，
                                必须在写入命令寄存器前先加载到参数寄存器中。 */

  uint32_t SDIO_CmdIndex;  /*!< 命令索引号，必须小于 0x40（0 ~ 63）。 */

  uint32_t SDIO_Response;  /*!< 期望的卡响应类型（无响应/短响应 48 位/长响应 136 位）。
                                取值见 @ref SDIO_Response_Type */

  uint32_t SDIO_Wait;      /*!< 指定是否使能等待中断请求或等待数据传输结束。
                                取值见 @ref SDIO_Wait_Interrupt_State */

  uint32_t SDIO_CPSM;      /*!< 使能或禁止命令路径状态机（CPSM）。
                                取值见 @ref SDIO_CPSM_State */
} SDIO_CmdInitTypeDef;

/**
  * @brief  SDIO 数据路径状态机（DPSM）配置结构体
  */
typedef struct
{
  uint32_t SDIO_DataTimeOut;    /*!< 数据超时时间，单位为卡总线时钟（SDIO_CK）周期。 */

  uint32_t SDIO_DataLength;     /*!< 本次传输的数据总字节数（≤ 0x01FFFFFF）。 */

  uint32_t SDIO_DataBlockSize;  /*!< 块传输模式下的数据块大小（1B ~ 16KB，SD 卡常用 512B）。
                                     取值见 @ref SDIO_Data_Block_Size */

  uint32_t SDIO_TransferDir;    /*!< 数据传输方向（主机到卡 / 卡到主机）。
                                     取值见 @ref SDIO_Transfer_Direction */

  uint32_t SDIO_TransferMode;   /*!< 数据传输模式（块模式 / 流模式）。
                                     取值见 @ref SDIO_Transfer_Type */

  uint32_t SDIO_DPSM;           /*!< 使能或禁止数据路径状态机（DPSM）。
                                     取值见 @ref SDIO_DPSM_State */
} SDIO_DataInitTypeDef;


/* 导出常量 ------------------------------------------------------------------*/

/** @defgroup SDIO_Exported_Constants SDIO 导出常量
  * @{
  */

/** @defgroup SDIO_Clock_Edge SDIO 时钟采样沿
  * @{
  */

/** @brief 在主时钟上升沿采样数据 */
#define SDIO_ClockEdge_Rising               ((uint32_t)0x00000000)
/** @brief 在主时钟下降沿采样数据 */
#define SDIO_ClockEdge_Falling              ((uint32_t)0x00002000)
/** @brief 校验时钟沿参数是否合法 */
#define IS_SDIO_CLOCK_EDGE(EDGE) (((EDGE) == SDIO_ClockEdge_Rising) || \
                                  ((EDGE) == SDIO_ClockEdge_Falling))
/**
  * @}
  */

/** @defgroup SDIO_Clock_Bypass SDIO 时钟分频旁路
  * @{
  */

/** @brief 禁止旁路（使用 ClockDiv 分频产生 SDIO_CK） */
#define SDIO_ClockBypass_Disable             ((uint32_t)0x00000000)
/** @brief 使能旁路（SDIO_CK 直接等于 SDIOCLK，即 PLL48CLK） */
#define SDIO_ClockBypass_Enable              ((uint32_t)0x00000400)
/** @brief 校验时钟旁路参数是否合法 */
#define IS_SDIO_CLOCK_BYPASS(BYPASS) (((BYPASS) == SDIO_ClockBypass_Disable) || \
                                     ((BYPASS) == SDIO_ClockBypass_Enable))
/**
  * @}
  */

/** @defgroup SDIO_Clock_Power_Save SDIO 时钟节能控制
  * @{
  */

/** @brief 总线空闲时保持 SDIO_CK 持续输出 */
#define SDIO_ClockPowerSave_Disable         ((uint32_t)0x00000000)
/** @brief 总线空闲时关闭 SDIO_CK 输出以降低功耗 */
#define SDIO_ClockPowerSave_Enable          ((uint32_t)0x00000200)
/** @brief 校验时钟节能参数是否合法 */
#define IS_SDIO_CLOCK_POWER_SAVE(SAVE) (((SAVE) == SDIO_ClockPowerSave_Disable) || \
                                        ((SAVE) == SDIO_ClockPowerSave_Enable))
/**
  * @}
  */

/** @defgroup SDIO_Bus_Wide SDIO 数据总线宽度
  * @{
  */

/** @brief 1 位数据总线（默认上电模式，仅 D0） */
#define SDIO_BusWide_1b                     ((uint32_t)0x00000000)
/** @brief 4 位数据总线（SD 卡高速模式，D0~D3） */
#define SDIO_BusWide_4b                     ((uint32_t)0x00000800)
/** @brief 8 位数据总线（MMC/eMMC 模式，D0~D7） */
#define SDIO_BusWide_8b                     ((uint32_t)0x00001000)
/** @brief 校验数据总线宽度参数是否合法 */
#define IS_SDIO_BUS_WIDE(WIDE) (((WIDE) == SDIO_BusWide_1b) || ((WIDE) == SDIO_BusWide_4b) || \
                                ((WIDE) == SDIO_BusWide_8b))

/**
  * @}
  */

/** @defgroup SDIO_Hardware_Flow_Control SDIO 硬件流控
  * @{
  */

/** @brief 禁止硬件流控 */
#define SDIO_HardwareFlowControl_Disable    ((uint32_t)0x00000000)
/** @brief 使能硬件流控（FIFO 满/空时自动门控 SDIO_CK） */
#define SDIO_HardwareFlowControl_Enable     ((uint32_t)0x00004000)
/** @brief 校验硬件流控参数是否合法 */
#define IS_SDIO_HARDWARE_FLOW_CONTROL(CONTROL) (((CONTROL) == SDIO_HardwareFlowControl_Disable) || \
                                                ((CONTROL) == SDIO_HardwareFlowControl_Enable))
/**
  * @}
  */

/** @defgroup SDIO_Power_State SDIO 电源状态
  * @{
  */

/** @brief 关闭 SDIO 时钟输出电源状态 */
#define SDIO_PowerState_OFF                 ((uint32_t)0x00000000)
/** @brief 打开 SDIO 上电状态 */
#define SDIO_PowerState_ON                  ((uint32_t)0x00000003)
/** @brief 校验电源状态参数是否合法 */
#define IS_SDIO_POWER_STATE(STATE) (((STATE) == SDIO_PowerState_OFF) || ((STATE) == SDIO_PowerState_ON))
/**
  * @}
  */


/** @defgroup SDIO_Interrupt_sources SDIO 中断源掩码
  * @{
  */

/** @brief 收到命令响应但 CRC 校验失败 */
#define SDIO_IT_CCRCFAIL                    ((uint32_t)0x00000001)
/** @brief 发送/接收数据块 CRC 校验失败 */
#define SDIO_IT_DCRCFAIL                    ((uint32_t)0x00000002)
/** @brief 命令响应超时 */
#define SDIO_IT_CTIMEOUT                    ((uint32_t)0x00000004)
/** @brief 数据超时 */
#define SDIO_IT_DTIMEOUT                    ((uint32_t)0x00000008)
/** @brief 发送 FIFO 下溢错误 */
#define SDIO_IT_TXUNDERR                    ((uint32_t)0x00000010)
/** @brief 接收 FIFO 上溢错误 */
#define SDIO_IT_RXOVERR                     ((uint32_t)0x00000020)
/** @brief 已收到命令响应且 CRC 正确 */
#define SDIO_IT_CMDREND                     ((uint32_t)0x00000040)
/** @brief 命令发送完成（无需响应） */
#define SDIO_IT_CMDSENT                     ((uint32_t)0x00000080)
/** @brief 数据传输结束（数据计数器归零） */
#define SDIO_IT_DATAEND                     ((uint32_t)0x00000100)
/** @brief 宽总线模式下未在所有数据线检测到起始位 */
#define SDIO_IT_STBITERR                    ((uint32_t)0x00000200)
/** @brief 数据块发送/接收完成且 CRC 正确 */
#define SDIO_IT_DBCKEND                     ((uint32_t)0x00000400)
/** @brief 命令传输正在进行中 */
#define SDIO_IT_CMDACT                      ((uint32_t)0x00000800)
/** @brief 数据发送正在进行中 */
#define SDIO_IT_TXACT                       ((uint32_t)0x00001000)
/** @brief 数据接收正在进行中 */
#define SDIO_IT_RXACT                       ((uint32_t)0x00002000)
/** @brief 发送 FIFO 半空（至少可写入 8 个字） */
#define SDIO_IT_TXFIFOHE                    ((uint32_t)0x00004000)
/** @brief 接收 FIFO 半满（至少有 8 个字可读） */
#define SDIO_IT_RXFIFOHF                    ((uint32_t)0x00008000)
/** @brief 发送 FIFO 满 */
#define SDIO_IT_TXFIFOF                     ((uint32_t)0x00010000)
/** @brief 接收 FIFO 满 */
#define SDIO_IT_RXFIFOF                     ((uint32_t)0x00020000)
/** @brief 发送 FIFO 空 */
#define SDIO_IT_TXFIFOE                     ((uint32_t)0x00040000)
/** @brief 接收 FIFO 空 */
#define SDIO_IT_RXFIFOE                     ((uint32_t)0x00080000)
/** @brief 发送 FIFO 中存在有效数据 */
#define SDIO_IT_TXDAVL                      ((uint32_t)0x00100000)
/** @brief 接收 FIFO 中存在有效数据 */
#define SDIO_IT_RXDAVL                      ((uint32_t)0x00200000)
/** @brief 检测到 SDIO 中断信号 */
#define SDIO_IT_SDIOIT                      ((uint32_t)0x00400000)
/** @brief 收到 CE-ATA 命令完成信号（CMD61） */
#define SDIO_IT_CEATAEND                    ((uint32_t)0x00800000)
/** @brief 校验中断组合掩码是否合法 */
#define IS_SDIO_IT(IT) ((((IT) & (uint32_t)0xFF000000) == 0x00) && ((IT) != (uint32_t)0x00))
/**
  * @}
  */

/** @defgroup SDIO_Command_Index SDIO 命令索引校验
  * @{
  */

/** @brief 校验命令索引号是否合法（0 ~ 0x3F） */
#define IS_SDIO_CMD_INDEX(INDEX)            ((INDEX) < 0x40)
/**
  * @}
  */

/** @defgroup SDIO_Response_Type SDIO 响应类型
  * @{
  */

/** @brief 无响应（等待 CMDSENT） */
#define SDIO_Response_No                    ((uint32_t)0x00000000)
/** @brief 短响应（48 位，如 R1/R3/R6/R7） */
#define SDIO_Response_Short                 ((uint32_t)0x00000040)
/** @brief 长响应（136 位，如 R2，CID/CSD 寄存器） */
#define SDIO_Response_Long                  ((uint32_t)0x000000C0)
/** @brief 校验响应类型参数是否合法 */
#define IS_SDIO_RESPONSE(RESPONSE) (((RESPONSE) == SDIO_Response_No) || \
                                    ((RESPONSE) == SDIO_Response_Short) || \
                                    ((RESPONSE) == SDIO_Response_Long))
/**
  * @}
  */

/** @defgroup SDIO_Wait_Interrupt_State SDIO 等待中断状态
  * @{
  */

/** @brief 不等待中断，使能超时检测 */
#define SDIO_Wait_No                        ((uint32_t)0x00000000) /*!< 不等待，使能超时（SDIO No Wait, TimeOut is enabled） */
/** @brief 等待中断请求 */
#define SDIO_Wait_IT                        ((uint32_t)0x00000100) /*!< 等待中断请求（SDIO Wait Interrupt Request） */
/** @brief 等待数据传输结束 */
#define SDIO_Wait_Pend                      ((uint32_t)0x00000200) /*!< 等待传输结束（SDIO Wait End of transfer） */
/** @brief 校验等待状态参数是否合法 */
#define IS_SDIO_WAIT(WAIT) (((WAIT) == SDIO_Wait_No) || ((WAIT) == SDIO_Wait_IT) || \
                            ((WAIT) == SDIO_Wait_Pend))
/**
  * @}
  */

/** @defgroup SDIO_CPSM_State 命令路径状态机（CPSM）状态
  * @{
  */

/** @brief 禁止 CPSM */
#define SDIO_CPSM_Disable                    ((uint32_t)0x00000000)
/** @brief 使能 CPSM 并开始发送命令 */
#define SDIO_CPSM_Enable                     ((uint32_t)0x00000400)
/** @brief 校验 CPSM 状态参数是否合法 */
#define IS_SDIO_CPSM(CPSM) (((CPSM) == SDIO_CPSM_Enable) || ((CPSM) == SDIO_CPSM_Disable))
/**
  * @}
  */

/** @defgroup SDIO_Response_Registers SDIO 响应寄存器偏移
  * @{
  */

/** @brief 响应寄存器 1（短响应或长响应高位） */
#define SDIO_RESP1                          ((uint32_t)0x00000000)
/** @brief 响应寄存器 2（长响应次高位） */
#define SDIO_RESP2                          ((uint32_t)0x00000004)
/** @brief 响应寄存器 3（长响应次低位） */
#define SDIO_RESP3                          ((uint32_t)0x00000008)
/** @brief 响应寄存器 4（长响应最低位） */
#define SDIO_RESP4                          ((uint32_t)0x0000000C)
/** @brief 校验响应寄存器参数是否合法 */
#define IS_SDIO_RESP(RESP) (((RESP) == SDIO_RESP1) || ((RESP) == SDIO_RESP2) || \
                            ((RESP) == SDIO_RESP3) || ((RESP) == SDIO_RESP4))
/**
  * @}
  */

/** @defgroup SDIO_Data_Length SDIO 数据长度校验
  * @{
  */

/** @brief 校验单次传输数据长度是否合法（≤ 0x01FFFFFF 字节，即约 32MB） */
#define IS_SDIO_DATA_LENGTH(LENGTH) ((LENGTH) <= 0x01FFFFFF)
/**
  * @}
  */

/** @defgroup SDIO_Data_Block_Size SDIO 数据块大小
  * @{
  */

/** @brief 数据块大小：1 字节 */
#define SDIO_DataBlockSize_1b               ((uint32_t)0x00000000)
/** @brief 数据块大小：2 字节 */
#define SDIO_DataBlockSize_2b               ((uint32_t)0x00000010)
/** @brief 数据块大小：4 字节 */
#define SDIO_DataBlockSize_4b               ((uint32_t)0x00000020)
/** @brief 数据块大小：8 字节 */
#define SDIO_DataBlockSize_8b               ((uint32_t)0x00000030)
/** @brief 数据块大小：16 字节 */
#define SDIO_DataBlockSize_16b              ((uint32_t)0x00000040)
/** @brief 数据块大小：32 字节 */
#define SDIO_DataBlockSize_32b              ((uint32_t)0x00000050)
/** @brief 数据块大小：64 字节 */
#define SDIO_DataBlockSize_64b              ((uint32_t)0x00000060)
/** @brief 数据块大小：128 字节 */
#define SDIO_DataBlockSize_128b             ((uint32_t)0x00000070)
/** @brief 数据块大小：256 字节 */
#define SDIO_DataBlockSize_256b             ((uint32_t)0x00000080)
/** @brief 数据块大小：512 字节（标准 SD 卡扇区大小） */
#define SDIO_DataBlockSize_512b             ((uint32_t)0x00000090)
/** @brief 数据块大小：1024 字节 */
#define SDIO_DataBlockSize_1024b            ((uint32_t)0x000000A0)
/** @brief 数据块大小：2048 字节 */
#define SDIO_DataBlockSize_2048b            ((uint32_t)0x000000B0)
/** @brief 数据块大小：4096 字节 */
#define SDIO_DataBlockSize_4096b            ((uint32_t)0x000000C0)
/** @brief 数据块大小：8192 字节 */
#define SDIO_DataBlockSize_8192b            ((uint32_t)0x000000D0)
/** @brief 数据块大小：16384 字节 */
#define SDIO_DataBlockSize_16384b           ((uint32_t)0x000000E0)
/** @brief 校验数据块大小参数是否合法 */
#define IS_SDIO_BLOCK_SIZE(SIZE) (((SIZE) == SDIO_DataBlockSize_1b) || \
                                  ((SIZE) == SDIO_DataBlockSize_2b) || \
                                  ((SIZE) == SDIO_DataBlockSize_4b) || \
                                  ((SIZE) == SDIO_DataBlockSize_8b) || \
                                  ((SIZE) == SDIO_DataBlockSize_16b) || \
                                  ((SIZE) == SDIO_DataBlockSize_32b) || \
                                  ((SIZE) == SDIO_DataBlockSize_64b) || \
                                  ((SIZE) == SDIO_DataBlockSize_128b) || \
                                  ((SIZE) == SDIO_DataBlockSize_256b) || \
                                  ((SIZE) == SDIO_DataBlockSize_512b) || \
                                  ((SIZE) == SDIO_DataBlockSize_1024b) || \
                                  ((SIZE) == SDIO_DataBlockSize_2048b) || \
                                  ((SIZE) == SDIO_DataBlockSize_4096b) || \
                                  ((SIZE) == SDIO_DataBlockSize_8192b) || \
                                  ((SIZE) == SDIO_DataBlockSize_16384b))
/**
  * @}
  */

/** @defgroup SDIO_Transfer_Direction SDIO 数据传输方向
  * @{
  */

/** @brief 主机（SDIO）写数据至卡 */
#define SDIO_TransferDir_ToCard             ((uint32_t)0x00000000)
/** @brief 卡读数据至主机（SDIO） */
#define SDIO_TransferDir_ToSDIO             ((uint32_t)0x00000002)
/** @brief 校验传输方向参数是否合法 */
#define IS_SDIO_TRANSFER_DIR(DIR) (((DIR) == SDIO_TransferDir_ToCard) || \
                                   ((DIR) == SDIO_TransferDir_ToSDIO))
/**
  * @}
  */

/** @defgroup SDIO_Transfer_Type SDIO 数据传输模式
  * @{
  */

/** @brief 块传输模式 */
#define SDIO_TransferMode_Block             ((uint32_t)0x00000000)
/** @brief 流传输模式（仅 MMC 卡支持） */
#define SDIO_TransferMode_Stream            ((uint32_t)0x00000004)
/** @brief 校验传输模式参数是否合法 */
#define IS_SDIO_TRANSFER_MODE(MODE) (((MODE) == SDIO_TransferMode_Stream) || \
                                     ((MODE) == SDIO_TransferMode_Block))
/**
  * @}
  */

/** @defgroup SDIO_DPSM_State 数据路径状态机（DPSM）状态
  * @{
  */

/** @brief 禁止 DPSM */
#define SDIO_DPSM_Disable                    ((uint32_t)0x00000000)
/** @brief 使能 DPSM 并启动数据传输 */
#define SDIO_DPSM_Enable                     ((uint32_t)0x00000001)
/** @brief 校验 DPSM 状态参数是否合法 */
#define IS_SDIO_DPSM(DPSM) (((DPSM) == SDIO_DPSM_Enable) || ((DPSM) == SDIO_DPSM_Disable))
/**
  * @}
  */

/** @defgroup SDIO_Flags SDIO 状态标志定义
  * @{
  */

/** @brief 命令响应 CRC 校验失败 */
#define SDIO_FLAG_CCRCFAIL                  ((uint32_t)0x00000001)
/** @brief 数据块 CRC 校验失败 */
#define SDIO_FLAG_DCRCFAIL                  ((uint32_t)0x00000002)
/** @brief 命令响应超时 */
#define SDIO_FLAG_CTIMEOUT                  ((uint32_t)0x00000004)
/** @brief 数据超时 */
#define SDIO_FLAG_DTIMEOUT                  ((uint32_t)0x00000008)
/** @brief 发送 FIFO 下溢错误 */
#define SDIO_FLAG_TXUNDERR                  ((uint32_t)0x00000010)
/** @brief 接收 FIFO 上溢错误 */
#define SDIO_FLAG_RXOVERR                   ((uint32_t)0x00000020)
/** @brief 已收到命令响应且 CRC 正确 */
#define SDIO_FLAG_CMDREND                   ((uint32_t)0x00000040)
/** @brief 命令发送完成（无需响应） */
#define SDIO_FLAG_CMDSENT                   ((uint32_t)0x00000080)
/** @brief 数据传输结束 */
#define SDIO_FLAG_DATAEND                   ((uint32_t)0x00000100)
/** @brief 宽总线模式下起始位错误 */
#define SDIO_FLAG_STBITERR                  ((uint32_t)0x00000200)
/** @brief 数据块传输结束且 CRC 正确 */
#define SDIO_FLAG_DBCKEND                   ((uint32_t)0x00000400)
/** @brief 命令传输正在进行中 */
#define SDIO_FLAG_CMDACT                    ((uint32_t)0x00000800)
/** @brief 数据发送正在进行中 */
#define SDIO_FLAG_TXACT                     ((uint32_t)0x00001000)
/** @brief 数据接收正在进行中 */
#define SDIO_FLAG_RXACT                     ((uint32_t)0x00002000)
/** @brief 发送 FIFO 半空 */
#define SDIO_FLAG_TXFIFOHE                  ((uint32_t)0x00004000)
/** @brief 接收 FIFO 半满 */
#define SDIO_FLAG_RXFIFOHF                  ((uint32_t)0x00008000)
/** @brief 发送 FIFO 满 */
#define SDIO_FLAG_TXFIFOF                   ((uint32_t)0x00010000)
/** @brief 接收 FIFO 满 */
#define SDIO_FLAG_RXFIFOF                   ((uint32_t)0x00020000)
/** @brief 发送 FIFO 空 */
#define SDIO_FLAG_TXFIFOE                   ((uint32_t)0x00040000)
/** @brief 接收 FIFO 空 */
#define SDIO_FLAG_RXFIFOE                   ((uint32_t)0x00080000)
/** @brief 发送 FIFO 有有效数据 */
#define SDIO_FLAG_TXDAVL                    ((uint32_t)0x00100000)
/** @brief 接收 FIFO 有有效数据 */
#define SDIO_FLAG_RXDAVL                    ((uint32_t)0x00200000)
/** @brief 收到 SDIO 中断 */
#define SDIO_FLAG_SDIOIT                    ((uint32_t)0x00400000)
/** @brief 收到 CE-ATA 命令完成信号 */
#define SDIO_FLAG_CEATAEND                  ((uint32_t)0x00800000)
/** @brief 校验待查询的状态标志参数是否合法 */
#define IS_SDIO_FLAG(FLAG) (((FLAG)  == SDIO_FLAG_CCRCFAIL) || \
                            ((FLAG)  == SDIO_FLAG_DCRCFAIL) || \
                            ((FLAG)  == SDIO_FLAG_CTIMEOUT) || \
                            ((FLAG)  == SDIO_FLAG_DTIMEOUT) || \
                            ((FLAG)  == SDIO_FLAG_TXUNDERR) || \
                            ((FLAG)  == SDIO_FLAG_RXOVERR) || \
                            ((FLAG)  == SDIO_FLAG_CMDREND) || \
                            ((FLAG)  == SDIO_FLAG_CMDSENT) || \
                            ((FLAG)  == SDIO_FLAG_DATAEND) || \
                            ((FLAG)  == SDIO_FLAG_STBITERR) || \
                            ((FLAG)  == SDIO_FLAG_DBCKEND) || \
                            ((FLAG)  == SDIO_FLAG_CMDACT) || \
                            ((FLAG)  == SDIO_FLAG_TXACT) || \
                            ((FLAG)  == SDIO_FLAG_RXACT) || \
                            ((FLAG)  == SDIO_FLAG_TXFIFOHE) || \
                            ((FLAG)  == SDIO_FLAG_RXFIFOHF) || \
                            ((FLAG)  == SDIO_FLAG_TXFIFOF) || \
                            ((FLAG)  == SDIO_FLAG_RXFIFOF) || \
                            ((FLAG)  == SDIO_FLAG_TXFIFOE) || \
                            ((FLAG)  == SDIO_FLAG_RXFIFOE) || \
                            ((FLAG)  == SDIO_FLAG_TXDAVL) || \
                            ((FLAG)  == SDIO_FLAG_RXDAVL) || \
                            ((FLAG)  == SDIO_FLAG_SDIOIT) || \
                            ((FLAG)  == SDIO_FLAG_CEATAEND))

/** @brief 校验待清除的状态标志组合掩码是否合法 */
#define IS_SDIO_CLEAR_FLAG(FLAG) ((((FLAG) & (uint32_t)0xFF3FF800) == 0x00) && ((FLAG) != (uint32_t)0x00))

/** @brief 校验待查询的中断标志参数是否合法 */
#define IS_SDIO_GET_IT(IT) (((IT)  == SDIO_IT_CCRCFAIL) || \
                            ((IT)  == SDIO_IT_DCRCFAIL) || \
                            ((IT)  == SDIO_IT_CTIMEOUT) || \
                            ((IT)  == SDIO_IT_DTIMEOUT) || \
                            ((IT)  == SDIO_IT_TXUNDERR) || \
                            ((IT)  == SDIO_IT_RXOVERR) || \
                            ((IT)  == SDIO_IT_CMDREND) || \
                            ((IT)  == SDIO_IT_CMDSENT) || \
                            ((IT)  == SDIO_IT_DATAEND) || \
                            ((IT)  == SDIO_IT_STBITERR) || \
                            ((IT)  == SDIO_IT_DBCKEND) || \
                            ((IT)  == SDIO_IT_CMDACT) || \
                            ((IT)  == SDIO_IT_TXACT) || \
                            ((IT)  == SDIO_IT_RXACT) || \
                            ((IT)  == SDIO_IT_TXFIFOHE) || \
                            ((IT)  == SDIO_IT_RXFIFOHF) || \
                            ((IT)  == SDIO_IT_TXFIFOF) || \
                            ((IT)  == SDIO_IT_RXFIFOF) || \
                            ((IT)  == SDIO_IT_TXFIFOE) || \
                            ((IT)  == SDIO_IT_RXFIFOE) || \
                            ((IT)  == SDIO_IT_TXDAVL) || \
                            ((IT)  == SDIO_IT_RXDAVL) || \
                            ((IT)  == SDIO_IT_SDIOIT) || \
                            ((IT)  == SDIO_IT_CEATAEND))

/** @brief 校验待清除的中断标志组合掩码是否合法 */
#define IS_SDIO_CLEAR_IT(IT) ((((IT) & (uint32_t)0xFF3FF800) == 0x00) && ((IT) != (uint32_t)0x00))

/**
  * @}
  */

/** @defgroup SDIO_Read_Wait_Mode SDIO 读等待模式
  * @{
  */

/** @brief 通过 SDIO_D2 数据线实现读等待 */
#define SDIO_ReadWaitMode_DATA2             ((uint32_t)0x00000000)
/** @brief 通过停止 SDIO_CK 时钟实现读等待 */
#define SDIO_ReadWaitMode_CLK               ((uint32_t)0x00000001)
/** @brief 校验读等待模式参数是否合法 */
#define IS_SDIO_READWAIT_MODE(MODE) (((MODE) == SDIO_ReadWaitMode_CLK) || \
                                     ((MODE) == SDIO_ReadWaitMode_DATA2))
/**
  * @}
  */

/**
  * @}
  */

/* 导出宏 --------------------------------------------------------------------*/
/* 导出函数 ------------------------------------------------------------------*/
/* 将 SDIO 配置复位为默认状态 *************************************************/
/**
  * @brief  将 SDIO 外设寄存器复位至默认初始值
  * @retval None
  */
void SDIO_DeInit(void);

/* 初始化与配置函数 ***********************************************************/
/**
  * @brief  按照初始化结构体配置 SDIO 外设（时钟、位宽、流控等）
  * @param  SDIO_InitStruct: 指向 @ref SDIO_InitTypeDef 的指针
  * @retval None
  */
void SDIO_Init(SDIO_InitTypeDef* SDIO_InitStruct);

/**
  * @brief  用默认值填充 SDIO_InitTypeDef 结构体成员
  * @param  SDIO_InitStruct: 待初始化的结构体指针
  * @retval None
  */
void SDIO_StructInit(SDIO_InitTypeDef* SDIO_InitStruct);

/**
  * @brief  使能或禁止 SDIO_CK 时钟输出
  * @param  NewState: ENABLE 或 DISABLE
  * @retval None
  */
void SDIO_ClockCmd(FunctionalState NewState);

/**
  * @brief  设置 SDIO 电源状态
  * @param  SDIO_PowerState: SDIO_PowerState_ON 或 SDIO_PowerState_OFF
  * @retval None
  */
void SDIO_SetPowerState(uint32_t SDIO_PowerState);

/**
  * @brief  获取当前 SDIO 电源状态
  * @retval uint32_t: SDIO_PowerState_ON 或 SDIO_PowerState_OFF
  */
uint32_t SDIO_GetPowerState(void);

/* 命令路径状态机（CPSM）管理函数 *********************************************/
/**
  * @brief  配置命令寄存器并触发 CPSM 发送命令
  * @param  SDIO_CmdInitStruct: 指向 @ref SDIO_CmdInitTypeDef 的指针
  * @retval None
  */
void SDIO_SendCommand(SDIO_CmdInitTypeDef *SDIO_CmdInitStruct);

/**
  * @brief  用默认值填充 SDIO_CmdInitTypeDef 结构体成员
  * @param  SDIO_CmdInitStruct: 待初始化的结构体指针
  * @retval None
  */
void SDIO_CmdStructInit(SDIO_CmdInitTypeDef* SDIO_CmdInitStruct);

/**
  * @brief  获取最近一次收到响应的命令索引号
  * @retval uint8_t: 命令索引号（0 ~ 63）
  */
uint8_t SDIO_GetCommandResponse(void);

/**
  * @brief  读取指定 SDIO 响应寄存器内容
  * @param  SDIO_RESP: SDIO_RESP1 ~ SDIO_RESP4
  * @retval uint32_t: 32 位响应数据
  */
uint32_t SDIO_GetResponse(uint32_t SDIO_RESP);

/* 数据路径状态机（DPSM）管理函数 *********************************************/
/**
  * @brief  配置数据超时、长度、块大小、方向及模式并控制 DPSM
  * @param  SDIO_DataInitStruct: 指向 @ref SDIO_DataInitTypeDef 的指针
  * @retval None
  */
void SDIO_DataConfig(SDIO_DataInitTypeDef* SDIO_DataInitStruct);

/**
  * @brief  用默认值填充 SDIO_DataInitTypeDef 结构体成员
  * @param  SDIO_DataInitStruct: 待初始化的结构体指针
  * @retval None
  */
void SDIO_DataStructInit(SDIO_DataInitTypeDef* SDIO_DataInitStruct);

/**
  * @brief  获取当前剩余待传输的数据字节数
  * @retval uint32_t: 剩余字节数
  */
uint32_t SDIO_GetDataCounter(void);

/**
  * @brief  从 SDIO 接收 FIFO 读取一个 32 位数据字
  * @retval uint32_t: 接收到的 32 位数据
  */
uint32_t SDIO_ReadData(void);

/**
  * @brief  向 SDIO 发送 FIFO 写入一个 32 位数据字
  * @param  Data: 待发送的 32 位数据
  * @retval None
  */
void SDIO_WriteData(uint32_t Data);

/**
  * @brief  获取 FIFO 中剩余待传输的 32 位字数量
  * @retval uint32_t: FIFO 字计数
  */
uint32_t SDIO_GetFIFOCount(void);

/* SDIO IO 卡模式管理函数 *****************************************************/
/**
  * @brief  启动或关闭 SDIO 读等待操作
  * @param  NewState: ENABLE 或 DISABLE
  * @retval None
  */
void SDIO_StartSDIOReadWait(FunctionalState NewState);

/**
  * @brief  停止 SDIO 读等待操作
  * @param  NewState: ENABLE 或 DISABLE
  * @retval None
  */
void SDIO_StopSDIOReadWait(FunctionalState NewState);

/**
  * @brief  选择 SDIO 读等待实现方式（DATA2 或 CLK）
  * @param  SDIO_ReadWaitMode: 取值见 @ref SDIO_Read_Wait_Mode
  * @retval None
  */
void SDIO_SetSDIOReadWaitMode(uint32_t SDIO_ReadWaitMode);

/**
  * @brief  使能或禁止 SDIO 专属操作模式（适用于 SDIO IO 卡）
  * @param  NewState: ENABLE 或 DISABLE
  * @retval None
  */
void SDIO_SetSDIOOperation(FunctionalState NewState);

/**
  * @brief  使能或禁止发送 SDIO 挂起命令
  * @param  NewState: ENABLE 或 DISABLE
  * @retval None
  */
void SDIO_SendSDIOSuspendCmd(FunctionalState NewState);

/* CE-ATA 模式管理函数 ********************************************************/
/**
  * @brief  使能或禁止 CE-ATA 命令完成信号检测
  * @param  NewState: ENABLE 或 DISABLE
  * @retval None
  */
void SDIO_CommandCompletionCmd(FunctionalState NewState);

/**
  * @brief  使能或禁止 CE-ATA 中断
  * @param  NewState: ENABLE 或 DISABLE
  * @retval None
  */
void SDIO_CEATAITCmd(FunctionalState NewState);

/**
  * @brief  使能或禁止发送 CE-ATA 命令
  * @param  NewState: ENABLE 或 DISABLE
  * @retval None
  */
void SDIO_SendCEATACmd(FunctionalState NewState);

/* DMA 传输管理函数 ***********************************************************/
/**
  * @brief  使能或禁止 SDIO DMA 请求
  * @param  NewState: ENABLE 或 DISABLE
  * @note   STM32F407 需使用 DMA2 Stream3 或 Stream6（Channel 4），且缓冲区不可在 CCMRAM。
  * @retval None
  */
void SDIO_DMACmd(FunctionalState NewState);

/* 中断与标志位管理函数 *******************************************************/
/**
  * @brief  使能或禁止指定的 SDIO 中断源
  * @param  SDIO_IT: 中断源掩码，取值见 @ref SDIO_Interrupt_sources
  * @param  NewState: ENABLE 或 DISABLE
  * @retval None
  */
void SDIO_ITConfig(uint32_t SDIO_IT, FunctionalState NewState);

/**
  * @brief  检查指定的 SDIO 状态标志是否置位
  * @param  SDIO_FLAG: 状态标志，取值见 @ref SDIO_Flags
  * @retval FlagStatus: SET 或 RESET
  */
FlagStatus SDIO_GetFlagStatus(uint32_t SDIO_FLAG);

/**
  * @brief  清除指定的 SDIO 静态状态标志
  * @param  SDIO_FLAG: 待清除标志掩码
  * @retval None
  */
void SDIO_ClearFlag(uint32_t SDIO_FLAG);

/**
  * @brief  检查指定的 SDIO 中断是否触发
  * @param  SDIO_IT: 中断源，取值见 @ref SDIO_Interrupt_sources
  * @retval ITStatus: SET 或 RESET
  */
ITStatus SDIO_GetITStatus(uint32_t SDIO_IT);

/**
  * @brief  清除指定的 SDIO 中断挂起标志位
  * @param  SDIO_IT: 待清除中断掩码
  * @retval None
  */
void SDIO_ClearITPendingBit(uint32_t SDIO_IT);

#ifdef __cplusplus
}
#endif

#endif /* __STM32F4xx_SDIO_H */

/**
  * @}
  */

/**
  * @}
  */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
