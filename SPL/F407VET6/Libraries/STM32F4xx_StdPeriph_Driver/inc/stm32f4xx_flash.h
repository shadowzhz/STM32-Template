/**
  ******************************************************************************
  * @file    stm32f4xx_flash.h
  * @author  MCD Application Team
  * @version V1.8.0
  * @date    04-November-2016
  * @brief   本文件包含 FLASH 固件库的所有函数原型。
  * @note    STM32F407 内部 Flash 按非均匀扇区（Sector）擦除（F407VET6 512KB 为 Sector 0~7：
  *          0~3 各 16KB，Sector 4 为 64KB，Sector 5~7 各 128KB；1MB 型号扩至 Sector 11）。
  *          系统时钟运行在 168MHz（2.7V~3.6V）时，需配置 5 个等待周期（FLASH_Latency_5）
  *          并开启预取缓冲与指令/数据缓存（ICache/DCache）。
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
#ifndef __STM32F4xx_FLASH_H
#define __STM32F4xx_FLASH_H

#ifdef __cplusplus
 extern "C" {
#endif

/* 头文件包含 ------------------------------------------------------------------*/
#include "stm32f4xx.h"

/** @addtogroup STM32F4xx_StdPeriph_Driver   STM32F4xx 标准外设驱动
  * @{
  */

/** @addtogroup FLASH   FLASH 驱动模块
  * @{
  */

/* 导出类型 --------------------------------------------------------------------*/
/**
  * @brief FLASH 操作状态枚举
  */
typedef enum
{
  FLASH_BUSY = 1,          /*!< FLASH 正忙（正在执行擦除或编程操作） */
  FLASH_ERROR_RD,          /*!< 读保护错误（PCROP 专有代码读保护触发） */
  FLASH_ERROR_PGS,         /*!< 编程顺序错误（PG/SER/MER 等控制位时序错误） */
  FLASH_ERROR_PGP,         /*!< 编程并行度错误（PSIZE 位宽与供电电压不匹配） */
  FLASH_ERROR_PGA,         /*!< 编程对齐错误（地址未按当前 PSIZE 位宽对齐） */
  FLASH_ERROR_WRP,         /*!< 写保护错误（目标扇区处于写保护状态） */
  FLASH_ERROR_PROGRAM,     /*!< 编程错误 */
  FLASH_ERROR_OPERATION,   /*!< 操作错误（通用 Flash 操作异常） */
  FLASH_COMPLETE           /*!< 操作成功完成 */
}FLASH_Status;

/* 导出常量 --------------------------------------------------------------------*/

/** @defgroup FLASH_Exported_Constants   FLASH 导出常量
  * @{
  */

/** @defgroup Flash_Latency   FLASH 等待周期（Latency）
  * @{
  * @note 2.7V~3.6V 供电下，STM32F407 在 168MHz 主频时必须配置为 FLASH_Latency_5（5WS）。
  */
/** @brief 0 个等待周期 */
#define FLASH_Latency_0                ((uint8_t)0x0000)
/** @brief 1 个等待周期 */
#define FLASH_Latency_1                ((uint8_t)0x0001)
/** @brief 2 个等待周期 */
#define FLASH_Latency_2                ((uint8_t)0x0002)
/** @brief 3 个等待周期 */
#define FLASH_Latency_3                ((uint8_t)0x0003)
/** @brief 4 个等待周期 */
#define FLASH_Latency_4                ((uint8_t)0x0004)
/** @brief 5 个等待周期（F407 @ 168MHz, 2.7~3.6V 标准配置） */
#define FLASH_Latency_5                ((uint8_t)0x0005)
/** @brief 6 个等待周期 */
#define FLASH_Latency_6                ((uint8_t)0x0006)
/** @brief 7 个等待周期 */
#define FLASH_Latency_7                ((uint8_t)0x0007)
/** @brief 8 个等待周期 */
#define FLASH_Latency_8                ((uint8_t)0x0008)
/** @brief 9 个等待周期 */
#define FLASH_Latency_9                ((uint8_t)0x0009)
/** @brief 10 个等待周期 */
#define FLASH_Latency_10               ((uint8_t)0x000A)
/** @brief 11 个等待周期 */
#define FLASH_Latency_11               ((uint8_t)0x000B)
/** @brief 12 个等待周期 */
#define FLASH_Latency_12               ((uint8_t)0x000C)
/** @brief 13 个等待周期 */
#define FLASH_Latency_13               ((uint8_t)0x000D)
/** @brief 14 个等待周期 */
#define FLASH_Latency_14               ((uint8_t)0x000E)
/** @brief 15 个等待周期 */
#define FLASH_Latency_15               ((uint8_t)0x000F)


