/**
  ******************************************************************************
  * @file    stm32f1xx_hal_flash_ex.h
  * @author  MCD Application Team
  * @brief   Flash HAL 扩展模块驱动头文件（擦除与选项字节操作）。
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2016 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file in
  * the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  ******************************************************************************
  */

/* 防止头文件递归包含 --------------------------------------------------------*/
#ifndef __STM32F1xx_HAL_FLASH_EX_H
#define __STM32F1xx_HAL_FLASH_EX_H

#ifdef __cplusplus
 extern "C" {
#endif

/* 包含文件 ------------------------------------------------------------------*/
#include "stm32f1xx_hal_def.h"

/** @addtogroup STM32F1xx_HAL_Driver
  * @{
  */

/** @addtogroup FLASHEx
  * @{
  */

/** @addtogroup FLASHEx_Private_Constants
  * @{
  */

/** @brief 芯片内置 Flash 容量寄存器地址（读取 16 位值即为 Flash 容量，单位 KB） */
#define FLASH_SIZE_DATA_REGISTER     0x1FFFF7E0U

/** @brief OBR 寄存器索引（用于构造 FLASH_FLAG_OPTVERR 标志编码） */
#define OBR_REG_INDEX                1U

/** @brief 状态寄存器 SR 错误与状态标志掩码 */
#define SR_FLAG_MASK                 ((uint32_t)(FLASH_SR_BSY | FLASH_SR_PGERR | FLASH_SR_WRPRTERR | FLASH_SR_EOP))

/**
  * @}
  */

/** @addtogroup FLASHEx_Private_Macros
  * @{
  */

/** @brief 校验 Flash 擦除类型参数是否合法 */
#define IS_FLASH_TYPEERASE(VALUE)   (((VALUE) == FLASH_TYPEERASE_PAGES) || ((VALUE) == FLASH_TYPEERASE_MASSERASE))

/** @brief 校验选项字节类型组合参数是否合法 */
#define IS_OPTIONBYTE(VALUE)        (((VALUE) <= (OPTIONBYTE_WRP | OPTIONBYTE_RDP | OPTIONBYTE_USER | OPTIONBYTE_DATA)))

/** @brief 校验写保护使能/禁用状态参数是否合法 */
#define IS_WRPSTATE(VALUE)          (((VALUE) == OB_WRPSTATE_DISABLE) || ((VALUE) == OB_WRPSTATE_ENABLE))

/** @brief 校验读保护等级参数是否合法 */
#define IS_OB_RDP_LEVEL(LEVEL)      (((LEVEL) == OB_RDP_LEVEL_0) || ((LEVEL) == OB_RDP_LEVEL_1))

/** @brief 校验用户数据选项字节地址参数是否合法 */
#define IS_OB_DATA_ADDRESS(ADDRESS) (((ADDRESS) == OB_DATA_ADDRESS_DATA0) || ((ADDRESS) == OB_DATA_ADDRESS_DATA1))

/** @brief 校验独立看门狗启动源（软件/硬件）选项字节参数是否合法 */
#define IS_OB_IWDG_SOURCE(SOURCE)   (((SOURCE) == OB_IWDG_SW) || ((SOURCE) == OB_IWDG_HW))

/** @brief 校验进入 STOP 模式是否产生复位的选项字节参数是否合法 */
#define IS_OB_STOP_SOURCE(SOURCE)   (((SOURCE) == OB_STOP_NO_RST) || ((SOURCE) == OB_STOP_RST))

/** @brief 校验进入 STANDBY 模式是否产生复位的选项字节参数是否合法 */
#define IS_OB_STDBY_SOURCE(SOURCE)  (((SOURCE) == OB_STDBY_NO_RST) || ((SOURCE) == OB_STDBY_RST))

#if defined(FLASH_BANK2_END)
/** @brief 校验 BOOT1 选项字节参数是否合法（仅双 Bank 型号支持） */
#define IS_OB_BOOT1(BOOT1)         (((BOOT1) == OB_BOOT1_RESET) || ((BOOT1) == OB_BOOT1_SET))
#endif /* FLASH_BANK2_END */

/* 小容量型号（Low Density） */
#if (defined(STM32F101x6) || defined(STM32F102x6) || defined(STM32F103x6))
#define IS_FLASH_NB_PAGES(ADDRESS,NBPAGES) (((*((uint16_t *)FLASH_SIZE_DATA_REGISTER)) == 0x20U) ? ((ADDRESS)+((NBPAGES)*FLASH_PAGE_SIZE)- 1 <= 0x08007FFFU) : \
                                           ((ADDRESS)+((NBPAGES)*FLASH_PAGE_SIZE)- 1 <= 0x08003FFFU))
#endif /* STM32F101x6 || STM32F102x6 || STM32F103x6 */

/* 中容量型号（Medium Density，如 F103C8T6 64KB = 0x40U） */
#if (defined(STM32F100xB) || defined(STM32F101xB) || defined(STM32F102xB) || defined(STM32F103xB))
#define IS_FLASH_NB_PAGES(ADDRESS,NBPAGES) (((*((uint16_t *)FLASH_SIZE_DATA_REGISTER)) == 0x80U) ? ((ADDRESS)+((NBPAGES)*FLASH_PAGE_SIZE)-1 <= 0x0801FFFFU) : \
                                           (((*((uint16_t *)FLASH_SIZE_DATA_REGISTER)) == 0x40U) ? ((ADDRESS)+((NBPAGES)*FLASH_PAGE_SIZE)-1 <= 0x0800FFFFU) : \
                                           (((*((uint16_t *)FLASH_SIZE_DATA_REGISTER)) == 0x20U) ? ((ADDRESS)+((NBPAGES)*FLASH_PAGE_SIZE)-1 <= 0x08007FFFU) : \
                                           ((ADDRESS)+((NBPAGES)*FLASH_PAGE_SIZE)-1 <= 0x08003FFFU))))
#endif /* STM32F100xB || STM32F101xB || STM32F102xB || STM32F103xB */

