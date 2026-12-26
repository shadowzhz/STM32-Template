/**
  ******************************************************************************
  * @file    stm32f4xx_fsmc.h
  * @author  MCD Application Team
  * @version V1.8.0
  * @date    04-November-2016
  * @brief   本文件包含灵活静态存储控制器（FSMC）固件库的所有函数原型、结构体与常量定义。
  *          STM32F407VET6（100 脚封装）常使用 FSMC 驱动 8080 并口 TFT-LCD、SRAM、NOR 或 NAND 存储器，
  *          配置时需注意地址/数据线复用模式与数据总线宽度（8 位/16 位）。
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
#ifndef __STM32F4xx_FSMC_H
#define __STM32F4xx_FSMC_H

#ifdef __cplusplus
 extern "C" {
#endif

/* 头文件包含 ----------------------------------------------------------------*/
#include "stm32f4xx.h"

/** @addtogroup STM32F4xx_StdPeriph_Driver STM32F4xx 标准外设驱动
  * @{
  */

/** @addtogroup FSMC FSMC 灵活静态存储控制器
  * @{
  */

/* 导出类型 ------------------------------------------------------------------*/

/**
  * @brief  NOR/SRAM 存储块时序参数结构体（单位为 HCLK 周期）
  */
typedef struct
{
  uint32_t FSMC_AddressSetupTime;       /*!< 地址建立时间（ADDSET），单位 HCLK 周期，范围 0 ~ 0xF。
                                             @note 同步 NOR Flash 访问模式下不使用该参数。 */

  uint32_t FSMC_AddressHoldTime;        /*!< 地址保持时间（ADDHLD），单位 HCLK 周期，范围 0 ~ 0xF。
                                             @note 同步 NOR Flash 访问模式下不使用该参数。 */

  uint32_t FSMC_DataSetupTime;          /*!< 数据建立时间（DATAST），单位 HCLK 周期，范围 0 ~ 0xFF（校验宏要求 > 0）。
                                             @note 用于 SRAM、ROM、8080 TFT-LCD 及异步复用 NOR Flash 访问。 */

  uint32_t FSMC_BusTurnAroundDuration;  /*!< 总线周转时间（BUSTURN），单位 HCLK 周期，范围 0 ~ 0xF。
                                             @note 仅用于复用模式 NOR Flash 的读写切换延迟。 */

  uint32_t FSMC_CLKDivision;            /*!< CLK 输出时钟分频系数（CLKDIV），单位 HCLK 周期，范围 1 ~ 0xF。
                                             @note 异步 NOR Flash、SRAM、ROM 访问时不使用该参数。 */

  uint32_t FSMC_DataLatency;            /*!< 数据延迟（DATLAT）：获取首个数据前需发出的存储器时钟周期数。
                                             取值取决于存储器类型：
                                              - CRAM 必须设为 0；
                                              - 异步 NOR、SRAM、ROM 访问时无需关心；
                                              - 同步突发模式 NOR Flash 可取 0 ~ 0xF。 */

  uint32_t FSMC_AccessMode;             /*!< 异步访问模式（Mode A/B/C/D，驱动 8080 TFT-LCD 常用 Mode A）。
                                             取值见 @ref FSMC_Access_Mode */
}FSMC_NORSRAMTimingInitTypeDef;

/**
  * @brief  FSMC NOR/SRAM 存储块初始化结构体（亦用于 8080 并口 TFT-LCD 驱动）
  */
typedef struct
{
  uint32_t FSMC_Bank;                /*!< 指定要使用的 NOR/SRAM 存储块（Bank1 子块 1~4）。
                                          取值见 @ref FSMC_NORSRAM_Bank */

  uint32_t FSMC_DataAddressMux;      /*!< 指定地址与数据是否复用在同一数据总线上（8080 LCD/SRAM 通常关闭复用）。
                                          取值见 @ref FSMC_Data_Address_Bus_Multiplexing */

  uint32_t FSMC_MemoryType;          /*!< 指定所连接外部存储器的类型（SRAM/PSRAM/NOR；驱动 LCD 常选 SRAM）。
                                          取值见 @ref FSMC_Memory_Type */

  uint32_t FSMC_MemoryDataWidth;     /*!< 指定外部存储器数据总线宽度（8 位或 16 位）。
                                          取值见 @ref FSMC_Data_Width */

  uint32_t FSMC_BurstAccessMode;     /*!< 使能或禁止突发访问模式（仅对同步突发 Flash 有效）。
                                          取值见 @ref FSMC_Burst_Access_Mode */

  uint32_t FSMC_AsynchronousWait;     /*!< 使能或禁止异步传输时的等待信号（仅对异步 Flash 有效）。
                                          取值见 @ref FSMC_AsynchronousWait */

  uint32_t FSMC_WaitSignalPolarity;  /*!< 指定等待信号 NWAIT 的有效极性（仅突发模式有效）。
                                          取值见 @ref FSMC_Wait_Signal_Polarity */

  uint32_t FSMC_WrapMode;            /*!< 使能或禁止回环突发访问模式（仅突发模式 Flash 有效）。
                                          取值见 @ref FSMC_Wrap_Mode */

  uint32_t FSMC_WaitSignalActive;    /*!< 指定等待信号在等待周期之前一个时钟周期还是等待周期期间有效（仅突发模式）。
                                          取值见 @ref FSMC_Wait_Timing */

  uint32_t FSMC_WriteOperation;      /*!< 使能或禁止 FSMC 对所选存储块的写操作（驱动 LCD/SRAM 需使能）。
                                          取值见 @ref FSMC_Write_Operation */

  uint32_t FSMC_WaitSignal;          /*!< 使能或禁止通过 NWAIT 信号插入等待状态（仅突发模式 Flash 有效）。
                                          取值见 @ref FSMC_Wait_Signal */

  uint32_t FSMC_ExtendedMode;        /*!< 使能或禁止扩展模式（使能后读写可使用独立时序结构体，常用于 LCD 加速写入）。
                                          取值见 @ref FSMC_Extended_Mode */

  uint32_t FSMC_WriteBurst;          /*!< 使能或禁止写突发操作。
                                          取值见 @ref FSMC_Write_Burst */

  FSMC_NORSRAMTimingInitTypeDef* FSMC_ReadWriteTimingStruct; /*!< 读写共用时序参数指针（未使能扩展模式时生效；扩展模式下作为读时序） */

  FSMC_NORSRAMTimingInitTypeDef* FSMC_WriteTimingStruct;     /*!< 写时序参数指针（仅在使能扩展模式时生效） */
}FSMC_NORSRAMInitTypeDef;