#define IS_FLASH_LATENCY(LATENCY) (((LATENCY) == FLASH_Latency_0)  || \
                                   ((LATENCY) == FLASH_Latency_1)  || \
                                   ((LATENCY) == FLASH_Latency_2)  || \
                                   ((LATENCY) == FLASH_Latency_3)  || \
                                   ((LATENCY) == FLASH_Latency_4)  || \
                                   ((LATENCY) == FLASH_Latency_5)  || \
                                   ((LATENCY) == FLASH_Latency_6)  || \
                                   ((LATENCY) == FLASH_Latency_7)  || \
                                   ((LATENCY) == FLASH_Latency_8)  || \
                                   ((LATENCY) == FLASH_Latency_9)  || \
                                   ((LATENCY) == FLASH_Latency_10) || \
                                   ((LATENCY) == FLASH_Latency_11) || \
                                   ((LATENCY) == FLASH_Latency_12) || \
                                   ((LATENCY) == FLASH_Latency_13) || \
                                   ((LATENCY) == FLASH_Latency_14) || \
                                   ((LATENCY) == FLASH_Latency_15))
/**
  * @}
  */

/** @defgroup FLASH_Voltage_Range   FLASH 擦写供电电压范围
  * @{
  * @note 供电电压决定编程/擦除的最大并行度（PSIZE）：3.3V 常用 VoltageRange_3（32 位字并行）。
  */
/** @brief 工作电压范围：1.8V ~ 2.1V（仅支持 8 位字节并行操作） */
#define VoltageRange_1        ((uint8_t)0x00)
/** @brief 工作电压范围：2.1V ~ 2.7V（支持 16 位半字并行操作） */
#define VoltageRange_2        ((uint8_t)0x01)
/** @brief 工作电压范围：2.7V ~ 3.6V（支持 32 位字并行操作，3.3V 系统常用） */
#define VoltageRange_3        ((uint8_t)0x02)
/** @brief 工作电压范围：2.7V ~ 3.6V + 外部 Vpp（支持 64 位双字并行操作） */
#define VoltageRange_4        ((uint8_t)0x03)

#define IS_VOLTAGERANGE(RANGE)(((RANGE) == VoltageRange_1) || \
                               ((RANGE) == VoltageRange_2) || \
                               ((RANGE) == VoltageRange_3) || \
                               ((RANGE) == VoltageRange_4))
/**
  * @}
  */

/** @defgroup FLASH_Sectors   FLASH 扇区编号定义
  * @{
  * @note STM32F4 采用非均匀扇区擦除；F407VET6（512KB）有效扇区为 Sector 0~7：
  *       - Sector 0~3: 各 16KB（0x08000000 ~ 0x0800FFFF）
  *       - Sector 4  : 64KB   （0x08010000 ~ 0x0801FFFF）
  *       - Sector 5~7: 各 128KB（0x08020000 ~ 0x0807FFFF）
  *       Sector 8~11 仅适用于 1MB 型号，Sector 12~23 仅适用于 2MB 双 Bank 型号。
  */