/* 大容量型号（High Density，如 F103VET6 512KB = 0x200U） */
#if (defined(STM32F100xE) || defined(STM32F101xE) || defined(STM32F103xE))
#define IS_FLASH_NB_PAGES(ADDRESS,NBPAGES) (((*((uint16_t *)FLASH_SIZE_DATA_REGISTER)) == 0x200U) ? ((ADDRESS)+((NBPAGES)*FLASH_PAGE_SIZE)-1 <= 0x0807FFFFU) : \
                                           (((*((uint16_t *)FLASH_SIZE_DATA_REGISTER)) == 0x180U) ? ((ADDRESS)+((NBPAGES)*FLASH_PAGE_SIZE)-1 <= 0x0805FFFFU) : \
                                           ((ADDRESS)+((NBPAGES)*FLASH_PAGE_SIZE)-1 <= 0x0803FFFFU)))
#endif /* STM32F100xE || STM32F101xE || STM32F103xE */

/* 超大容量型号（XL Density） */
#if defined(FLASH_BANK2_END)
#define IS_FLASH_NB_PAGES(ADDRESS,NBPAGES) (((*((uint16_t *)FLASH_SIZE_DATA_REGISTER)) == 0x400U) ? ((ADDRESS)+((NBPAGES)*FLASH_PAGE_SIZE)-1 <= 0x080FFFFFU) : \
                                           ((ADDRESS)+((NBPAGES)*FLASH_PAGE_SIZE)-1 <= 0x080BFFFFU))
#endif /* FLASH_BANK2_END */

/* 互联型（Connectivity Line） */
#if (defined(STM32F105xC) || defined(STM32F107xC))
#define IS_FLASH_NB_PAGES(ADDRESS,NBPAGES) (((*((uint16_t *)FLASH_SIZE_DATA_REGISTER)) == 0x100U) ? ((ADDRESS)+((NBPAGES)*FLASH_PAGE_SIZE)-1 <= 0x0803FFFFU) : \
                                           (((*((uint16_t *)FLASH_SIZE_DATA_REGISTER)) ==  0x80U) ? ((ADDRESS)+((NBPAGES)*FLASH_PAGE_SIZE)-1 <= 0x0801FFFFU) : \
                                           ((ADDRESS)+((NBPAGES)*FLASH_PAGE_SIZE)-1 <= 0x0800FFFFU)))
#endif /* STM32F105xC || STM32F107xC */

/** @brief 校验写保护页位掩码非零 */
#define IS_OB_WRP(PAGE) (((PAGE) != 0x0000000U))

#if defined(FLASH_BANK2_END)
/** @brief 校验 Flash Bank 选择参数是否合法（双 Bank 型号） */
#define IS_FLASH_BANK(BANK) (((BANK) == FLASH_BANK_1)  || \
                             ((BANK) == FLASH_BANK_2)  || \
                             ((BANK) == FLASH_BANK_BOTH))
#else
/** @brief 校验 Flash Bank 选择参数是否合法（单 Bank 型号仅支持 Bank 1） */
#define IS_FLASH_BANK(BANK) (((BANK) == FLASH_BANK_1))
#endif /* FLASH_BANK2_END */

/* 小容量型号（Low Density）编程地址范围校验 */
#if (defined(STM32F101x6) || defined(STM32F102x6) || defined(STM32F103x6))
#define IS_FLASH_PROGRAM_ADDRESS(ADDRESS)  (((ADDRESS) >= FLASH_BASE) && (((*((uint16_t *)FLASH_SIZE_DATA_REGISTER)) == 0x20U) ? \
                                            ((ADDRESS) <= FLASH_BANK1_END) :  ((ADDRESS) <= 0x08003FFFU)))

#endif /* STM32F101x6 || STM32F102x6 || STM32F103x6 */

/* 中容量型号（Medium Density）编程地址范围校验 */
#if (defined(STM32F100xB) || defined(STM32F101xB) || defined(STM32F102xB) || defined(STM32F103xB))
#define IS_FLASH_PROGRAM_ADDRESS(ADDRESS) (((ADDRESS) >= FLASH_BASE) && (((*((uint16_t *)FLASH_SIZE_DATA_REGISTER)) == 0x80U) ? \
                                           ((ADDRESS) <= FLASH_BANK1_END) :  (((*((uint16_t *)FLASH_SIZE_DATA_REGISTER)) == 0x40U) ? \
                                           ((ADDRESS) <= 0x0800FFFF) :  (((*((uint16_t *)FLASH_SIZE_DATA_REGISTER)) == 0x20U) ? \
                                           ((ADDRESS) <= 0x08007FFF) :  ((ADDRESS) <= 0x08003FFFU)))))

#endif /* STM32F100xB || STM32F101xB || STM32F102xB || STM32F103xB */

/* 大容量型号（High Density）编程地址范围校验 */
#if (defined(STM32F100xE) || defined(STM32F101xE) || defined(STM32F103xE))
#define IS_FLASH_PROGRAM_ADDRESS(ADDRESS) (((ADDRESS) >= FLASH_BASE) && (((*((uint16_t *)FLASH_SIZE_DATA_REGISTER)) == 0x200U) ? \
                                           ((ADDRESS) <= FLASH_BANK1_END) :  (((*((uint16_t *)FLASH_SIZE_DATA_REGISTER)) == 0x180U) ? \
                                           ((ADDRESS) <= 0x0805FFFFU) :  ((ADDRESS) <= 0x0803FFFFU))))

#endif /* STM32F100xE || STM32F101xE || STM32F103xE */

/* 超大容量型号（XL Density）编程地址范围校验 */
#if defined(FLASH_BANK2_END)
#define IS_FLASH_PROGRAM_ADDRESS(ADDRESS) (((ADDRESS) >= FLASH_BASE) && (((*((uint16_t *)FLASH_SIZE_DATA_REGISTER)) == 0x400U) ? \
                                           ((ADDRESS) <= FLASH_BANK2_END) :  ((ADDRESS) <= 0x080BFFFFU)))

#endif /* FLASH_BANK2_END */

/* 互联型（Connectivity Line）编程地址范围校验 */
#if (defined(STM32F105xC) || defined(STM32F107xC))
#define IS_FLASH_PROGRAM_ADDRESS(ADDRESS) (((ADDRESS) >= FLASH_BASE) && (((*((uint16_t *)FLASH_SIZE_DATA_REGISTER)) == 0x100U) ? \
                                           ((ADDRESS) <= FLASH_BANK1_END) :  (((*((uint16_t *)FLASH_SIZE_DATA_REGISTER)) == 0x80U) ? \
                                           ((ADDRESS) <= 0x0801FFFFU) :  ((ADDRESS) <= 0x0800FFFFU))))