/**
  * @brief  FSMC NAND 与 PCCARD 存储块时序参数结构体（单位为 HCLK 周期）
  */
typedef struct
{
  uint32_t FSMC_SetupTime;      /*!< 建立时间（SET）：NAND Flash 读写通用/属性/I/O 空间时，
                                     命令有效前建立地址所需的 HCLK 周期数，范围 0 ~ 0xFF。 */

  uint32_t FSMC_WaitSetupTime;  /*!< 等待时间（WAIT）：命令保持有效的最小 HCLK 周期数，
                                     范围 0x00 ~ 0xFF。 */

  uint32_t FSMC_HoldSetupTime;  /*!< 保持时间（HOLD）：命令撤销后地址（以及写操作数据）的保持 HCLK 周期数，
                                     范围 0x00 ~ 0xFF。 */

  uint32_t FSMC_HiZSetupTime;   /*!< 高阻建立时间（HIZ）：写访问开始后数据总线保持高阻态的 HCLK 周期数，
                                     范围 0x00 ~ 0xFF。 */
}FSMC_NAND_PCCARDTimingInitTypeDef;

/**
  * @brief  FSMC NAND Flash 初始化结构体
  */
typedef struct
{
  uint32_t FSMC_Bank;              /*!< 指定要使用的 NAND 存储块（Bank2 或 Bank3）。
                                      取值见 @ref FSMC_NAND_Bank */

  uint32_t FSMC_Waitfeature;      /*!< 使能或禁止 NAND 存储块的等待特性（NWAIT）。
                                       取值见 @ref FSMC_Wait_feature */

  uint32_t FSMC_MemoryDataWidth;  /*!< 指定外部 NAND 数据总线宽度（8 位或 16 位）。
                                       取值见 @ref FSMC_Data_Width */

  uint32_t FSMC_ECC;              /*!< 使能或禁止硬件 ECC 校验计算。
                                       取值见 @ref FSMC_ECC */

  uint32_t FSMC_ECCPageSize;      /*!< 指定扩展 ECC 计算的页大小（256 ~ 8192 字节）。
                                       取值见 @ref FSMC_ECC_Page_Size */

  uint32_t FSMC_TCLRSetupTime;    /*!< CLE 拉低到 RE 拉低的延迟（HCLK 周期数），范围 0 ~ 0xFF。 */

  uint32_t FSMC_TARSetupTime;     /*!< ALE 拉低到 RE 拉低的延迟（HCLK 周期数），范围 0x00 ~ 0xFF。 */

  FSMC_NAND_PCCARDTimingInitTypeDef*  FSMC_CommonSpaceTimingStruct;   /*!< FSMC 通用空间时序参数指针 */

  FSMC_NAND_PCCARDTimingInitTypeDef*  FSMC_AttributeSpaceTimingStruct; /*!< FSMC 属性空间时序参数指针 */
}FSMC_NANDInitTypeDef;

/**
  * @brief  FSMC PCCARD（PC 卡）初始化结构体
  */