/** @brief 扇区 0（16KB，0x08000000 ~ 0x08003FFF） */
#define FLASH_Sector_0     ((uint16_t)0x0000)
/** @brief 扇区 1（16KB，0x08004000 ~ 0x08007FFF） */
#define FLASH_Sector_1     ((uint16_t)0x0008)
/** @brief 扇区 2（16KB，0x08008000 ~ 0x0800BFFF） */
#define FLASH_Sector_2     ((uint16_t)0x0010)
/** @brief 扇区 3（16KB，0x0800C000 ~ 0x0800FFFF） */
#define FLASH_Sector_3     ((uint16_t)0x0018)
/** @brief 扇区 4（64KB，0x08010000 ~ 0x0801FFFF） */
#define FLASH_Sector_4     ((uint16_t)0x0020)
/** @brief 扇区 5（128KB，0x08020000 ~ 0x0803FFFF） */
#define FLASH_Sector_5     ((uint16_t)0x0028)
/** @brief 扇区 6（128KB，0x08040000 ~ 0x0805FFFF） */
#define FLASH_Sector_6     ((uint16_t)0x0030)
/** @brief 扇区 7（128KB，0x08060000 ~ 0x0807FFFF） */
#define FLASH_Sector_7     ((uint16_t)0x0038)
/** @brief 扇区 8（128KB，仅 1MB/2MB 型号） */
#define FLASH_Sector_8     ((uint16_t)0x0040)
/** @brief 扇区 9（128KB，仅 1MB/2MB 型号） */
#define FLASH_Sector_9     ((uint16_t)0x0048)
/** @brief 扇区 10（128KB，仅 1MB/2MB 型号） */
#define FLASH_Sector_10    ((uint16_t)0x0050)
/** @brief 扇区 11（128KB，仅 1MB/2MB 型号） */
#define FLASH_Sector_11    ((uint16_t)0x0058)
/** @brief 扇区 12（Bank2，仅 2MB 型号） */
#define FLASH_Sector_12    ((uint16_t)0x0080)
/** @brief 扇区 13（Bank2，仅 2MB 型号） */
#define FLASH_Sector_13    ((uint16_t)0x0088)
/** @brief 扇区 14（Bank2，仅 2MB 型号） */
#define FLASH_Sector_14    ((uint16_t)0x0090)
/** @brief 扇区 15（Bank2，仅 2MB 型号） */
#define FLASH_Sector_15    ((uint16_t)0x0098)
/** @brief 扇区 16（Bank2，仅 2MB 型号） */
#define FLASH_Sector_16    ((uint16_t)0x00A0)
/** @brief 扇区 17（Bank2，仅 2MB 型号） */
#define FLASH_Sector_17    ((uint16_t)0x00A8)
/** @brief 扇区 18（Bank2，仅 2MB 型号） */
#define FLASH_Sector_18    ((uint16_t)0x00B0)
/** @brief 扇区 19（Bank2，仅 2MB 型号） */
#define FLASH_Sector_19    ((uint16_t)0x00B8)
/** @brief 扇区 20（Bank2，仅 2MB 型号） */
#define FLASH_Sector_20    ((uint16_t)0x00C0)
/** @brief 扇区 21（Bank2，仅 2MB 型号） */
#define FLASH_Sector_21    ((uint16_t)0x00C8)
/** @brief 扇区 22（Bank2，仅 2MB 型号） */
#define FLASH_Sector_22    ((uint16_t)0x00D0)
/** @brief 扇区 23（Bank2，仅 2MB 型号） */
#define FLASH_Sector_23    ((uint16_t)0x00D8)

#define IS_FLASH_SECTOR(SECTOR) (((SECTOR) == FLASH_Sector_0)   || ((SECTOR) == FLASH_Sector_1)   ||\
                                 ((SECTOR) == FLASH_Sector_2)   || ((SECTOR) == FLASH_Sector_3)   ||\
                                 ((SECTOR) == FLASH_Sector_4)   || ((SECTOR) == FLASH_Sector_5)   ||\
                                 ((SECTOR) == FLASH_Sector_6)   || ((SECTOR) == FLASH_Sector_7)   ||\
                                 ((SECTOR) == FLASH_Sector_8)   || ((SECTOR) == FLASH_Sector_9)   ||\
                                 ((SECTOR) == FLASH_Sector_10)  || ((SECTOR) == FLASH_Sector_11)  ||\
                                 ((SECTOR) == FLASH_Sector_12)  || ((SECTOR) == FLASH_Sector_13)  ||\
                                 ((SECTOR) == FLASH_Sector_14)  || ((SECTOR) == FLASH_Sector_15)  ||\
                                 ((SECTOR) == FLASH_Sector_16)  || ((SECTOR) == FLASH_Sector_17)  ||\
                                 ((SECTOR) == FLASH_Sector_18)  || ((SECTOR) == FLASH_Sector_19)  ||\
                                 ((SECTOR) == FLASH_Sector_20)  || ((SECTOR) == FLASH_Sector_21)  ||\
                                 ((SECTOR) == FLASH_Sector_22)  || ((SECTOR) == FLASH_Sector_23))

#if defined (STM32F427_437xx) || defined (STM32F429_439xx) || defined (STM32F469_479xx)
#define IS_FLASH_ADDRESS(ADDRESS) ((((ADDRESS) >= 0x08000000) && ((ADDRESS) <= 0x081FFFFF)) ||\
                                   (((ADDRESS) >= 0x1FFF7800) && ((ADDRESS) <= 0x1FFF7A0F)))
#endif /* STM32F427_437xx || STM32F429_439xx || STM32F469_479xx */

#if defined (STM32F40_41xxx) || defined(STM32F412xG)
#define IS_FLASH_ADDRESS(ADDRESS) ((((ADDRESS) >= 0x08000000) && ((ADDRESS) <= 0x080FFFFF)) ||\
                                   (((ADDRESS) >= 0x1FFF7800) && ((ADDRESS) <= 0x1FFF7A0F)))
#endif /* STM32F40_41xxx || STM32F412xG */