#endif /* STM32F105xC || STM32F107xC */

/**
  * @}
  */

/* 导出类型 ------------------------------------------------------------------*/
/** @defgroup FLASHEx_Exported_Types FLASHEx 导出类型
  * @{
  */

/**
  * @brief  FLASH 擦除配置结构体定义
  */
typedef struct
{
  uint32_t TypeErase;   /*!< 擦除类型：整片擦除或按页擦除。
                             参数取值见 @ref FLASHEx_Type_Erase */

  uint32_t Banks;       /*!< 选择待擦除的 Bank（仅在整片擦除 Mass Erase 时生效）。
                             参数取值见 @ref FLASHEx_Banks */

  uint32_t PageAddress; /*!< 起始 Flash 页地址（仅在按页擦除时生效）。
                             取值范围：0x08000000 ~ FLASH_BANKx_END（x = 1 或 2，取决于型号）。
                             @note 必须按 FLASH_PAGE_SIZE 对齐（F103C8T6 为 1KB 对齐，F103VET6 为 2KB 对齐）。 */

  uint32_t NbPages;     /*!< 待擦除的连续页数。
                             取值范围：1 ~（总页数 - 起始页编号）。 */

} FLASH_EraseInitTypeDef;

/**
  * @brief  FLASH 选项字节编程配置结构体定义
  */
typedef struct
{
  uint32_t OptionType;  /*!< 待配置的选项字节类型，可为按位或组合。
                             参数取值见 @ref FLASHEx_OB_Type */

  uint32_t WRPState;    /*!< 写保护使能或禁用状态。
                             参数取值见 @ref FLASHEx_OB_WRP_State */

  uint32_t WRPPage;     /*!< 指定需要配置写保护的 Flash 页范围。
                             参数取值见 @ref FLASHEx_OB_Write_Protection */

  uint32_t Banks;       /*!< 选择执行全扇区写保护使能/禁用的 Bank。
                             参数取值见 @ref FLASHEx_Banks */

  uint8_t RDPLevel;     /*!< 设置读保护等级。
                             参数取值见 @ref FLASHEx_OB_Read_Protection
                             @warning 从 OB_RDP_LEVEL_1 降级回 LEVEL_0 会自动触发硬件整片擦除，清空全部用户程序与数据！ */

#if defined(FLASH_BANK2_END)
  uint8_t USERConfig;   /*!< 配置用户选项字节：IWDG / STOP / STDBY / BOOT1。
                             参数可为 @ref FLASHEx_OB_IWatchdog、@ref FLASHEx_OB_nRST_STOP、
                             @ref FLASHEx_OB_nRST_STDBY 与 @ref FLASHEx_OB_BOOT1 的组合 */
#else
  uint8_t USERConfig;   /*!< 配置用户选项字节：IWDG / STOP / STDBY。
                             参数可为 @ref FLASHEx_OB_IWatchdog、@ref FLASHEx_OB_nRST_STOP
                             与 @ref FLASHEx_OB_nRST_STDBY 的组合 */
#endif /* FLASH_BANK2_END */

  uint32_t DATAAddress; /*!< 待编程的数据选项字节地址（DATA0 或 DATA1）。
                             参数取值见 @ref FLASHEx_OB_Data_Address */

  uint8_t DATAData;     /*!< 待写入数据选项字节的 1 字节用户数据。
                             取值范围：0x00 ~ 0xFF */
} FLASH_OBProgramInitTypeDef;

/**
  * @}
  */

/* 导出常量 ------------------------------------------------------------------*/
/** @defgroup FLASHEx_Exported_Constants FLASHEx 导出常量
  * @{
  */

/** @defgroup FLASHEx_Constants FLASH 扩展常量
  * @{
  */

/** @defgroup FLASHEx_Page_Size Flash 页大小
  * @{
  */
#if (defined(STM32F101x6) || defined(STM32F102x6) || defined(STM32F103x6) || defined(STM32F100xB) || defined(STM32F101xB) || defined(STM32F102xB) || defined(STM32F103xB))
/** @brief 小容量/中容量型号单页大小：1 KB（0x400 字节，如 F103C8T6） */
#define FLASH_PAGE_SIZE          0x400U
#endif /* STM32F101x6 || STM32F102x6 || STM32F103x6 */
       /* STM32F100xB || STM32F101xB || STM32F102xB || STM32F103xB */

#if (defined(STM32F100xE) || defined(STM32F101xE) || defined(STM32F103xE) || defined(STM32F101xG) || defined(STM32F103xG) || defined(STM32F105xC) || defined(STM32F107xC))
/** @brief 大容量/超大容量/互联型单页大小：2 KB（0x800 字节，如 F103VET6） */
#define FLASH_PAGE_SIZE          0x800U
#endif /* STM32F100xE || STM32F101xE || STM32F103xE */
       /* STM32F101xG || STM32F103xG */
       /* STM32F105xC || STM32F107xC */

/**
  * @}
  */

/** @defgroup FLASHEx_Type_Erase 擦除类型
  * @{
  */
/** @brief 仅擦除指定页 */
#define FLASH_TYPEERASE_PAGES     0x00U

/** @brief 触发 Flash 整片擦除（会清空整个 Bank，慎用！） */
#define FLASH_TYPEERASE_MASSERASE 0x02U

/**
  * @}
  */

/** @defgroup FLASHEx_Banks Flash 存储体（Bank）
  * @{
  */
#if defined(FLASH_BANK2_END)
/** @brief Flash Bank 1 */
#define FLASH_BANK_1     1U

/** @brief Flash Bank 2 */
#define FLASH_BANK_2     2U

/** @brief 同时选中 Bank 1 与 Bank 2 */
#define FLASH_BANK_BOTH  ((uint32_t)FLASH_BANK_1 | FLASH_BANK_2)

#else
/** @brief Flash Bank 1（单 Bank 型号唯一可用存储体） */
#define FLASH_BANK_1     1U
#endif
/**
  * @}
  */

/**
  * @}
  */

/** @defgroup FLASHEx_OptionByte_Constants 选项字节常量
  * @{
  */

/** @defgroup FLASHEx_OB_Type 选项字节类型
  * @{
  */
/** @brief 写保护（WRP）选项字节配置 */
#define OPTIONBYTE_WRP            0x01U