typedef struct
{
  uint32_t FSMC_Waitfeature;    /*!< 使能或禁止存储块的等待特性（NWAIT）。
                                    取值见 @ref FSMC_Wait_feature */

  uint32_t FSMC_TCLRSetupTime;  /*!< CLE 拉低到 RE 拉低的延迟（HCLK 周期数），范围 0 ~ 0xFF。 */

  uint32_t FSMC_TARSetupTime;   /*!< ALE 拉低到 RE 拉低的延迟（HCLK 周期数），范围 0x00 ~ 0xFF。 */


  FSMC_NAND_PCCARDTimingInitTypeDef*  FSMC_CommonSpaceTimingStruct; /*!< FSMC 通用空间时序参数指针 */

  FSMC_NAND_PCCARDTimingInitTypeDef*  FSMC_AttributeSpaceTimingStruct;  /*!< FSMC 属性空间时序参数指针 */

  FSMC_NAND_PCCARDTimingInitTypeDef*  FSMC_IOSpaceTimingStruct; /*!< FSMC I/O 空间时序参数指针 */
}FSMC_PCCARDInitTypeDef;

/* 导出常量 ------------------------------------------------------------------*/

/** @defgroup FSMC_Exported_Constants FSMC 导出常量
  * @{
  */

/** @defgroup FSMC_NORSRAM_Bank FSMC NOR/SRAM 存储块（Bank1）
  * @{
  */
/** @brief Bank1 NOR/SRAM 子块 1（片选 NE1，基地址 0x60000000） */
#define FSMC_Bank1_NORSRAM1                      ((uint32_t)0x00000000)
/** @brief Bank1 NOR/SRAM 子块 2（片选 NE2，基地址 0x64000000） */
#define FSMC_Bank1_NORSRAM2                      ((uint32_t)0x00000002)
/** @brief Bank1 NOR/SRAM 子块 3（片选 NE3，基地址 0x68000000） */
#define FSMC_Bank1_NORSRAM3                      ((uint32_t)0x00000004)
/** @brief Bank1 NOR/SRAM 子块 4（片选 NE4，基地址 0x6C000000） */
#define FSMC_Bank1_NORSRAM4                      ((uint32_t)0x00000006)
/**
  * @}
  */

/** @defgroup FSMC_NAND_Bank FSMC NAND 存储块（Bank2/Bank3）
  * @{
  */
/** @brief Bank2 NAND 存储块（基地址 0x70000000） */
#define FSMC_Bank2_NAND                          ((uint32_t)0x00000010)
/** @brief Bank3 NAND 存储块（基地址 0x80000000） */
#define FSMC_Bank3_NAND                          ((uint32_t)0x00000100)
/**
  * @}
  */

/** @defgroup FSMC_PCCARD_Bank FSMC PCCARD 存储块（Bank4）
  * @{
  */
/** @brief Bank4 PCCARD 存储块（基地址 0x90000000） */
#define FSMC_Bank4_PCCARD                        ((uint32_t)0x00001000)
/**
  * @}
  */

/** @brief 校验 NOR/SRAM 存储块参数是否合法 */
#define IS_FSMC_NORSRAM_BANK(BANK) (((BANK) == FSMC_Bank1_NORSRAM1) || \
                                    ((BANK) == FSMC_Bank1_NORSRAM2) || \
                                    ((BANK) == FSMC_Bank1_NORSRAM3) || \
                                    ((BANK) == FSMC_Bank1_NORSRAM4))

/** @brief 校验 NAND 存储块参数是否合法 */
#define IS_FSMC_NAND_BANK(BANK) (((BANK) == FSMC_Bank2_NAND) || \
                                 ((BANK) == FSMC_Bank3_NAND))

/** @brief 校验支持状态标志查询的存储块参数是否合法 */
#define IS_FSMC_GETFLAG_BANK(BANK) (((BANK) == FSMC_Bank2_NAND) || \
                                    ((BANK) == FSMC_Bank3_NAND) || \
                                    ((BANK) == FSMC_Bank4_PCCARD))

/** @brief 校验支持中断功能的存储块参数是否合法 */
#define IS_FSMC_IT_BANK(BANK) (((BANK) == FSMC_Bank2_NAND) || \
                               ((BANK) == FSMC_Bank3_NAND) || \
                               ((BANK) == FSMC_Bank4_PCCARD))

/** @defgroup FSMC_NOR_SRAM_Controller FSMC NOR/SRAM 控制器配置
  * @{
  */

/** @defgroup FSMC_Data_Address_Bus_Multiplexing 数据/地址总线复用控制
  * @{
  */

/** @brief 禁止地址/数据线复用（分离总线，常规 SRAM 与 8080 LCD 使用） */
#define FSMC_DataAddressMux_Disable                ((uint32_t)0x00000000)
/** @brief 使能地址/数据线复用（ADMUX 模式，需配合 NADV 锁存器） */
#define FSMC_DataAddressMux_Enable                 ((uint32_t)0x00000002)
/** @brief 校验总线复用参数是否合法 */
#define IS_FSMC_MUX(MUX) (((MUX) == FSMC_DataAddressMux_Disable) || \
                          ((MUX) == FSMC_DataAddressMux_Enable))
/**
  * @}
  */

/** @defgroup FSMC_Memory_Type 外部存储器类型
  * @{
  */