#if defined (STM32F401xx)
#define IS_FLASH_ADDRESS(ADDRESS) ((((ADDRESS) >= 0x08000000) && ((ADDRESS) <= 0x0803FFFF)) ||\
                                   (((ADDRESS) >= 0x1FFF7800) && ((ADDRESS) <= 0x1FFF7A0F)))
#endif /* STM32F401xx */

#if defined (STM32F411xE) || defined (STM32F446xx)
#define IS_FLASH_ADDRESS(ADDRESS) ((((ADDRESS) >= 0x08000000) && ((ADDRESS) <= 0x0807FFFF)) ||\
                                   (((ADDRESS) >= 0x1FFF7800) && ((ADDRESS) <= 0x1FFF7A0F)))
#endif /* STM32F411xE || STM32F446xx */

#if defined (STM32F410xx)
#define IS_FLASH_ADDRESS(ADDRESS) ((((ADDRESS) >= 0x08000000) && ((ADDRESS) <= 0x0801FFFF)) ||\
                                   (((ADDRESS) >= 0x1FFF7800) && ((ADDRESS) <= 0x1FFF7A0F)))
#endif /* STM32F410xx */

#if defined(STM32F413_423xx)
#define IS_FLASH_ADDRESS(ADDRESS) ((((ADDRESS) >= 0x08000000) && ((ADDRESS) <= 0x0817FFFF)) ||\
                                   (((ADDRESS) >= 0x1FFF7800) && ((ADDRESS) <= 0x1FFF7BDF)))
#endif /* STM32F413_423xx */
/**
  * @}
  */

/** @defgroup Option_Bytes_Write_Protection   选项字节写保护（WRP）
  * @{
  */
/** @brief 扇区 0 写保护 */
#define OB_WRP_Sector_0       ((uint32_t)0x00000001)
/** @brief 扇区 1 写保护 */
#define OB_WRP_Sector_1       ((uint32_t)0x00000002)
/** @brief 扇区 2 写保护 */
#define OB_WRP_Sector_2       ((uint32_t)0x00000004)
/** @brief 扇区 3 写保护 */
#define OB_WRP_Sector_3       ((uint32_t)0x00000008)
/** @brief 扇区 4 写保护 */
#define OB_WRP_Sector_4       ((uint32_t)0x00000010)
/** @brief 扇区 5 写保护 */
#define OB_WRP_Sector_5       ((uint32_t)0x00000020)
/** @brief 扇区 6 写保护 */
#define OB_WRP_Sector_6       ((uint32_t)0x00000040)
/** @brief 扇区 7 写保护 */
#define OB_WRP_Sector_7       ((uint32_t)0x00000080)
/** @brief 扇区 8 写保护 */
#define OB_WRP_Sector_8       ((uint32_t)0x00000100)
/** @brief 扇区 9 写保护 */
#define OB_WRP_Sector_9       ((uint32_t)0x00000200)
/** @brief 扇区 10 写保护 */
#define OB_WRP_Sector_10      ((uint32_t)0x00000400)
/** @brief 扇区 11 写保护 */
#define OB_WRP_Sector_11      ((uint32_t)0x00000800)
/** @brief 扇区 12 写保护（Bank2） */
#define OB_WRP_Sector_12      ((uint32_t)0x00000001)
/** @brief 扇区 13 写保护（Bank2） */
#define OB_WRP_Sector_13      ((uint32_t)0x00000002)
/** @brief 扇区 14 写保护（Bank2） */
#define OB_WRP_Sector_14      ((uint32_t)0x00000004)
/** @brief 扇区 15 写保护（Bank2） */
#define OB_WRP_Sector_15      ((uint32_t)0x00000008)
/** @brief 扇区 16 写保护（Bank2） */
#define OB_WRP_Sector_16      ((uint32_t)0x00000010)
/** @brief 扇区 17 写保护（Bank2） */
#define OB_WRP_Sector_17      ((uint32_t)0x00000020)
/** @brief 扇区 18 写保护（Bank2） */
#define OB_WRP_Sector_18      ((uint32_t)0x00000040)
/** @brief 扇区 19 写保护（Bank2） */
#define OB_WRP_Sector_19      ((uint32_t)0x00000080)
/** @brief 扇区 20 写保护（Bank2） */
#define OB_WRP_Sector_20      ((uint32_t)0x00000100)
/** @brief 扇区 21 写保护（Bank2） */
#define OB_WRP_Sector_21      ((uint32_t)0x00000200)
/** @brief 扇区 22 写保护（Bank2） */
#define OB_WRP_Sector_22      ((uint32_t)0x00000400)
/** @brief 扇区 23 写保护（Bank2） */
#define OB_WRP_Sector_23      ((uint32_t)0x00000800)
/** @brief 所有扇区写保护 */
#define OB_WRP_Sector_All     ((uint32_t)0x00000FFF)