/** @brief 读保护（RDP）选项字节配置 */
#define OPTIONBYTE_RDP            0x02U

/** @brief 用户（USER）选项字节配置（IWDG/STOP/STDBY/BOOT1） */
#define OPTIONBYTE_USER           0x04U

/** @brief 用户数据（DATA0/DATA1）选项字节配置 */
#define OPTIONBYTE_DATA           0x08U

/**
  * @}
  */

/** @defgroup FLASHEx_OB_WRP_State 选项字节写保护状态
  * @{
  */
/** @brief 禁用目标页写保护 */
#define OB_WRPSTATE_DISABLE       0x00U

/** @brief 使能目标页写保护 */
#define OB_WRPSTATE_ENABLE        0x01U

/**
  * @}
  */

/** @defgroup FLASHEx_OB_Write_Protection 选项字节写保护页分组
  * @{
  */
/* STM32 小容量与中容量型号（每 4 页 = 4KB 为一组保护位） */
#if  defined(STM32F101x6) || defined(STM32F102x6) || defined(STM32F103x6) \
  || defined(STM32F100xB) || defined(STM32F101xB) || defined(STM32F102xB) \
  || defined(STM32F103xB)
/** @brief 写保护：第 0 至 3 页 */
#define OB_WRP_PAGES0TO3               0x00000001U
/** @brief 写保护：第 4 至 7 页 */
#define OB_WRP_PAGES4TO7               0x00000002U
/** @brief 写保护：第 8 至 11 页 */
#define OB_WRP_PAGES8TO11              0x00000004U
/** @brief 写保护：第 12 至 15 页 */
#define OB_WRP_PAGES12TO15             0x00000008U
/** @brief 写保护：第 16 至 19 页 */
#define OB_WRP_PAGES16TO19             0x00000010U
/** @brief 写保护：第 20 至 23 页 */
#define OB_WRP_PAGES20TO23             0x00000020U
/** @brief 写保护：第 24 至 27 页 */
#define OB_WRP_PAGES24TO27             0x00000040U
/** @brief 写保护：第 28 至 31 页 */
#define OB_WRP_PAGES28TO31             0x00000080U
#endif /* STM32F101x6 || STM32F102x6 || STM32F103x6 */
       /* STM32F100xB || STM32F101xB || STM32F102xB || STM32F103xB */

/* STM32 中容量型号附加页组 */
#if  defined(STM32F100xB) || defined(STM32F101xB) || defined(STM32F102xB) || defined(STM32F103xB)
/** @brief 写保护：第 32 至 35 页 */
#define OB_WRP_PAGES32TO35             0x00000100U
/** @brief 写保护：第 36 至 39 页 */
#define OB_WRP_PAGES36TO39             0x00000200U
/** @brief 写保护：第 40 至 43 页 */
#define OB_WRP_PAGES40TO43             0x00000400U
/** @brief 写保护：第 44 至 47 页 */
#define OB_WRP_PAGES44TO47             0x00000800U
/** @brief 写保护：第 48 至 51 页 */
#define OB_WRP_PAGES48TO51             0x00001000U
/** @brief 写保护：第 52 至 55 页 */
#define OB_WRP_PAGES52TO55             0x00002000U
/** @brief 写保护：第 56 至 59 页 */
#define OB_WRP_PAGES56TO59             0x00004000U
/** @brief 写保护：第 60 至 63 页 */
#define OB_WRP_PAGES60TO63             0x00008000U
/** @brief 写保护：第 64 至 67 页 */
#define OB_WRP_PAGES64TO67             0x00010000U
/** @brief 写保护：第 68 至 71 页 */
#define OB_WRP_PAGES68TO71             0x00020000U
/** @brief 写保护：第 72 至 75 页 */
#define OB_WRP_PAGES72TO75             0x00040000U
/** @brief 写保护：第 76 至 79 页 */
#define OB_WRP_PAGES76TO79             0x00080000U
/** @brief 写保护：第 80 至 83 页 */
#define OB_WRP_PAGES80TO83             0x00100000U
/** @brief 写保护：第 84 至 87 页 */
#define OB_WRP_PAGES84TO87             0x00200000U
/** @brief 写保护：第 88 至 91 页 */
#define OB_WRP_PAGES88TO91             0x00400000U
/** @brief 写保护：第 92 至 95 页 */
#define OB_WRP_PAGES92TO95             0x00800000U
/** @brief 写保护：第 96 至 99 页 */
#define OB_WRP_PAGES96TO99             0x01000000U
/** @brief 写保护：第 100 至 103 页 */
#define OB_WRP_PAGES100TO103           0x02000000U
/** @brief 写保护：第 104 至 107 页 */
#define OB_WRP_PAGES104TO107           0x04000000U
/** @brief 写保护：第 108 至 111 页 */
#define OB_WRP_PAGES108TO111           0x08000000U
/** @brief 写保护：第 112 至 115 页 */
#define OB_WRP_PAGES112TO115           0x10000000U
/** @brief 写保护：第 116 至 119 页 */
#define OB_WRP_PAGES116TO119           0x20000000U
/** @brief 写保护：第 120 至 123 页 */
#define OB_WRP_PAGES120TO123           0x40000000U
/** @brief 写保护：第 124 至 127 页 */
#define OB_WRP_PAGES124TO127           0x80000000U
#endif /* STM32F100xB || STM32F101xB || STM32F102xB || STM32F103xB */


/* STM32 大容量、超大容量及互联型（每 2 页 = 4KB 为一组保护位，最高位覆盖剩余全部页） */
#if  defined(STM32F100xE) || defined(STM32F101xE) || defined(STM32F103xE) \
  || defined(STM32F101xG) || defined(STM32F103xG) \
  || defined(STM32F105xC) || defined(STM32F107xC)