/** @brief SRAM/ROM 类型（驱动 8080 并口 TFT-LCD 常选此项） */
#define FSMC_MemoryType_SRAM                     ((uint32_t)0x00000000)
/** @brief PSRAM/CRAM（伪静态 RAM）类型 */
#define FSMC_MemoryType_PSRAM                    ((uint32_t)0x00000004)
/** @brief NOR Flash 类型 */
#define FSMC_MemoryType_NOR                      ((uint32_t)0x00000008)
/** @brief 校验存储器类型参数是否合法 */
#define IS_FSMC_MEMORY(MEMORY) (((MEMORY) == FSMC_MemoryType_SRAM) || \
                                ((MEMORY) == FSMC_MemoryType_PSRAM)|| \
                                ((MEMORY) == FSMC_MemoryType_NOR))
/**
  * @}
  */

/** @defgroup FSMC_Data_Width 存储器数据总线宽度
  * @{
  */

/** @brief 8 位数据总线宽度 */
#define FSMC_MemoryDataWidth_8b                  ((uint32_t)0x00000000)
/** @brief 16 位数据总线宽度（注意 16 位模式下内部 HADDR[25:1] 映射至外部地址线 A[24:0]） */
#define FSMC_MemoryDataWidth_16b                 ((uint32_t)0x00000010)
/** @brief 校验数据总线宽度参数是否合法 */
#define IS_FSMC_MEMORY_WIDTH(WIDTH) (((WIDTH) == FSMC_MemoryDataWidth_8b) || \
                                     ((WIDTH) == FSMC_MemoryDataWidth_16b))
/**
  * @}
  */

/** @defgroup FSMC_Burst_Access_Mode 突发访问模式
  * @{
  */

/** @brief 禁止突发访问模式（异步访问） */
#define FSMC_BurstAccessMode_Disable             ((uint32_t)0x00000000)
/** @brief 使能突发访问模式（仅同步存储器有效） */
#define FSMC_BurstAccessMode_Enable              ((uint32_t)0x00000100)
/** @brief 校验突发访问模式参数是否合法 */
#define IS_FSMC_BURSTMODE(STATE) (((STATE) == FSMC_BurstAccessMode_Disable) || \
                                  ((STATE) == FSMC_BurstAccessMode_Enable))
/**
  * @}
  */

/** @defgroup FSMC_AsynchronousWait 异步传输等待控制
  * @{
  */
/** @brief 禁止异步传输时使用 NWAIT 等待信号 */
#define FSMC_AsynchronousWait_Disable            ((uint32_t)0x00000000)
/** @brief 使能异步传输时使用 NWAIT 等待信号 */
#define FSMC_AsynchronousWait_Enable             ((uint32_t)0x00008000)
/** @brief 校验异步等待参数是否合法 */
#define IS_FSMC_ASYNWAIT(STATE) (((STATE) == FSMC_AsynchronousWait_Disable) || \
                                 ((STATE) == FSMC_AsynchronousWait_Enable))
/**
  * @}
  */

/** @defgroup FSMC_Wait_Signal_Polarity 等待信号极性
  * @{
  */
/** @brief NWAIT 低电平有效 */
#define FSMC_WaitSignalPolarity_Low              ((uint32_t)0x00000000)
/** @brief NWAIT 高电平有效 */
#define FSMC_WaitSignalPolarity_High             ((uint32_t)0x00000200)
/** @brief 校验等待信号极性参数是否合法 */
#define IS_FSMC_WAIT_POLARITY(POLARITY) (((POLARITY) == FSMC_WaitSignalPolarity_Low) || \
                                         ((POLARITY) == FSMC_WaitSignalPolarity_High))
/**
  * @}
  */

/** @defgroup FSMC_Wrap_Mode 回环突发模式
  * @{
  */
/** @brief 禁止回环突发模式 */
#define FSMC_WrapMode_Disable                    ((uint32_t)0x00000000)
/** @brief 使能回环突发模式 */
#define FSMC_WrapMode_Enable                     ((uint32_t)0x00000400)
/** @brief 校验回环模式参数是否合法 */
#define IS_FSMC_WRAP_MODE(MODE) (((MODE) == FSMC_WrapMode_Disable) || \
                                 ((MODE) == FSMC_WrapMode_Enable))
/**
  * @}
  */

/** @defgroup FSMC_Wait_Timing 等待信号有效时机
  * @{
  */
/** @brief NWAIT 在等待状态前一时钟周期有效 */
#define FSMC_WaitSignalActive_BeforeWaitState    ((uint32_t)0x00000000)
/** @brief NWAIT 在等待状态期间有效 */
#define FSMC_WaitSignalActive_DuringWaitState    ((uint32_t)0x00000800)
/** @brief 校验等待时机参数是否合法 */
#define IS_FSMC_WAIT_SIGNAL_ACTIVE(ACTIVE) (((ACTIVE) == FSMC_WaitSignalActive_BeforeWaitState) || \
                                            ((ACTIVE) == FSMC_WaitSignalActive_DuringWaitState))
/**
  * @}
  */

/** @defgroup FSMC_Write_Operation 写操作控制
  * @{
  */