#define IS_OB_WRP(SECTOR)((((SECTOR) & (uint32_t)0xFFFFF000) == 0x00000000) && ((SECTOR) != 0x00000000))
/**
  * @}
  */

/** @defgroup  Selection_Protection_Mode   保护模式选择（WRP / PCROP）
  * @{
  */
/** @brief 禁用 PCROP，nWPRi 位用于扇区 i 的写保护 */
#define OB_PcROP_Disable   ((uint8_t)0x00)
/** @brief 启用 PCROP，nWPRi 位用于扇区 i 的专有代码读/写保护 */
#define OB_PcROP_Enable    ((uint8_t)0x80)
#define IS_OB_PCROP_SELECT(PCROP) (((PCROP) == OB_PcROP_Disable) || ((PCROP) == OB_PcROP_Enable))
/**
  * @}
  */

/** @defgroup Option_Bytes_PC_ReadWrite_Protection   选项字节 PCROP 读写保护
  * @{
  */
/** @brief 扇区 0 专有代码读写保护（PCROP） */
#define OB_PCROP_Sector_0        ((uint32_t)0x00000001)
/** @brief 扇区 1 专有代码读写保护（PCROP） */
#define OB_PCROP_Sector_1        ((uint32_t)0x00000002)
/** @brief 扇区 2 专有代码读写保护（PCROP） */
#define OB_PCROP_Sector_2        ((uint32_t)0x00000004)
/** @brief 扇区 3 专有代码读写保护（PCROP） */
#define OB_PCROP_Sector_3        ((uint32_t)0x00000008)
/** @brief 扇区 4 专有代码读写保护（PCROP） */
#define OB_PCROP_Sector_4        ((uint32_t)0x00000010)
/** @brief 扇区 5 专有代码读写保护（PCROP） */
#define OB_PCROP_Sector_5        ((uint32_t)0x00000020)
/** @brief 扇区 6 专有代码读写保护（PCROP） */
#define OB_PCROP_Sector_6        ((uint32_t)0x00000040)
/** @brief 扇区 7 专有代码读写保护（PCROP） */
#define OB_PCROP_Sector_7        ((uint32_t)0x00000080)
/** @brief 扇区 8 专有代码读写保护（PCROP） */
#define OB_PCROP_Sector_8        ((uint32_t)0x00000100)
/** @brief 扇区 9 专有代码读写保护（PCROP） */
#define OB_PCROP_Sector_9        ((uint32_t)0x00000200)
/** @brief 扇区 10 专有代码读写保护（PCROP） */
#define OB_PCROP_Sector_10       ((uint32_t)0x00000400)
/** @brief 扇区 11 专有代码读写保护（PCROP） */
#define OB_PCROP_Sector_11       ((uint32_t)0x00000800)
/** @brief 扇区 12 专有代码读写保护（Bank2 PCROP） */
#define OB_PCROP_Sector_12       ((uint32_t)0x00000001)
/** @brief 扇区 13 专有代码读写保护（Bank2 PCROP） */
#define OB_PCROP_Sector_13       ((uint32_t)0x00000002)
/** @brief 扇区 14 专有代码读写保护（Bank2 PCROP） */
#define OB_PCROP_Sector_14       ((uint32_t)0x00000004)
/** @brief 扇区 15 专有代码读写保护（Bank2 PCROP） */
#define OB_PCROP_Sector_15       ((uint32_t)0x00000008)
/** @brief 扇区 16 专有代码读写保护（Bank2 PCROP） */
#define OB_PCROP_Sector_16       ((uint32_t)0x00000010)
/** @brief 扇区 17 专有代码读写保护（Bank2 PCROP） */
#define OB_PCROP_Sector_17       ((uint32_t)0x00000020)
/** @brief 扇区 18 专有代码读写保护（Bank2 PCROP） */
#define OB_PCROP_Sector_18       ((uint32_t)0x00000040)
/** @brief 扇区 19 专有代码读写保护（Bank2 PCROP） */
#define OB_PCROP_Sector_19       ((uint32_t)0x00000080)
/** @brief 扇区 20 专有代码读写保护（Bank2 PCROP） */
#define OB_PCROP_Sector_20       ((uint32_t)0x00000100)
/** @brief 扇区 21 专有代码读写保护（Bank2 PCROP） */
#define OB_PCROP_Sector_21       ((uint32_t)0x00000200)
/** @brief 扇区 22 专有代码读写保护（Bank2 PCROP） */
#define OB_PCROP_Sector_22       ((uint32_t)0x00000400)
/** @brief 扇区 23 专有代码读写保护（Bank2 PCROP） */
#define OB_PCROP_Sector_23       ((uint32_t)0x00000800)
/** @brief 所有扇区专有代码读写保护（PCROP） */
#define OB_PCROP_Sector_All      ((uint32_t)0x00000FFF)