/** @brief 写保护：第 0 至 1 页 */
#define OB_WRP_PAGES0TO1               0x00000001U
/** @brief 写保护：第 2 至 3 页 */
#define OB_WRP_PAGES2TO3               0x00000002U
/** @brief 写保护：第 4 至 5 页 */
#define OB_WRP_PAGES4TO5               0x00000004U
/** @brief 写保护：第 6 至 7 页 */
#define OB_WRP_PAGES6TO7               0x00000008U
/** @brief 写保护：第 8 至 9 页 */
#define OB_WRP_PAGES8TO9               0x00000010U
/** @brief 写保护：第 10 至 11 页 */
#define OB_WRP_PAGES10TO11             0x00000020U
/** @brief 写保护：第 12 至 13 页 */
#define OB_WRP_PAGES12TO13             0x00000040U
/** @brief 写保护：第 14 至 15 页 */
#define OB_WRP_PAGES14TO15             0x00000080U
/** @brief 写保护：第 16 至 17 页 */
#define OB_WRP_PAGES16TO17             0x00000100U
/** @brief 写保护：第 18 至 19 页 */
#define OB_WRP_PAGES18TO19             0x00000200U
/** @brief 写保护：第 20 至 21 页 */
#define OB_WRP_PAGES20TO21             0x00000400U
/** @brief 写保护：第 22 至 23 页 */
#define OB_WRP_PAGES22TO23             0x00000800U
/** @brief 写保护：第 24 至 25 页 */
#define OB_WRP_PAGES24TO25             0x00001000U
/** @brief 写保护：第 26 至 27 页 */
#define OB_WRP_PAGES26TO27             0x00002000U
/** @brief 写保护：第 28 至 29 页 */
#define OB_WRP_PAGES28TO29             0x00004000U
/** @brief 写保护：第 30 至 31 页 */
#define OB_WRP_PAGES30TO31             0x00008000U
/** @brief 写保护：第 32 至 33 页 */
#define OB_WRP_PAGES32TO33             0x00010000U
/** @brief 写保护：第 34 至 35 页 */
#define OB_WRP_PAGES34TO35             0x00020000U
/** @brief 写保护：第 36 至 37 页 */
#define OB_WRP_PAGES36TO37             0x00040000U
/** @brief 写保护：第 38 至 39 页 */
#define OB_WRP_PAGES38TO39             0x00080000U
/** @brief 写保护：第 40 至 41 页 */
#define OB_WRP_PAGES40TO41             0x00100000U
/** @brief 写保护：第 42 至 43 页 */
#define OB_WRP_PAGES42TO43             0x00200000U
/** @brief 写保护：第 44 至 45 页 */
#define OB_WRP_PAGES44TO45             0x00400000U
/** @brief 写保护：第 46 至 47 页 */
#define OB_WRP_PAGES46TO47             0x00800000U
/** @brief 写保护：第 48 至 49 页 */
#define OB_WRP_PAGES48TO49             0x01000000U
/** @brief 写保护：第 50 至 51 页 */
#define OB_WRP_PAGES50TO51             0x02000000U
/** @brief 写保护：第 52 至 53 页 */
#define OB_WRP_PAGES52TO53             0x04000000U
/** @brief 写保护：第 54 至 55 页 */
#define OB_WRP_PAGES54TO55             0x08000000U
/** @brief 写保护：第 56 至 57 页 */
#define OB_WRP_PAGES56TO57             0x10000000U
/** @brief 写保护：第 58 至 59 页 */
#define OB_WRP_PAGES58TO59             0x20000000U
/** @brief 写保护：第 60 至 61 页 */
#define OB_WRP_PAGES60TO61             0x40000000U
/** @brief 写保护：第 62 至 127 页（256KB 型号） */
#define OB_WRP_PAGES62TO127            0x80000000U
/** @brief 写保护：第 62 至 255 页（512KB 大容量型号） */
#define OB_WRP_PAGES62TO255            0x80000000U
/** @brief 写保护：第 62 至 511 页（1MB 超大容量型号） */
#define OB_WRP_PAGES62TO511            0x80000000U
#endif /* STM32F100xE || STM32F101xE || STM32F103xE */
       /* STM32F101xG || STM32F103xG */
       /* STM32F105xC || STM32F107xC */

/** @brief 写保护：全部 Flash 页 */
#define OB_WRP_ALLPAGES                0xFFFFFFFFU

/* 小容量型号（Low Density）写保护寄存器字节掩码 */
#if  defined(STM32F101x6) || defined(STM32F102x6) || defined(STM32F103x6)
#define OB_WRP_PAGES0TO31MASK          0x000000FFU
#endif /* STM32F101x6 || STM32F102x6 || STM32F103x6 */

/* 中容量型号（Medium Density）写保护寄存器字节掩码 */
#if  defined(STM32F100xB) || defined(STM32F101xB) || defined(STM32F102xB) || defined(STM32F103xB)
#define OB_WRP_PAGES0TO31MASK          0x000000FFU
#define OB_WRP_PAGES32TO63MASK         0x0000FF00U
#define OB_WRP_PAGES64TO95MASK         0x00FF0000U
#define OB_WRP_PAGES96TO127MASK        0xFF000000U
#endif /* STM32F100xB || STM32F101xB || STM32F102xB || STM32F103xB */

/* 大容量型号（High Density）写保护寄存器字节掩码 */
#if  defined(STM32F100xE) || defined(STM32F101xE) || defined(STM32F103xE)
#define OB_WRP_PAGES0TO15MASK          0x000000FFU
#define OB_WRP_PAGES16TO31MASK         0x0000FF00U
#define OB_WRP_PAGES32TO47MASK         0x00FF0000U
#define OB_WRP_PAGES48TO255MASK        0xFF000000U
#endif /* STM32F100xE || STM32F101xE || STM32F103xE */

/* 超大容量型号（XL Density）写保护寄存器字节掩码 */
#if  defined(STM32F101xG) || defined(STM32F103xG)
#define OB_WRP_PAGES0TO15MASK          0x000000FFU
#define OB_WRP_PAGES16TO31MASK         0x0000FF00U
#define OB_WRP_PAGES32TO47MASK         0x00FF0000U
#define OB_WRP_PAGES48TO511MASK        0xFF000000U
#endif /* STM32F101xG || STM32F103xG */

/* 互联型（Connectivity line）写保护寄存器字节掩码 */
#if defined(STM32F105xC) || defined(STM32F107xC)
#define OB_WRP_PAGES0TO15MASK          0x000000FFU
#define OB_WRP_PAGES16TO31MASK         0x0000FF00U
#define OB_WRP_PAGES32TO47MASK         0x00FF0000U
#define OB_WRP_PAGES48TO127MASK        0xFF000000U
#endif /* STM32F105xC || STM32F107xC */

/**
  * @}
  */

/** @defgroup FLASHEx_OB_Read_Protection 选项字节读保护等级
  * @{
  */