/** @brief 禁止对所选存储块的写操作 */
#define FSMC_WriteOperation_Disable                     ((uint32_t)0x00000000)
/** @brief 使能对所选存储块的写操作 */
#define FSMC_WriteOperation_Enable                      ((uint32_t)0x00001000)
/** @brief 校验写操作控制参数是否合法 */
#define IS_FSMC_WRITE_OPERATION(OPERATION) (((OPERATION) == FSMC_WriteOperation_Disable) || \
                                            ((OPERATION) == FSMC_WriteOperation_Enable))
/**
  * @}
  */

/** @defgroup FSMC_Wait_Signal 等待信号使能
  * @{
  */
/** @brief 禁止通过 NWAIT 插入等待状态 */
#define FSMC_WaitSignal_Disable                  ((uint32_t)0x00000000)
/** @brief 使能通过 NWAIT 插入等待状态 */
#define FSMC_WaitSignal_Enable                   ((uint32_t)0x00002000)
/** @brief 校验等待信号使能参数是否合法 */
#define IS_FSMC_WAITE_SIGNAL(SIGNAL) (((SIGNAL) == FSMC_WaitSignal_Disable) || \
                                      ((SIGNAL) == FSMC_WaitSignal_Enable))
/**
  * @}
  */

/** @defgroup FSMC_Extended_Mode 扩展模式（读写独立时序）
  * @{
  */
/** @brief 禁止扩展模式（读写共用 FSMC_ReadWriteTimingStruct） */
#define FSMC_ExtendedMode_Disable                ((uint32_t)0x00000000)
/** @brief 使能扩展模式（读使用 FSMC_ReadWriteTimingStruct，写使用 FSMC_WriteTimingStruct） */
#define FSMC_ExtendedMode_Enable                 ((uint32_t)0x00004000)

/** @brief 校验扩展模式参数是否合法 */
#define IS_FSMC_EXTENDED_MODE(MODE) (((MODE) == FSMC_ExtendedMode_Disable) || \
                                     ((MODE) == FSMC_ExtendedMode_Enable))
/**
  * @}
  */

/** @defgroup FSMC_Write_Burst 写突发控制
  * @{
  */

/** @brief 禁止写突发（始终以异步模式写入） */
#define FSMC_WriteBurst_Disable                  ((uint32_t)0x00000000)
/** @brief 使能写突发（同步突发模式写入） */
#define FSMC_WriteBurst_Enable                   ((uint32_t)0x00080000)
/** @brief 校验写突发参数是否合法 */
#define IS_FSMC_WRITE_BURST(BURST) (((BURST) == FSMC_WriteBurst_Disable) || \
                                    ((BURST) == FSMC_WriteBurst_Enable))
/**
  * @}
  */

/** @defgroup FSMC_Address_Setup_Time 地址建立时间校验
  * @{
  */
/** @brief 校验地址建立时间（0 ~ 0xF） */
#define IS_FSMC_ADDRESS_SETUP_TIME(TIME) ((TIME) <= 0xF)
/**
  * @}
  */

/** @defgroup FSMC_Address_Hold_Time 地址保持时间校验
  * @{
  */
/** @brief 校验地址保持时间（0 ~ 0xF） */
#define IS_FSMC_ADDRESS_HOLD_TIME(TIME) ((TIME) <= 0xF)
/**
  * @}
  */

/** @defgroup FSMC_Data_Setup_Time 数据建立时间校验
  * @{
  */
/** @brief 校验数据建立时间（1 ~ 0xFF） */
#define IS_FSMC_DATASETUP_TIME(TIME) (((TIME) > 0) && ((TIME) <= 0xFF))
/**
  * @}
  */

/** @defgroup FSMC_Bus_Turn_around_Duration 总线周转时间校验
  * @{
  */
/** @brief 校验总线周转时间（0 ~ 0xF） */
#define IS_FSMC_TURNAROUND_TIME(TIME) ((TIME) <= 0xF)
/**
  * @}
  */

/** @defgroup FSMC_CLK_Division CLK 分频系数校验
  * @{
  */
/** @brief 校验 CLK 分频系数（0 ~ 0xF） */
#define IS_FSMC_CLK_DIV(DIV) ((DIV) <= 0xF)
/**
  * @}
  */

/** @defgroup FSMC_Data_Latency 数据延迟校验
  * @{
  */
/** @brief 校验数据延迟（0 ~ 0xF） */
#define IS_FSMC_DATA_LATENCY(LATENCY) ((LATENCY) <= 0xF)
/**
  * @}
  */

/** @defgroup FSMC_Access_Mode 异步访问模式
  * @{
  */
/** @brief 异步访问模式 A（SRAM/CRAM 与 8080 TFT-LCD 常用） */
#define FSMC_AccessMode_A                        ((uint32_t)0x00000000)
/** @brief 异步访问模式 B */
#define FSMC_AccessMode_B                        ((uint32_t)0x10000000)
/** @brief 异步访问模式 C */
#define FSMC_AccessMode_C                        ((uint32_t)0x20000000)
/** @brief 异步访问模式 D */
#define FSMC_AccessMode_D                        ((uint32_t)0x30000000)
/** @brief 校验异步访问模式参数是否合法 */
#define IS_FSMC_ACCESS_MODE(MODE) (((MODE) == FSMC_AccessMode_A) || \
                                   ((MODE) == FSMC_AccessMode_B) || \
                                   ((MODE) == FSMC_AccessMode_C) || \
                                   ((MODE) == FSMC_AccessMode_D))
