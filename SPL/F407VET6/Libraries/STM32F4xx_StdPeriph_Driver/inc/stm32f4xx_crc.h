/**
  ******************************************************************************
  * @file    stm32f4xx_crc.h
  * @author  MCD Application Team
  * @version V1.8.0
  * @date    04-November-2016
  * @brief   本文件包含硬件 CRC 计算单元固件库的所有函数原型。
  *          STM32F407 硬件 CRC 固定使用生成多项式 0x04C11DB7、32 位字输入、
  *          MSB-first（标准 CRC-32/MPEG-2，初值 0xFFFFFFFF，无输入/输出反转与异或输出）。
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
#ifndef __STM32F4xx_CRC_H
#define __STM32F4xx_CRC_H

#ifdef __cplusplus
 extern "C" {
#endif

/* 头文件包含 ----------------------------------------------------------------*/
#include "stm32f4xx.h"

/** @addtogroup STM32F4xx_StdPeriph_Driver STM32F4xx 标准外设驱动
  * @{
  */

/** @addtogroup CRC CRC 循环冗余校验单元
  * @{
  */

/* 导出类型 ------------------------------------------------------------------*/
/* 导出常量 ------------------------------------------------------------------*/

/** @defgroup CRC_Exported_Constants CRC 导出常量
  * @{
  */

/**
  * @}
  */

/* 导出宏 --------------------------------------------------------------------*/
/* 导出函数 ------------------------------------------------------------------*/

/**
  * @brief  复位 CRC 数据寄存器（CRC_DR），将其恢复为初始值 0xFFFFFFFF
  * @note   开始新一轮校验前必须调用本函数；该操作不会影响独立寄存器 CRC_IDR。
  * @retval None
  */
void CRC_ResetDR(void);

/**
  * @brief  计算单个 32 位字的 CRC 值
  * @param  Data: 待计算的 32 位数据字（MSB-first 参与运算）
  * @note   固定多项式为 0x04C11DB7（CRC-32/MPEG-2），结果会累积到 CRC_DR 中。
  * @retval uint32_t: 当前累积的 32 位 CRC 计算结果
  */
uint32_t CRC_CalcCRC(uint32_t Data);

/**
  * @brief  连续计算指定缓冲区内多个 32 位字的 CRC 值
  * @param  pBuffer: 指向 32 位数据缓冲区的指针
  * @param  BufferLength: 缓冲区包含的 32 位字（uint32_t）数量
  * @retval uint32_t: 计算完成后 CRC_DR 中的 32 位 CRC 结果
  */
uint32_t CRC_CalcBlockCRC(uint32_t pBuffer[], uint32_t BufferLength);

/**
  * @brief  读取当前 CRC_DR 寄存器中的校验结果
  * @retval uint32_t: 当前 32 位 CRC 值
  */
uint32_t CRC_GetCRC(void);

/**
  * @brief  向独立数据寄存器（CRC_IDR）写入 8 位自定义数据
  * @param  IDValue: 8 位用户数据（不影响 CRC 计算，仅作暂存）
  * @retval None
  */
void CRC_SetIDRegister(uint8_t IDValue);

/**
  * @brief  读取独立数据寄存器（CRC_IDR）中的 8 位自定义数据
  * @retval uint8_t: 暂存的 8 位数据
  */
uint8_t CRC_GetIDRegister(void);

#ifdef __cplusplus
}
#endif

#endif /* __STM32F4xx_CRC_H */

/**
  * @}
  */

/**
  * @}
  */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