/** @brief 读保护等级 0：无保护（默认值，允许调试器读取 Flash） */
#define OB_RDP_LEVEL_0            ((uint8_t)0xA5)

/** @brief 读保护等级 1：开启读保护（禁止调试器读出 Flash；降级回 LEVEL_0 将自动整片擦除芯片） */
#define OB_RDP_LEVEL_1            ((uint8_t)0x00)
/**
  * @}
  */

/** @defgroup FLASHEx_OB_IWatchdog 选项字节独立看门狗启动源
  * @{
  */
/** @brief 选择软件启动独立看门狗（IWDG 由用户代码主动开启） */
#define OB_IWDG_SW                ((uint16_t)0x0001)

/** @brief 选择硬件启动独立看门狗（上电复位即自动运行，无法由软件停止） */
#define OB_IWDG_HW                ((uint16_t)0x0000)
/**
  * @}
  */

/** @defgroup FLASHEx_OB_nRST_STOP 选项字节 STOP 模式复位控制
  * @{
  */
/** @brief 进入 STOP 模式时不产生系统复位 */
#define OB_STOP_NO_RST            ((uint16_t)0x0002)

/** @brief 进入 STOP 模式时产生系统复位 */
#define OB_STOP_RST               ((uint16_t)0x0000)
/**
  * @}
  */

/** @defgroup FLASHEx_OB_nRST_STDBY 选项字节 STANDBY 模式复位控制
  * @{
  */
/** @brief 进入 STANDBY 待机模式时不产生系统复位 */
#define OB_STDBY_NO_RST           ((uint16_t)0x0004)

/** @brief 进入 STANDBY 待机模式时产生系统复位 */
#define OB_STDBY_RST              ((uint16_t)0x0000)
/**
  * @}
  */

#if defined(FLASH_BANK2_END)
/** @defgroup FLASHEx_OB_BOOT1 选项字节 BOOT1 启动 Bank 选择
  * @{
  */
/** @brief BOOT1 复位（从 Bank 2 启动或按硬件引脚决定） */
#define OB_BOOT1_RESET            ((uint16_t)0x0000)

/** @brief BOOT1 置位（从 Bank 1 启动） */
#define OB_BOOT1_SET              ((uint16_t)0x0008)
/**
  * @}
  */
#endif /* FLASH_BANK2_END */

/** @defgroup FLASHEx_OB_Data_Address 选项字节用户数据地址
  * @{
  */
/** @brief 选项字节用户数据 DATA0 地址 */
#define OB_DATA_ADDRESS_DATA0     0x1FFFF804U

/** @brief 选项字节用户数据 DATA1 地址 */
#define OB_DATA_ADDRESS_DATA1     0x1FFFF806U
/**
  * @}
  */

/**
  * @}
  */

/** @addtogroup FLASHEx_Constants
  * @{
  */

/** @defgroup FLASH_Flag_definition Flash 标志位定义
  * @brief Flash 状态与错误标志位定义
  * @{
  */
#if defined(FLASH_BANK2_END)
 /** @brief FLASH Bank1 忙标志 */
 #define FLASH_FLAG_BSY             FLASH_FLAG_BSY_BANK1
 /** @brief FLASH Bank1 编程错误标志 */
 #define FLASH_FLAG_PGERR           FLASH_FLAG_PGERR_BANK1
 /** @brief FLASH Bank1 写保护错误标志 */
 #define FLASH_FLAG_WRPERR          FLASH_FLAG_WRPERR_BANK1
 /** @brief FLASH Bank1 操作结束标志 */
 #define FLASH_FLAG_EOP             FLASH_FLAG_EOP_BANK1

 /** @brief FLASH Bank1 忙标志 */
 #define FLASH_FLAG_BSY_BANK1       FLASH_SR_BSY
 /** @brief FLASH Bank1 编程错误标志 */
 #define FLASH_FLAG_PGERR_BANK1     FLASH_SR_PGERR
 /** @brief FLASH Bank1 写保护错误标志 */
 #define FLASH_FLAG_WRPERR_BANK1    FLASH_SR_WRPRTERR
 /** @brief FLASH Bank1 操作结束标志 */
 #define FLASH_FLAG_EOP_BANK1       FLASH_SR_EOP

 /** @brief FLASH Bank2 忙标志 */
 #define FLASH_FLAG_BSY_BANK2       (FLASH_SR2_BSY << 16U)
 /** @brief FLASH Bank2 编程错误标志 */
 #define FLASH_FLAG_PGERR_BANK2     (FLASH_SR2_PGERR << 16U)
 /** @brief FLASH Bank2 写保护错误标志 */
 #define FLASH_FLAG_WRPERR_BANK2    (FLASH_SR2_WRPRTERR << 16U)
 /** @brief FLASH Bank2 操作结束标志 */
 #define FLASH_FLAG_EOP_BANK2       (FLASH_SR2_EOP << 16U)

#else

 /** @brief FLASH 忙标志（操作进行中为置位） */
 #define FLASH_FLAG_BSY             FLASH_SR_BSY
 /** @brief FLASH 编程错误标志 */
 #define FLASH_FLAG_PGERR           FLASH_SR_PGERR
 /** @brief FLASH 写保护错误标志 */
 #define FLASH_FLAG_WRPERR          FLASH_SR_WRPRTERR
 /** @brief FLASH 操作结束标志 */
 #define FLASH_FLAG_EOP             FLASH_SR_EOP

#endif
 /** @brief 选项字节校验错误标志（选项字节与其反码不一致） */
 #define FLASH_FLAG_OPTVERR         ((OBR_REG_INDEX << 8U | FLASH_OBR_OPTERR))
/**
  * @}
  */

/** @defgroup FLASH_Interrupt_definition Flash 中断源定义
  * @brief FLASH 中断使能位定义
  * @{
  */
#if defined(FLASH_BANK2_END)
 /** @brief FLASH Bank1 操作结束中断源 */
 #define FLASH_IT_EOP               FLASH_IT_EOP_BANK1
 /** @brief FLASH Bank1 错误中断源 */
 #define FLASH_IT_ERR               FLASH_IT_ERR_BANK1

 /** @brief FLASH Bank1 操作结束中断源 */
 #define FLASH_IT_EOP_BANK1         FLASH_CR_EOPIE
 /** @brief FLASH Bank1 错误中断源 */
 #define FLASH_IT_ERR_BANK1         FLASH_CR_ERRIE

 /** @brief FLASH Bank2 操作结束中断源 */
 #define FLASH_IT_EOP_BANK2         (FLASH_CR2_EOPIE << 16U)
 /** @brief FLASH Bank2 错误中断源 */
 #define FLASH_IT_ERR_BANK2         (FLASH_CR2_ERRIE << 16U)