/**
  * @}
  */

/**
  * @}
  */

/** @defgroup FSMC_NAND_PCCARD_Controller FSMC NAND/PCCARD 控制器配置
  * @{
  */

/** @defgroup FSMC_Wait_feature 等待特性控制
  * @{
  */
/** @brief 禁止等待特性 */
#define FSMC_Waitfeature_Disable                 ((uint32_t)0x00000000)
/** @brief 使能等待特性 */
#define FSMC_Waitfeature_Enable                  ((uint32_t)0x00000002)
/** @brief 校验等待特性参数是否合法 */
#define IS_FSMC_WAIT_FEATURE(FEATURE) (((FEATURE) == FSMC_Waitfeature_Disable) || \
                                       ((FEATURE) == FSMC_Waitfeature_Enable))
/**
  * @}
  */


/** @defgroup FSMC_ECC 硬件 ECC 校验控制
  * @{
  */
/** @brief 禁止 NAND 硬件 ECC 计算 */
#define FSMC_ECC_Disable                         ((uint32_t)0x00000000)
/** @brief 使能 NAND 硬件 ECC 计算 */
#define FSMC_ECC_Enable                          ((uint32_t)0x00000040)
/** @brief 校验 ECC 状态参数是否合法 */
#define IS_FSMC_ECC_STATE(STATE) (((STATE) == FSMC_ECC_Disable) || \
                                  ((STATE) == FSMC_ECC_Enable))
/**
  * @}
  */

/** @defgroup FSMC_ECC_Page_Size ECC 校验页大小
  * @{
  */
/** @brief ECC 页大小：256 字节 */
#define FSMC_ECCPageSize_256Bytes                ((uint32_t)0x00000000)
/** @brief ECC 页大小：512 字节 */
#define FSMC_ECCPageSize_512Bytes                ((uint32_t)0x00020000)
/** @brief ECC 页大小：1024 字节 */
#define FSMC_ECCPageSize_1024Bytes               ((uint32_t)0x00040000)
/** @brief ECC 页大小：2048 字节 */
#define FSMC_ECCPageSize_2048Bytes               ((uint32_t)0x00060000)
/** @brief ECC 页大小：4096 字节 */
#define FSMC_ECCPageSize_4096Bytes               ((uint32_t)0x00080000)
/** @brief ECC 页大小：8192 字节 */
#define FSMC_ECCPageSize_8192Bytes               ((uint32_t)0x000A0000)
/** @brief 校验 ECC 页大小参数是否合法 */
#define IS_FSMC_ECCPAGE_SIZE(SIZE) (((SIZE) == FSMC_ECCPageSize_256Bytes) || \
                                    ((SIZE) == FSMC_ECCPageSize_512Bytes) || \
                                    ((SIZE) == FSMC_ECCPageSize_1024Bytes) || \
                                    ((SIZE) == FSMC_ECCPageSize_2048Bytes) || \
                                    ((SIZE) == FSMC_ECCPageSize_4096Bytes) || \
                                    ((SIZE) == FSMC_ECCPageSize_8192Bytes))
/**
  * @}
  */

/** @defgroup FSMC_TCLR_Setup_Time CLE 到 RE 建立时间校验
  * @{
  */
/** @brief 校验 CLE 到 RE 建立时间（0 ~ 0xFF） */
#define IS_FSMC_TCLR_TIME(TIME) ((TIME) <= 0xFF)
/**
  * @}
  */

/** @defgroup FSMC_TAR_Setup_Time ALE 到 RE 建立时间校验
  * @{
  */
/** @brief 校验 ALE 到 RE 建立时间（0 ~ 0xFF） */
#define IS_FSMC_TAR_TIME(TIME) ((TIME) <= 0xFF)
/**
  * @}
  */

/** @defgroup FSMC_Setup_Time 建立时间校验
  * @{
  */
/** @brief 校验建立时间（0 ~ 0xFF） */
#define IS_FSMC_SETUP_TIME(TIME) ((TIME) <= 0xFF)
/**
  * @}
  */

/** @defgroup FSMC_Wait_Setup_Time 等待建立时间校验
  * @{
  */
/** @brief 校验等待建立时间（0 ~ 0xFF） */
#define IS_FSMC_WAIT_TIME(TIME) ((TIME) <= 0xFF)
/**
  * @}
  */

/** @defgroup FSMC_Hold_Setup_Time 保持建立时间校验
  * @{
  */
/** @brief 校验保持建立时间（0 ~ 0xFF） */
#define IS_FSMC_HOLD_TIME(TIME) ((TIME) <= 0xFF)
/**
  * @}
  */

/** @defgroup FSMC_HiZ_Setup_Time 高阻建立时间校验
  * @{
  */