#define IS_OB_PCROP(SECTOR)((((SECTOR) & (uint32_t)0xFFFFF000) == 0x00000000) && ((SECTOR) != 0x00000000))
/**
  * @}
  */

/** @defgroup FLASH_Option_Bytes_Read_Protection   选项字节读保护（RDP）
  * @{
  */
/** @brief 读保护等级 0（无读保护） */
#define OB_RDP_Level_0   ((uint8_t)0xAA)
/** @brief 读保护等级 1（启用读保护，可回退到等级 0 但会触发整片擦除） */
#define OB_RDP_Level_1   ((uint8_t)0x55)
/*#define OB_RDP_Level_2   ((uint8_t)0xCC)*/ /*!< 警告：一旦启用读保护等级 2，
                                                  芯片将永久锁死，无法再回退到等级 1 或 0！ */
#define IS_OB_RDP(LEVEL) (((LEVEL) == OB_RDP_Level_0)||\
                          ((LEVEL) == OB_RDP_Level_1))/*||\
                          ((LEVEL) == OB_RDP_Level_2))*/
/**
  * @}
  */

/** @defgroup FLASH_Option_Bytes_IWatchdog   选项字节独立看门狗模式
  * @{
  */
/** @brief 选择软件独立看门狗（IWDG） */
#define OB_IWDG_SW                     ((uint8_t)0x20)
/** @brief 选择硬件独立看门狗（IWDG） */
#define OB_IWDG_HW                     ((uint8_t)0x00)
#define IS_OB_IWDG_SOURCE(SOURCE) (((SOURCE) == OB_IWDG_SW) || ((SOURCE) == OB_IWDG_HW))
/**
  * @}
  */

/** @defgroup FLASH_Option_Bytes_nRST_STOP   选项字节 STOP 模式复位控制
  * @{
  */
/** @brief 进入 STOP 模式时不产生复位 */
#define OB_STOP_NoRST                  ((uint8_t)0x40)
/** @brief 进入 STOP 模式时产生复位 */
#define OB_STOP_RST                    ((uint8_t)0x00)
#define IS_OB_STOP_SOURCE(SOURCE) (((SOURCE) == OB_STOP_NoRST) || ((SOURCE) == OB_STOP_RST))
/**
  * @}
  */


/** @defgroup FLASH_Option_Bytes_nRST_STDBY   选项字节 STANDBY 模式复位控制
  * @{
  */
/** @brief 进入 STANDBY 模式时不产生复位 */
#define OB_STDBY_NoRST                 ((uint8_t)0x80)
/** @brief 进入 STANDBY 模式时产生复位 */
#define OB_STDBY_RST                   ((uint8_t)0x00)
#define IS_OB_STDBY_SOURCE(SOURCE) (((SOURCE) == OB_STDBY_NoRST) || ((SOURCE) == OB_STDBY_RST))
/**
  * @}
  */

/** @defgroup FLASH_BOR_Reset_Level   欠压复位（BOR）电压阈值等级
  * @{
  */
/** @brief BOR 等级 3：供电电压范围 2.70V ~ 3.60V */
#define OB_BOR_LEVEL3          ((uint8_t)0x00)
/** @brief BOR 等级 2：供电电压范围 2.40V ~ 2.70V */
#define OB_BOR_LEVEL2          ((uint8_t)0x04)
/** @brief BOR 等级 1：供电电压范围 2.10V ~ 2.40V */
#define OB_BOR_LEVEL1          ((uint8_t)0x08)
/** @brief 关闭 BOR：供电电压范围 1.62V ~ 2.10V */
#define OB_BOR_OFF             ((uint8_t)0x0C)
#define IS_OB_BOR(LEVEL) (((LEVEL) == OB_BOR_LEVEL1) || ((LEVEL) == OB_BOR_LEVEL2) ||\
                          ((LEVEL) == OB_BOR_LEVEL3) || ((LEVEL) == OB_BOR_OFF))
/**
  * @}
  */

/** @defgroup FLASH_Dual_Boot   双 Bank 启动控制
  * @{
  */