#else

 /** @brief FLASH 操作结束中断源 */
 #define FLASH_IT_EOP               FLASH_CR_EOPIE
 /** @brief FLASH 错误中断源 */
 #define FLASH_IT_ERR               FLASH_CR_ERRIE

#endif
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
/** @defgroup FLASHEx_Exported_Macros FLASHEx 导出宏
  * @{
  */

/** @defgroup FLASH_Interrupt Flash 中断与标志控制宏
 *  @brief 用于操作 FLASH 中断和状态标志的宏
 * @{
 */

#if defined(FLASH_BANK2_END)
/**
  * @brief  使能指定的 FLASH 中断。
  * @param  __INTERRUPT__ FLASH 中断源，可为以下值的按位或组合：
  *     @arg @ref FLASH_IT_EOP_BANK1 Bank1 操作结束中断
  *     @arg @ref FLASH_IT_ERR_BANK1 Bank1 错误中断
  *     @arg @ref FLASH_IT_EOP_BANK2 Bank2 操作结束中断
  *     @arg @ref FLASH_IT_ERR_BANK2 Bank2 错误中断
  * @retval 无
  */
#define __HAL_FLASH_ENABLE_IT(__INTERRUPT__)  do { \
                          /* 使能 Bank1 中断 */ \
                          SET_BIT(FLASH->CR, ((__INTERRUPT__) & 0x0000FFFFU)); \
                          /* 使能 Bank2 中断 */ \
                          SET_BIT(FLASH->CR2, ((__INTERRUPT__) >> 16U)); \
                    } while(0U)

/**
  * @brief  禁用指定的 FLASH 中断。
  * @param  __INTERRUPT__ FLASH 中断源，可为以下值的按位或组合：
  *     @arg @ref FLASH_IT_EOP_BANK1 Bank1 操作结束中断
  *     @arg @ref FLASH_IT_ERR_BANK1 Bank1 错误中断
  *     @arg @ref FLASH_IT_EOP_BANK2 Bank2 操作结束中断
  *     @arg @ref FLASH_IT_ERR_BANK2 Bank2 错误中断
  * @retval 无
  */
#define __HAL_FLASH_DISABLE_IT(__INTERRUPT__)  do { \
                          /* 禁用 Bank1 中断 */ \
                          CLEAR_BIT(FLASH->CR, ((__INTERRUPT__) & 0x0000FFFFU)); \
                          /* 禁用 Bank2 中断 */ \
                          CLEAR_BIT(FLASH->CR2, ((__INTERRUPT__) >> 16U)); \
                    } while(0U)

/**
  * @brief  获取指定的 FLASH 标志位状态。
  * @param  __FLAG__ 指定待检查的 FLASH 标志位，可为以下值之一：
  *            @arg @ref FLASH_FLAG_EOP_BANK1    Bank1 操作结束标志
  *            @arg @ref FLASH_FLAG_WRPERR_BANK1 Bank1 写保护错误标志
  *            @arg @ref FLASH_FLAG_PGERR_BANK1  Bank1 编程错误标志
  *            @arg @ref FLASH_FLAG_BSY_BANK1    Bank1 忙标志
  *            @arg @ref FLASH_FLAG_EOP_BANK2    Bank2 操作结束标志
  *            @arg @ref FLASH_FLAG_WRPERR_BANK2 Bank2 写保护错误标志
  *            @arg @ref FLASH_FLAG_PGERR_BANK2  Bank2 编程错误标志
  *            @arg @ref FLASH_FLAG_BSY_BANK2    Bank2 忙标志
  *            @arg @ref FLASH_FLAG_OPTVERR      加载的选项字节与其反码不匹配
  * @retval __FLAG__ 的当前状态（非零为 SET，零为 RESET）。
  */
#define __HAL_FLASH_GET_FLAG(__FLAG__) (((__FLAG__) == FLASH_FLAG_OPTVERR) ? \
                                            (FLASH->OBR & FLASH_OBR_OPTERR) : \
                                        ((((__FLAG__) & SR_FLAG_MASK) != RESET)? \
                                            (FLASH->SR & ((__FLAG__) & SR_FLAG_MASK)) : \
                                            (FLASH->SR2 & ((__FLAG__) >> 16U))))

/**
  * @brief  清除指定的 FLASH 标志位。
  * @param  __FLAG__ 指定待清除的 FLASH 标志位，可为以下值的组合：
  *            @arg @ref FLASH_FLAG_EOP_BANK1    Bank1 操作结束标志
  *            @arg @ref FLASH_FLAG_WRPERR_BANK1 Bank1 写保护错误标志
  *            @arg @ref FLASH_FLAG_PGERR_BANK1  Bank1 编程错误标志
  *            @arg @ref FLASH_FLAG_BSY_BANK1    Bank1 忙标志
  *            @arg @ref FLASH_FLAG_EOP_BANK2    Bank2 操作结束标志
  *            @arg @ref FLASH_FLAG_WRPERR_BANK2 Bank2 写保护错误标志
  *            @arg @ref FLASH_FLAG_PGERR_BANK2  Bank2 编程错误标志
  *            @arg @ref FLASH_FLAG_BSY_BANK2    Bank2 忙标志
  *            @arg @ref FLASH_FLAG_OPTVERR      加载的选项字节与其反码不匹配
  * @retval 无
  */
#define __HAL_FLASH_CLEAR_FLAG(__FLAG__)  do { \
                          /* 清除选项字节校验错误标志 */ \
                          if ((__FLAG__) == FLASH_FLAG_OPTVERR) \
                          { \
                            CLEAR_BIT(FLASH->OBR, FLASH_OBR_OPTERR); \
                          } \
                          else { \
                          /* 清除 Bank1 标志位 */ \
                          if (((__FLAG__) & SR_FLAG_MASK) != RESET) \
                          { \
                            FLASH->SR  = ((__FLAG__) & SR_FLAG_MASK); \
                          } \
                          /* 清除 Bank2 标志位 */ \
                          if (((__FLAG__) >> 16U) != RESET) \
                          { \
                            FLASH->SR2 = ((__FLAG__) >> 16U); \
                          } \
                          } \
                    } while(0U)