/** @brief 校验高阻建立时间（0 ~ 0xFF） */
#define IS_FSMC_HIZ_TIME(TIME) ((TIME) <= 0xFF)
/**
  * @}
  */

/** @defgroup FSMC_Interrupt_sources FSMC 中断源（NAND/PCCARD）
  * @{
  */
/** @brief 上升沿检测中断 */
#define FSMC_IT_RisingEdge                       ((uint32_t)0x00000008)
/** @brief 高电平检测中断 */
#define FSMC_IT_Level                            ((uint32_t)0x00000010)
/** @brief 下降沿检测中断 */
#define FSMC_IT_FallingEdge                      ((uint32_t)0x00000020)
/** @brief 校验中断组合掩码是否合法 */
#define IS_FSMC_IT(IT) ((((IT) & (uint32_t)0xFFFFFFC7) == 0x00000000) && ((IT) != 0x00000000))
/** @brief 校验待查询的单个中断源参数是否合法 */
#define IS_FSMC_GET_IT(IT) (((IT) == FSMC_IT_RisingEdge) || \
                            ((IT) == FSMC_IT_Level) || \
                            ((IT) == FSMC_IT_FallingEdge))
/**
  * @}
  */

/** @defgroup FSMC_Flags FSMC 状态标志（NAND/PCCARD）
  * @{
  */
/** @brief 上升沿检测标志 */
#define FSMC_FLAG_RisingEdge                     ((uint32_t)0x00000001)
/** @brief 高电平检测标志 */
#define FSMC_FLAG_Level                          ((uint32_t)0x00000002)
/** @brief 下降沿检测标志 */
#define FSMC_FLAG_FallingEdge                    ((uint32_t)0x00000004)
/** @brief FIFO 空标志（仅查询，不可软件清除） */
#define FSMC_FLAG_FEMPT                          ((uint32_t)0x00000040)
/** @brief 校验待查询的单个状态标志参数是否合法 */
#define IS_FSMC_GET_FLAG(FLAG) (((FLAG) == FSMC_FLAG_RisingEdge) || \
                                ((FLAG) == FSMC_FLAG_Level) || \
                                ((FLAG) == FSMC_FLAG_FallingEdge) || \
                                ((FLAG) == FSMC_FLAG_FEMPT))

/** @brief 校验待清除的状态标志组合掩码是否合法 */
#define IS_FSMC_CLEAR_FLAG(FLAG) ((((FLAG) & (uint32_t)0xFFFFFFF8) == 0x00000000) && ((FLAG) != 0x00000000))
/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

/* 导出宏 --------------------------------------------------------------------*/
/* 导出函数 ------------------------------------------------------------------*/

/* NOR/SRAM 控制器函数 ********************************************************/
/**
  * @brief  将指定的 FSMC NOR/SRAM 存储块寄存器复位为默认值
  * @param  FSMC_Bank: 取值见 @ref FSMC_NORSRAM_Bank（Bank1_NORSRAM1 ~ 4）
  * @retval None
  */
void FSMC_NORSRAMDeInit(uint32_t FSMC_Bank);

/**
  * @brief  按照初始化结构体配置指定的 FSMC NOR/SRAM 存储块
  * @param  FSMC_NORSRAMInitStruct: 指向 @ref FSMC_NORSRAMInitTypeDef 的指针
  * @retval None
  */
void FSMC_NORSRAMInit(FSMC_NORSRAMInitTypeDef* FSMC_NORSRAMInitStruct);

/**
  * @brief  用默认值填充 FSMC_NORSRAMInitTypeDef 结构体成员
  * @param  FSMC_NORSRAMInitStruct: 待初始化的结构体指针
  * @retval None
  */
void FSMC_NORSRAMStructInit(FSMC_NORSRAMInitTypeDef* FSMC_NORSRAMInitStruct);

/**
  * @brief  使能或禁止指定的 FSMC NOR/SRAM 存储块
  * @param  FSMC_Bank: 取值见 @ref FSMC_NORSRAM_Bank
  * @param  NewState: ENABLE 或 DISABLE
  * @retval None
  */
void FSMC_NORSRAMCmd(uint32_t FSMC_Bank, FunctionalState NewState);

/* NAND 控制器函数 ************************************************************/
/**
  * @brief  将指定的 FSMC NAND 存储块寄存器复位为默认值
  * @param  FSMC_Bank: FSMC_Bank2_NAND 或 FSMC_Bank3_NAND
  * @retval None
  */
void FSMC_NANDDeInit(uint32_t FSMC_Bank);

/**
  * @brief  按照初始化结构体配置指定的 FSMC NAND 存储块
  * @param  FSMC_NANDInitStruct: 指向 @ref FSMC_NANDInitTypeDef 的指针
  * @retval None
  */
void FSMC_NANDInit(FSMC_NANDInitTypeDef* FSMC_NANDInitStruct);

/**
  * @brief  用默认值填充 FSMC_NANDInitTypeDef 结构体成员
  * @param  FSMC_NANDInitStruct: 待初始化的结构体指针
  * @retval None
  */