/** @brief 使能双 Bank 启动 */
#define OB_Dual_BootEnabled   ((uint8_t)0x10)
/** @brief 禁用双 Bank 启动，始终从用户 Flash 启动 */
#define OB_Dual_BootDisabled  ((uint8_t)0x00)
#define IS_OB_BOOT(BOOT) (((BOOT) == OB_Dual_BootEnabled) || ((BOOT) == OB_Dual_BootDisabled))
/**
  * @}
  */

/** @defgroup FLASH_Interrupts   FLASH 中断源定义
  * @{
  */
/** @brief FLASH 操作完成中断源 */
#define FLASH_IT_EOP                   ((uint32_t)0x01000000)
/** @brief FLASH 错误中断源 */
#define FLASH_IT_ERR                   ((uint32_t)0x02000000)
#define IS_FLASH_IT(IT) ((((IT) & (uint32_t)0xFCFFFFFF) == 0x00000000) && ((IT) != 0x00000000))
/**
  * @}
  */

/** @defgroup FLASH_Flags   FLASH 状态标志位定义
  * @{
  */
/** @brief FLASH 操作完成标志位 */
#define FLASH_FLAG_EOP                 ((uint32_t)0x00000001)
/** @brief FLASH 操作错误标志位 */
#define FLASH_FLAG_OPERR               ((uint32_t)0x00000002)
/** @brief FLASH 写保护错误标志位 */
#define FLASH_FLAG_WRPERR              ((uint32_t)0x00000010)
/** @brief FLASH 编程对齐错误标志位 */
#define FLASH_FLAG_PGAERR              ((uint32_t)0x00000020)
/** @brief FLASH 编程并行度错误标志位 */
#define FLASH_FLAG_PGPERR              ((uint32_t)0x00000040)
/** @brief FLASH 编程顺序错误标志位 */
#define FLASH_FLAG_PGSERR              ((uint32_t)0x00000080)
/** @brief 读保护错误标志位（PCROP） */
#define FLASH_FLAG_RDERR               ((uint32_t)0x00000100)
/** @brief FLASH 忙标志位 */
#define FLASH_FLAG_BSY                 ((uint32_t)0x00010000)
#define IS_FLASH_CLEAR_FLAG(FLAG) ((((FLAG) & (uint32_t)0xFFFFFE0C) == 0x00000000) && ((FLAG) != 0x00000000))
#define IS_FLASH_GET_FLAG(FLAG)  (((FLAG) == FLASH_FLAG_EOP)    || ((FLAG) == FLASH_FLAG_OPERR)  || \
                                  ((FLAG) == FLASH_FLAG_WRPERR) || ((FLAG) == FLASH_FLAG_PGAERR) || \
                                  ((FLAG) == FLASH_FLAG_PGPERR) || ((FLAG) == FLASH_FLAG_PGSERR) || \
                                  ((FLAG) == FLASH_FLAG_BSY)    || ((FLAG) == FLASH_FLAG_RDERR))
/**
  * @}
  */

/** @defgroup FLASH_Program_Parallelism   FLASH 编程并行度
  * @{
  */
/** @brief 按字节（8 位）编程并行度 */
#define FLASH_PSIZE_BYTE           ((uint32_t)0x00000000)
/** @brief 按半字（16 位）编程并行度 */
#define FLASH_PSIZE_HALF_WORD      ((uint32_t)0x00000100)
/** @brief 按字（32 位）编程并行度 */
#define FLASH_PSIZE_WORD           ((uint32_t)0x00000200)
/** @brief 按双字（64 位）编程并行度（需外部 Vpp） */
#define FLASH_PSIZE_DOUBLE_WORD    ((uint32_t)0x00000300)
/** @brief CR 寄存器 PSIZE 位掩码 */
#define CR_PSIZE_MASK              ((uint32_t)0xFFFFFCFF)
/**
  * @}
  */

/** @defgroup FLASH_Keys   FLASH 解锁密钥
  * @{
  */
/** @brief 读保护解除密钥 */
#define RDP_KEY                  ((uint16_t)0x00A5)
/** @brief 主 Flash 控制寄存器解锁密钥 1 */
#define FLASH_KEY1               ((uint32_t)0x45670123)
/** @brief 主 Flash 控制寄存器解锁密钥 2 */
#define FLASH_KEY2               ((uint32_t)0xCDEF89AB)
/** @brief 选项字节控制寄存器解锁密钥 1 */
#define FLASH_OPT_KEY1           ((uint32_t)0x08192A3B)
/** @brief 选项字节控制寄存器解锁密钥 2 */
#define FLASH_OPT_KEY2           ((uint32_t)0x4C5D6E7F)
/**
  * @}
  */

/**
  * @brief   ACR 寄存器字节 0（Bits[7:0]）基地址
  */