#else
/**
  * @brief  使能指定的 FLASH 中断。
  * @param  __INTERRUPT__ FLASH 中断源，可为以下值的按位或组合：
  *     @arg @ref FLASH_IT_EOP 操作结束中断
  *     @arg @ref FLASH_IT_ERR 错误中断
  * @retval 无
  */
#define __HAL_FLASH_ENABLE_IT(__INTERRUPT__)  (FLASH->CR |= (__INTERRUPT__))

/**
  * @brief  禁用指定的 FLASH 中断。
  * @param  __INTERRUPT__ FLASH 中断源，可为以下值的按位或组合：
  *     @arg @ref FLASH_IT_EOP 操作结束中断
  *     @arg @ref FLASH_IT_ERR 错误中断
  * @retval 无
  */
#define __HAL_FLASH_DISABLE_IT(__INTERRUPT__)   (FLASH->CR &= ~(__INTERRUPT__))

/**
  * @brief  获取指定的 FLASH 标志位状态。
  * @param  __FLAG__ 指定待检查的 FLASH 标志位，可为以下值之一：
  *            @arg @ref FLASH_FLAG_EOP      操作结束标志
  *            @arg @ref FLASH_FLAG_WRPERR   写保护错误标志
  *            @arg @ref FLASH_FLAG_PGERR    编程错误标志
  *            @arg @ref FLASH_FLAG_BSY      忙标志
  *            @arg @ref FLASH_FLAG_OPTVERR  加载的选项字节与其反码不匹配
  * @retval __FLAG__ 的当前状态（非零为 SET，零为 RESET）。
  */
#define __HAL_FLASH_GET_FLAG(__FLAG__)  (((__FLAG__) == FLASH_FLAG_OPTVERR) ? \
                                            (FLASH->OBR & FLASH_OBR_OPTERR) : \
                                            (FLASH->SR & (__FLAG__)))
/**
  * @brief  清除指定的 FLASH 标志位。
  * @param  __FLAG__ 指定待清除的 FLASH 标志位，可为以下值的组合：
  *            @arg @ref FLASH_FLAG_EOP      操作结束标志
  *            @arg @ref FLASH_FLAG_WRPERR   写保护错误标志
  *            @arg @ref FLASH_FLAG_PGERR    编程错误标志
  *            @arg @ref FLASH_FLAG_OPTVERR  加载的选项字节与其反码不匹配
  * @retval 无
  */
#define __HAL_FLASH_CLEAR_FLAG(__FLAG__)   do { \
                          /* 清除选项字节校验错误标志 */ \
                          if ((__FLAG__) == FLASH_FLAG_OPTVERR) \
                          { \
                            CLEAR_BIT(FLASH->OBR, FLASH_OBR_OPTERR); \
                          } \
                          else { \
                            /* 清除 Bank1 标志位 */ \
                            FLASH->SR  = (__FLAG__); \
                          } \
                    } while(0U)

#endif

/**
  * @}
  */

/**
  * @}
  */

/* 导出函数 ------------------------------------------------------------------*/
/** @addtogroup FLASHEx_Exported_Functions
  * @{
  */

/** @addtogroup FLASHEx_Exported_Functions_Group1
  * @{
  */
/* IO 操作函数 ****************************************************************/
/**
  * @brief  阻塞式执行 Flash 整片擦除或按页擦除
  * @param[in]  pEraseInit: 擦除配置结构体指针
  * @param[out] PageError: 返回发生错误的页地址（全部成功时写入 0xFFFFFFFF；按页擦除时不可传 NULL）
  * @note   调用前必须先执行 HAL_FLASH_Unlock()，完成后务必执行 HAL_FLASH_Lock() 上锁。
  * @retval HAL 状态
  */
HAL_StatusTypeDef  HAL_FLASHEx_Erase(FLASH_EraseInitTypeDef *pEraseInit, uint32_t *PageError);

/**
  * @brief  以中断非阻塞方式执行 Flash 整片擦除或按页擦除
  * @param[in]  pEraseInit: 擦除配置结构体指针
  * @note   擦除完成后通过 HAL_FLASH_EndOfOperationCallback(0xFFFFFFFF) 通知用户。
  * @retval HAL 状态
  */
HAL_StatusTypeDef  HAL_FLASHEx_Erase_IT(FLASH_EraseInitTypeDef *pEraseInit);

/**
  * @}
  */

/** @addtogroup FLASHEx_Exported_Functions_Group2
  * @{
  */
/* 外设控制函数 ***************************************************************/
/**
  * @brief  擦除全部选项字节（自动保留当前读保护 RDP 等级）
  * @note   调用前须先执行 HAL_FLASH_Unlock() 与 HAL_FLASH_OB_Unlock()；
  *         完成后须调用 HAL_FLASH_OB_Launch() 复位使新配置生效。
  * @retval HAL 状态
  */
HAL_StatusTypeDef  HAL_FLASHEx_OBErase(void);

/**
  * @brief  按配置结构体编程 Flash 选项字节（WRP/RDP/USER/DATA）
  * @param  pOBInit: 选项字节配置结构体指针
  * @warning 谨慎修改 RDP 与 IWDG_HW；配置结束后必须调用 HAL_FLASH_OB_Launch() 复位生效。
  * @retval HAL 状态
  */
HAL_StatusTypeDef  HAL_FLASHEx_OBProgram(FLASH_OBProgramInitTypeDef *pOBInit);

/**
  * @brief  读取当前 Flash 选项字节配置（WRP、RDP 与 USER）
  * @param  pOBInit: 用于接收读取结果的结构体指针
  * @retval 无
  */
void               HAL_FLASHEx_OBGetConfig(FLASH_OBProgramInitTypeDef *pOBInit);

/**
  * @brief  读取选项字节中的用户数据（DATA0 或 DATA1）
  * @param  DATAAdress: 取值为 OB_DATA_ADDRESS_DATA0 或 OB_DATA_ADDRESS_DATA1
  * @retval 对应的 8 位用户数据值
  */
uint32_t           HAL_FLASHEx_OBGetUserData(uint32_t DATAAdress);
/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */
#ifdef __cplusplus
}
#endif

#endif /* __STM32F1xx_HAL_FLASH_EX_H */