void FSMC_NANDStructInit(FSMC_NANDInitTypeDef* FSMC_NANDInitStruct);

/**
  * @brief  使能或禁止指定的 FSMC NAND 存储块
  * @param  FSMC_Bank: FSMC_Bank2_NAND 或 FSMC_Bank3_NAND
  * @param  NewState: ENABLE 或 DISABLE
  * @retval None
  */
void FSMC_NANDCmd(uint32_t FSMC_Bank, FunctionalState NewState);

/**
  * @brief  使能或禁止指定 NAND 存储块的硬件 ECC 计算功能
  * @param  FSMC_Bank: FSMC_Bank2_NAND 或 FSMC_Bank3_NAND
  * @param  NewState: ENABLE 或 DISABLE
  * @retval None
  */
void FSMC_NANDECCCmd(uint32_t FSMC_Bank, FunctionalState NewState);

/**
  * @brief  读取指定 NAND 存储块当前计算完成的硬件 ECC 值
  * @param  FSMC_Bank: FSMC_Bank2_NAND 或 FSMC_Bank3_NAND
  * @retval uint32_t: 32 位 ECC 校验结果
  */
uint32_t FSMC_GetECC(uint32_t FSMC_Bank);

/* PCCARD 控制器函数 **********************************************************/
/**
  * @brief  将 FSMC PCCARD（Bank4）寄存器复位为默认值
  * @retval None
  */
void FSMC_PCCARDDeInit(void);

/**
  * @brief  按照初始化结构体配置 FSMC PCCARD 存储块
  * @param  FSMC_PCCARDInitStruct: 指向 @ref FSMC_PCCARDInitTypeDef 的指针
  * @retval None
  */
void FSMC_PCCARDInit(FSMC_PCCARDInitTypeDef* FSMC_PCCARDInitStruct);

/**
  * @brief  用默认值填充 FSMC_PCCARDInitTypeDef 结构体成员
  * @param  FSMC_PCCARDInitStruct: 待初始化的结构体指针
  * @retval None
  */
void FSMC_PCCARDStructInit(FSMC_PCCARDInitTypeDef* FSMC_PCCARDInitStruct);

/**
  * @brief  使能或禁止 FSMC PCCARD 存储块
  * @param  NewState: ENABLE 或 DISABLE
  * @retval None
  */
void FSMC_PCCARDCmd(FunctionalState NewState);

/* 中断与标志位管理函数 *******************************************************/
/**
  * @brief  使能或禁止指定 NAND/PCCARD 存储块的 FSMC 中断
  * @param  FSMC_Bank: Bank2_NAND、Bank3_NAND 或 Bank4_PCCARD
  * @param  FSMC_IT: 中断源掩码，取值见 @ref FSMC_Interrupt_sources
  * @param  NewState: ENABLE 或 DISABLE
  * @retval None
  */
void FSMC_ITConfig(uint32_t FSMC_Bank, uint32_t FSMC_IT, FunctionalState NewState);

/**
  * @brief  检查指定 NAND/PCCARD 存储块的 FSMC 状态标志
  * @param  FSMC_Bank: Bank2_NAND、Bank3_NAND 或 Bank4_PCCARD
  * @param  FSMC_FLAG: 状态标志，取值见 @ref FSMC_Flags
  * @retval FlagStatus: SET 或 RESET
  */
FlagStatus FSMC_GetFlagStatus(uint32_t FSMC_Bank, uint32_t FSMC_FLAG);

/**
  * @brief  清除指定 NAND/PCCARD 存储块的 FSMC 状态标志
  * @param  FSMC_Bank: Bank2_NAND、Bank3_NAND 或 Bank4_PCCARD
  * @param  FSMC_FLAG: 待清除标志掩码（不含只读标志 FSMC_FLAG_FEMPT）
  * @retval None
  */
void FSMC_ClearFlag(uint32_t FSMC_Bank, uint32_t FSMC_FLAG);

/**
  * @brief  检查指定 NAND/PCCARD 存储块的 FSMC 中断状态
  * @param  FSMC_Bank: Bank2_NAND、Bank3_NAND 或 Bank4_PCCARD
  * @param  FSMC_IT: 中断源，取值见 @ref FSMC_Interrupt_sources
  * @retval ITStatus: SET 或 RESET
  */
ITStatus FSMC_GetITStatus(uint32_t FSMC_Bank, uint32_t FSMC_IT);

/**
  * @brief  清除指定 NAND/PCCARD 存储块的 FSMC 中断挂起位
  * @param  FSMC_Bank: Bank2_NAND、Bank3_NAND 或 Bank4_PCCARD
  * @param  FSMC_IT: 待清除中断掩码，取值见 @ref FSMC_Interrupt_sources
  * @retval None
  */
void FSMC_ClearITPendingBit(uint32_t FSMC_Bank, uint32_t FSMC_IT);

#ifdef __cplusplus
}
#endif

#endif /*__STM32F4xx_FSMC_H */
/**
  * @}
  */

/**
  * @}
  */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