#define ACR_BYTE0_ADDRESS           ((uint32_t)0x40023C00)
/**
  * @brief   OPTCR 寄存器字节 0（Bits[7:0]）基地址
  */
#define OPTCR_BYTE0_ADDRESS         ((uint32_t)0x40023C14)
/**
  * @brief   OPTCR 寄存器字节 1（Bits[15:8]）基地址
  */
#define OPTCR_BYTE1_ADDRESS         ((uint32_t)0x40023C15)
/**
  * @brief   OPTCR 寄存器字节 2（Bits[23:16]）基地址
  */
#define OPTCR_BYTE2_ADDRESS         ((uint32_t)0x40023C16)
/**
  * @brief   OPTCR 寄存器字节 3（Bits[31:24]）基地址
  */
#define OPTCR_BYTE3_ADDRESS         ((uint32_t)0x40023C17)

/**
  * @brief   OPTCR1 寄存器字节 2（Bits[23:16]）基地址
  */
#define OPTCR1_BYTE2_ADDRESS         ((uint32_t)0x40023C1A)

/**
  * @}
  */

/* 导出宏 ----------------------------------------------------------------------*/
/* 导出函数 --------------------------------------------------------------------*/

/* FLASH 接口配置函数（等待周期、预取缓冲、ICache/DCache） ******************/
void FLASH_SetLatency(uint32_t FLASH_Latency);
void FLASH_PrefetchBufferCmd(FunctionalState NewState);
void FLASH_InstructionCacheCmd(FunctionalState NewState);
void FLASH_DataCacheCmd(FunctionalState NewState);
void FLASH_InstructionCacheReset(void);
void FLASH_DataCacheReset(void);

/* FLASH 存储器编程与擦除函数 *************************************************/
void         FLASH_Unlock(void);
void         FLASH_Lock(void);
FLASH_Status FLASH_EraseSector(uint32_t FLASH_Sector, uint8_t VoltageRange);
FLASH_Status FLASH_EraseAllSectors(uint8_t VoltageRange);
FLASH_Status FLASH_EraseAllBank1Sectors(uint8_t VoltageRange);
FLASH_Status FLASH_EraseAllBank2Sectors(uint8_t VoltageRange);
FLASH_Status FLASH_ProgramDoubleWord(uint32_t Address, uint64_t Data);
FLASH_Status FLASH_ProgramWord(uint32_t Address, uint32_t Data);
FLASH_Status FLASH_ProgramHalfWord(uint32_t Address, uint16_t Data);
FLASH_Status FLASH_ProgramByte(uint32_t Address, uint8_t Data);

/* 选项字节编程函数 ***********************************************************/
void         FLASH_OB_Unlock(void);
void         FLASH_OB_Lock(void);
void         FLASH_OB_WRPConfig(uint32_t OB_WRP, FunctionalState NewState);
void         FLASH_OB_WRP1Config(uint32_t OB_WRP, FunctionalState NewState);
void         FLASH_OB_PCROPSelectionConfig(uint8_t OB_PcROP);
void         FLASH_OB_PCROPConfig(uint32_t OB_PCROP, FunctionalState NewState);
void         FLASH_OB_PCROP1Config(uint32_t OB_PCROP, FunctionalState NewState);
void         FLASH_OB_RDPConfig(uint8_t OB_RDP);
void         FLASH_OB_UserConfig(uint8_t OB_IWDG, uint8_t OB_STOP, uint8_t OB_STDBY);
void         FLASH_OB_BORConfig(uint8_t OB_BOR);
void         FLASH_OB_BootConfig(uint8_t OB_BOOT);
FLASH_Status FLASH_OB_Launch(void);
uint8_t      FLASH_OB_GetUser(void);
uint16_t     FLASH_OB_GetWRP(void);
uint16_t     FLASH_OB_GetWRP1(void);
uint16_t     FLASH_OB_GetPCROP(void);
uint16_t     FLASH_OB_GetPCROP1(void);
FlagStatus   FLASH_OB_GetRDP(void);
uint8_t      FLASH_OB_GetBOR(void);

/* 中断与标志位管理函数 *******************************************************/
void         FLASH_ITConfig(uint32_t FLASH_IT, FunctionalState NewState);
FlagStatus   FLASH_GetFlagStatus(uint32_t FLASH_FLAG);
void         FLASH_ClearFlag(uint32_t FLASH_FLAG);
FLASH_Status FLASH_GetStatus(void);
FLASH_Status FLASH_WaitForLastOperation(void);

#ifdef __cplusplus
}
#endif

#endif /* __STM32F4xx_FLASH_H */

/**
  * @}
  */

/**
  * @}
  */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
