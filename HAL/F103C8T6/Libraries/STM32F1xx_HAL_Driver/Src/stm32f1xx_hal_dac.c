/**
  ******************************************************************************
  * @file    stm32f1xx_hal_dac.c
  * @author  MCD Application Team
  * @brief   DAC HAL 模块驱动程序。
  *          本文件提供用于管理数模转换器（DAC）外设以下功能的固件函数：
  *           + 初始化与反初始化函数
  *           + IO 操作函数
  *           + 外设控制函数
  *           + 外设状态与错误查询函数
  *          @note 芯片支持提示：STM32F103 系列中仅大容量/超大容量/互联型器件
  *                （如 STM32F103VET6、F103ZET6、F105/F107）具备硬件 DAC 外设；
  *                中容量器件 STM32F103C8T6 无硬件 DAC。
  *
  *
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2016 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  @verbatim
  ==============================================================================
                      ##### DAC 外设特性 #####
  ==============================================================================
    [..]
      *** 芯片支持范围（实战避坑） ***
      ================================
    [..]
    在 STM32F103 系列中，仅大容量/超大容量/互联型芯片（如 STM32F103VET6）
    集成了硬件 DAC 外设；中容量芯片 STM32F103C8T6 无硬件 DAC（未定义 DAC 宏）。

      *** DAC 通道 ***
      ================
    [..]
    带 DAC 的 STM32F1 器件集成两个 12 位数字模拟转换器。

    两个转换器（通道 1 与通道 2）可独立使用，也可同时使用（双通道模式）：
      (#) DAC 通道 1 通过 DAC_OUT1（PA4）输出，或连接至片上外设（如定时器）。
      (#) DAC 通道 2 通过 DAC_OUT2（PA5）输出，或连接至片上外设（如定时器）。

      *** DAC 触发源 ***
      ==================
    [..]
    数模转换可设为无触发模式（DAC_TRIGGER_NONE），此时只要向 DHRx 寄存器
    写入数据，DAC_OUT1/DAC_OUT2 即可自动开始转换并输出。
    [..]
    数模转换也可由以下触发源启动：
      (#) 外部事件：EXTI 9 号线（任意 GPIOx_PIN_9），使用 DAC_TRIGGER_EXT_IT9。
          所用引脚（GPIOx_PIN_9）必须配置为输入模式。

      (#) 定时器 TRGO：TIM2、TIM4、TIM6、TIM7
          对于 STM32F10x 互联型与 STM32F100x 器件：支持 TIM3
          对于 STM32F10x 大容量与超大容量器件：支持 TIM8
          对于 STM32F100x 大容量超值型器件：可通过重映射使用 TIM15 替代 TIM5。
          （DAC_TRIGGER_T2_TRGO、DAC_TRIGGER_T4_TRGO...）

      (#) 软件触发：使用 DAC_TRIGGER_SOFTWARE

      *** DAC 输出缓冲模式特性 ***
      ============================
      [..]
      每个 DAC 通道内部均集成一个输出缓冲器，可用于降低输出阻抗，
      从而无需外接运算放大器即可直接驱动外部负载。
      使能输出缓冲需设置：
      sConfig.DAC_OutputBuffer = DAC_OUTPUTBUFFER_ENABLE;
      [..]
      (@) 【实战避坑】开启输出缓冲可增强带载能力，但输出电压无法完全贴近
          0V 与 VREF+（典型有效输出范围约为 0.2V ~ VREF+ - 0.2V）；
          若需要接近轨到轨输出，可关闭输出缓冲并外接运放跟随。
      [..]
      (@) 开启与关闭输出缓冲时的具体输出阻抗数值，请参阅对应芯片数据手册。

      *** GPIO 配置指南 ***
      =====================
      [..]
      DAC 输出引脚（PA4=DAC_OUT1，PA5=DAC_OUT2）在启用 DAC 输出时应配置为
      GPIO_MODE_ANALOG（模拟模式），以关闭施密特触发器和上下拉电阻，避免寄生干扰。
      [..]
      当仅使用一个 DAC 通道（如 PA4 上的通道 1），而另一通道未使用
      （如 PA5 上的通道 2 已禁用且配置为模拟模式）时，通道 1 可能因耦合效应
      对通道 2 产生干扰。一旦通道 2 开启，则不存在该耦合影响。
      避免相邻通道耦合的方法如下：
      PA5 未使用时将其配置为上拉或下拉输入（INPUT PULL-UP/DOWN），
      仅在准备启用通道 2 之前再将其切换为模拟模式（ANALOG）。

       *** DAC 波形生成特性 ***
       ========================
       [..]
       两个 DAC 通道均支持硬件生成以下波形：
         (#) 噪声波（Noise wave）
         (#) 三角波（Triangle wave）

       *** DAC 数据格式 ***
       ====================
       [..]
       DAC 数据格式支持以下三种：
         (#) 8 位右对齐：DAC_ALIGN_8B_R
         (#) 12 位左对齐：DAC_ALIGN_12B_L
         (#) 12 位右对齐：DAC_ALIGN_12B_R

       *** DAC 数值与输出电压对应关系 ***
       ==================================
       [..]
       每个 DAC 通道引脚上的模拟输出电压由下式决定：
       [..]
       DAC_OUTx = VREF+ * DOR / 4095
       (+) 其中 DOR 为数据输出寄存器（Data Output Register）
       [..]
          VREF+ 为参考电压输入（请参阅芯片数据手册）
       [..]
        示例：若要令 DAC_OUT1 输出 0.7V，则：
       (+) 假设 VREF+ = 3.3V，DAC_OUT1 = (3.3 * 868) / 4095 ≈ 0.7V

       *** DMA 请求 ***
       ================
       [..]
       当使用 HAL_DAC_Start_DMA() 使能 DMA 请求后，每发生一次外部触发
       （注意：不含软件触发）都会产生一次 DMA 请求。
       DMA 请求映射关系如下：
      (#) DAC 通道 1 映射至 DMA1 通道 3
          （针对带 DAC DMA 重映射的 STM32F100x 小/中/大容量器件）
      (#) DAC 通道 2 映射至 DMA2 通道 3
          （针对不带 DAC DMA 重映射的 STM32F100x 大容量器件及其他 STM32F1 器件）

     [..]
    (@) 关于双通道模式及特殊波形（三角波、噪声波）生成，请参考扩展驱动模块说明。

                      ##### 驱动使用方法 #####
  ==============================================================================
    [..]
      (+) 必须先使能 DAC 的 APB 时钟，才能通过 HAL_DAC_Init() 等函数访问 DAC 寄存器。
      (+) 将 DAC_OUTx（DAC_OUT1: PA4，DAC_OUT2: PA5）配置为模拟模式（GPIO_MODE_ANALOG）。
      (+) 使用 HAL_DAC_ConfigChannel() 配置目标 DAC 通道。
      (+) 使用 HAL_DAC_Start() 或 HAL_DAC_Start_DMA() 启动 DAC 通道输出。


     *** 轮询模式 IO 操作 ***
     ========================
     [..]
       (+) 调用 HAL_DAC_Start() 启动 DAC 外设。
       (+) 调用 HAL_DAC_GetValue() 读取 DAC 最近一次的输出数据值。
       (+) 调用 HAL_DAC_Stop() 停止 DAC 外设。

     *** DMA 模式 IO 操作 ***
     ========================
     [..]
       (+) 调用 HAL_DAC_Start_DMA() 启动 DAC 外设，并指定要传输的数据长度。
           第一次触发到来时，将转换先前通过 HAL_DAC_SetValue() 设置的数据。
       (+) 数据传输到一半时，执行 HAL_DAC_ConvHalfCpltCallbackCh1() 或
           HAL_DACEx_ConvHalfCpltCallbackCh2()，用户可重写或注册回调以添加业务代码。
       (+) 数据传输完成时，执行 HAL_DAC_ConvCpltCallbackCh1() 或
           HAL_DACEx_ConvCpltCallbackCh2()，用户可重写或注册回调以添加业务代码。
       (+) 发生传输错误时，执行 HAL_DAC_ErrorCallbackCh1()（通道 2 为
           HAL_DACEx_ErrorCallbackCh2()），用户可自定义处理逻辑。
       (+) 对于具备 DMA 下溢（DMA underrun）特性的 STM32F100x 器件：
           发生 DMA 下溢时会触发 DAC 中断并进入 HAL_DAC_IRQHandler()，
           随后调用 HAL_DAC_DMAUnderrunCallbackCh1() 或
           HAL_DACEx_DMAUnderrunCallbackCh2()，用户可在回调中处理错误。
       (+) 调用 HAL_DAC_Stop_DMA() 停止 DAC DMA 转换。

    *** 动态回调注册 ***
    ====================
    [..]
      当编译宏 USE_HAL_DAC_REGISTER_CALLBACKS 定义为 1 时，
      允许用户在运行期动态配置驱动回调函数。

    使用 HAL_DAC_RegisterCallback() 注册用户回调，支持以下回调：
      (+) ConvCpltCallbackCh1     : 通道 1 DMA 传输完成回调。
      (+) ConvHalfCpltCallbackCh1 : 通道 1 DMA 半传输完成回调。
      (+) ErrorCallbackCh1        : 通道 1 错误回调。
      (+) DMAUnderrunCallbackCh1  : 通道 1 DMA 下溢错误回调。
      (+) ConvCpltCallbackCh2     : 通道 2 DMA 传输完成回调。
      (+) ConvHalfCpltCallbackCh2 : 通道 2 DMA 半传输完成回调。
      (+) ErrorCallbackCh2        : 通道 2 错误回调。
      (+) DMAUnderrunCallbackCh2  : 通道 2 DMA 下溢错误回调。
      (+) MspInitCallback         : DAC MspInit 回调。
      (+) MspDeInitCallback       : DAC MspDeInit 回调。
      该函数接收外设句柄、回调 ID 以及用户回调函数指针作为参数。

    使用 HAL_DAC_UnRegisterCallback() 将回调恢复为默认的弱定义（__weak）函数，
      支持注销以下回调：
      (+) ConvCpltCallbackCh1     : 通道 1 DMA 传输完成回调。
      (+) ConvHalfCpltCallbackCh1 : 通道 1 DMA 半传输完成回调。
      (+) ErrorCallbackCh1        : 通道 1 错误回调。
      (+) DMAUnderrunCallbackCh1  : 通道 1 DMA 下溢错误回调。
      (+) ConvCpltCallbackCh2     : 通道 2 DMA 传输完成回调。
      (+) ConvHalfCpltCallbackCh2 : 通道 2 DMA 半传输完成回调。
      (+) ErrorCallbackCh2        : 通道 2 错误回调。
      (+) DMAUnderrunCallbackCh2  : 通道 2 DMA 下溢错误回调。
      (+) MspInitCallback         : DAC MspInit 回调。
      (+) MspDeInitCallback       : DAC MspDeInit 回调。
      (+) All Callbacks           : 全部回调。
      该函数接收外设句柄与回调 ID 作为参数。

      默认情况下，调用 HAL_DAC_Init() 且句柄处于 HAL_DAC_STATE_RESET 状态时，
      所有回调都会被重置为对应的默认弱定义函数。
      唯一例外是 MspInit 和 MspDeInit 回调：仅当这两个回调指针为 NULL（未预先注册）
      时，HAL_DAC_Init()/HAL_DAC_DeInit() 才会将其设置为默认弱定义函数；
      若用户已提前注册了非空的 MspInit/MspDeInit 回调，则会保留并调用用户回调。

      普通回调仅允许在 READY 状态下注册/注销。
      MspInit/MspDeInit 回调还允许在 RESET 状态下注册/注销，以便在 Init/DeInit
      期间直接使用用户自定义回调。
      此时应先调用 HAL_DAC_RegisterCallback() 注册 MspInit/MspDeInit 回调，
      再调用 HAL_DAC_Init() 或 HAL_DAC_DeInit()。

      当编译宏 USE_HAL_DAC_REGISTER_CALLBACKS 定义为 0 或未定义时，
      回调注册功能不可用，驱动将使用默认的弱定义（__weak）回调。

     *** DAC HAL 驱动常用宏列表 ***
     ==============================
     [..]
       以下列出 DAC HAL 驱动中最常用的宏：

      (+) __HAL_DAC_ENABLE : 使能 DAC 外设通道
      (+) __HAL_DAC_DISABLE : 禁用 DAC 外设通道
      (+) __HAL_DAC_CLEAR_FLAG: 清除 DAC 挂起标志位（针对带 DMA 下溢特性的 STM32F100x 器件）
      (+) __HAL_DAC_GET_FLAG: 获取所选 DAC 标志位状态（针对带 DMA 下溢特性的 STM32F100x 器件）

     [..]
      (@) 更多实用宏请参阅 DAC HAL 驱动头文件。

@endverbatim
  ******************************************************************************
  */

/* 包含头文件 -----------------------------------------------------------------*/
#include "stm32f1xx_hal.h"

/** @addtogroup STM32F1xx_HAL_Driver
  * @{
  */

#ifdef HAL_DAC_MODULE_ENABLED
#if defined(DAC)

/** @defgroup DAC DAC
  * @brief DAC 驱动模块
  * @{
  */

/* 私有类型 -------------------------------------------------------------------*/
/* 私有宏定义 -----------------------------------------------------------------*/
/* 私有常量 -------------------------------------------------------------------*/
/* 私有宏 ---------------------------------------------------------------------*/
/* 私有变量 -------------------------------------------------------------------*/
/* 私有函数原型 ---------------------------------------------------------------*/
/* 导出函数 -------------------------------------------------------------------*/

/** @defgroup DAC_Exported_Functions DAC 导出函数
  * @{
  */

/** @defgroup DAC_Exported_Functions_Group1 初始化和反初始化函数
  *  @brief    初始化与配置函数
  *
@verbatim
  ==============================================================================
              ##### 初始化与反初始化函数 #####
  ==============================================================================
    [..]  本节提供用于以下操作的函数：
      (+) 初始化并配置 DAC。
      (+) 反初始化 DAC。

@endverbatim
  * @{
  */

/**
  * @brief  根据指定参数初始化 DAC 外设及关联句柄。
  * @param  hdac 指向包含指定 DAC 配置信息的 DAC_HandleTypeDef 结构体指针。
  * @retval HAL 状态
  */
HAL_StatusTypeDef HAL_DAC_Init(DAC_HandleTypeDef *hdac)
{
  /* 检查 DAC 外设句柄 */
  if (hdac == NULL)
  {
    return HAL_ERROR;
  }
  /* 检查参数合法性 */
  assert_param(IS_DAC_ALL_INSTANCE(hdac->Instance));

  if (hdac->State == HAL_DAC_STATE_RESET)
  {
#if (USE_HAL_DAC_REGISTER_CALLBACKS == 1)
    /* 初始化 DAC 默认回调函数指针 */
    hdac->ConvCpltCallbackCh1           = HAL_DAC_ConvCpltCallbackCh1;
    hdac->ConvHalfCpltCallbackCh1       = HAL_DAC_ConvHalfCpltCallbackCh1;
    hdac->ErrorCallbackCh1              = HAL_DAC_ErrorCallbackCh1;
    hdac->DMAUnderrunCallbackCh1        = HAL_DAC_DMAUnderrunCallbackCh1;

    hdac->ConvCpltCallbackCh2           = HAL_DACEx_ConvCpltCallbackCh2;
    hdac->ConvHalfCpltCallbackCh2       = HAL_DACEx_ConvHalfCpltCallbackCh2;
    hdac->ErrorCallbackCh2              = HAL_DACEx_ErrorCallbackCh2;
    hdac->DMAUnderrunCallbackCh2        = HAL_DACEx_DMAUnderrunCallbackCh2;

    if (hdac->MspInitCallback == NULL)
    {
      hdac->MspInitCallback             = HAL_DAC_MspInit;
    }
#endif /* USE_HAL_DAC_REGISTER_CALLBACKS */

    /* 分配锁资源并初始化 */
    hdac->Lock = HAL_UNLOCKED;

#if (USE_HAL_DAC_REGISTER_CALLBACKS == 1)
    /* 初始化底层硬件（MSP） */
    hdac->MspInitCallback(hdac);
#else
    /* 初始化底层硬件（MSP） */
    HAL_DAC_MspInit(hdac);
#endif /* USE_HAL_DAC_REGISTER_CALLBACKS */
  }

  /* 将 DAC 状态置为忙 */
  hdac->State = HAL_DAC_STATE_BUSY;

  /* 清除 DAC 错误码 */
  hdac->ErrorCode = HAL_DAC_ERROR_NONE;

  /* 将 DAC 状态置为就绪 */
  hdac->State = HAL_DAC_STATE_READY;

  /* 返回函数执行状态 */
  return HAL_OK;
}

/**
  * @brief  反初始化 DAC 外设寄存器并恢复默认复位值。
  * @param  hdac 指向包含指定 DAC 配置信息的 DAC_HandleTypeDef 结构体指针。
  * @retval HAL 状态
  */
HAL_StatusTypeDef HAL_DAC_DeInit(DAC_HandleTypeDef *hdac)
{
  /* 检查 DAC 外设句柄 */
  if (hdac == NULL)
  {
    return HAL_ERROR;
  }

  /* 检查参数合法性 */
  assert_param(IS_DAC_ALL_INSTANCE(hdac->Instance));

  /* 更新 DAC 状态为忙 */
  hdac->State = HAL_DAC_STATE_BUSY;

#if (USE_HAL_DAC_REGISTER_CALLBACKS == 1)
  if (hdac->MspDeInitCallback == NULL)
  {
    hdac->MspDeInitCallback = HAL_DAC_MspDeInit;
  }
  /* 反初始化底层硬件（MSP） */
  hdac->MspDeInitCallback(hdac);
#else
  /* 反初始化底层硬件（MSP） */
  HAL_DAC_MspDeInit(hdac);
#endif /* USE_HAL_DAC_REGISTER_CALLBACKS */

  /* 清除 DAC 错误码 */
  hdac->ErrorCode = HAL_DAC_ERROR_NONE;

  /* 更新 DAC 状态为复位 */
  hdac->State = HAL_DAC_STATE_RESET;

  /* 释放锁 */
  __HAL_UNLOCK(hdac);

  /* 返回函数执行状态 */
  return HAL_OK;
}

/**
  * @brief  初始化 DAC MSP（底层时钟与模拟引脚等）。
  * @param  hdac 指向包含指定 DAC 配置信息的 DAC_HandleTypeDef 结构体指针。
  * @retval 无
  */
__weak void HAL_DAC_MspInit(DAC_HandleTypeDef *hdac)
{
  /* 防止未使用参数触发编译警告 */
  UNUSED(hdac);

  /* 注意：不应直接修改此弱定义函数；如需实现底层初始化，
           请在用户文件中重新实现 HAL_DAC_MspInit。
   */
}

/**
  * @brief  反初始化 DAC MSP。
  * @param  hdac 指向包含指定 DAC 配置信息的 DAC_HandleTypeDef 结构体指针。
  * @retval 无
  */
__weak void HAL_DAC_MspDeInit(DAC_HandleTypeDef *hdac)
{
  /* 防止未使用参数触发编译警告 */
  UNUSED(hdac);

  /* 注意：不应直接修改此弱定义函数；如需实现底层反初始化，
           请在用户文件中重新实现 HAL_DAC_MspDeInit。
   */
}

/**
  * @}
  */

/** @defgroup DAC_Exported_Functions_Group2 IO 操作函数
  *  @brief    IO 操作函数
  *
@verbatim
  ==============================================================================
             ##### IO 操作函数 #####
  ==============================================================================
    [..]  本节提供用于以下操作的函数：
      (+) 启动转换。
      (+) 停止转换。
      (+) 启动转换并使能 DMA 传输。
      (+) 停止转换并禁用 DMA 传输。
      (+) 获取转换输出值。

@endverbatim
  * @{
  */

/**
  * @brief  使能 DAC 并启动指定通道的转换。
  * @param  hdac 指向包含指定 DAC 配置信息的 DAC_HandleTypeDef 结构体指针。
  * @param  Channel 所选 DAC 通道。
  *          参数取值可以是以下值之一：
  *            @arg DAC_CHANNEL_1: 选择 DAC 通道 1（PA4）
  *            @arg DAC_CHANNEL_2: 选择 DAC 通道 2（PA5）
  * @retval HAL 状态
  */
HAL_StatusTypeDef HAL_DAC_Start(DAC_HandleTypeDef *hdac, uint32_t Channel)
{
  /* 检查 DAC 外设句柄 */
  if (hdac == NULL)
  {
    return HAL_ERROR;
  }

  /* 检查参数合法性 */
  assert_param(IS_DAC_CHANNEL(Channel));

  /* 加锁 */
  __HAL_LOCK(hdac);

  /* 更新 DAC 状态为忙 */
  hdac->State = HAL_DAC_STATE_BUSY;

  /* 使能外设通道 */
  __HAL_DAC_ENABLE(hdac, Channel);

  if (Channel == DAC_CHANNEL_1)
  {
    /* 检查是否启用了软件触发 */
    if ((hdac->Instance->CR & (DAC_CR_TEN1 | DAC_CR_TSEL1)) == DAC_TRIGGER_SOFTWARE)
    {
      /* 启动所选 DAC 通道的软件触发转换 */
      SET_BIT(hdac->Instance->SWTRIGR, DAC_SWTRIGR_SWTRIG1);
    }
  }

  else
  {
    /* 检查是否启用了软件触发 */
    if ((hdac->Instance->CR & (DAC_CR_TEN2 | DAC_CR_TSEL2)) == (DAC_TRIGGER_SOFTWARE << (Channel & 0x10UL)))
    {
      /* 启动所选 DAC 通道的软件触发转换 */
      SET_BIT(hdac->Instance->SWTRIGR, DAC_SWTRIGR_SWTRIG2);
    }
  }


  /* 更新 DAC 状态为就绪 */
  hdac->State = HAL_DAC_STATE_READY;

  /* 解锁 */
  __HAL_UNLOCK(hdac);

  /* 返回函数执行状态 */
  return HAL_OK;
}

/**
  * @brief  禁用 DAC 并停止指定通道的转换。
  * @param  hdac 指向包含指定 DAC 配置信息的 DAC_HandleTypeDef 结构体指针。
  * @param  Channel 所选 DAC 通道。
  *          参数取值可以是以下值之一：
  *            @arg DAC_CHANNEL_1: 选择 DAC 通道 1
  *            @arg DAC_CHANNEL_2: 选择 DAC 通道 2
  * @retval HAL 状态
  */
HAL_StatusTypeDef HAL_DAC_Stop(DAC_HandleTypeDef *hdac, uint32_t Channel)
{
  /* 检查 DAC 外设句柄 */
  if (hdac == NULL)
  {
    return HAL_ERROR;
  }

  /* 检查参数合法性 */
  assert_param(IS_DAC_CHANNEL(Channel));

  /* 禁用外设通道 */
  __HAL_DAC_DISABLE(hdac, Channel);

  /* 更新 DAC 状态为就绪 */
  hdac->State = HAL_DAC_STATE_READY;

  /* 返回函数执行状态 */
  return HAL_OK;
}

/**
  * @brief  使能 DAC 并以 DMA 模式启动指定通道的转换。
  * @param  hdac 指向包含指定 DAC 配置信息的 DAC_HandleTypeDef 结构体指针。
  * @param  Channel 所选 DAC 通道。
  *          参数取值可以是以下值之一：
  *            @arg DAC_CHANNEL_1: 选择 DAC 通道 1
  *            @arg DAC_CHANNEL_2: 选择 DAC 通道 2
  * @param  pData 源数据缓冲区地址。
  * @param  Length 从内存传输到 DAC 外设的数据长度。
  * @param  Alignment 指定 DAC 通道的数据对齐方式。
  *          参数取值可以是以下值之一：
  *            @arg DAC_ALIGN_8B_R: 8 位右对齐
  *            @arg DAC_ALIGN_12B_L: 12 位左对齐
  *            @arg DAC_ALIGN_12B_R: 12 位右对齐
  * @retval HAL 状态
  */
HAL_StatusTypeDef HAL_DAC_Start_DMA(DAC_HandleTypeDef *hdac, uint32_t Channel, const uint32_t *pData, uint32_t Length,
                                    uint32_t Alignment)
{
  HAL_StatusTypeDef status;
  uint32_t tmpreg;

  /* 检查 DAC 外设句柄 */
  if (hdac == NULL)
  {
    return HAL_ERROR;
  }

  /* 检查参数合法性 */
  assert_param(IS_DAC_CHANNEL(Channel));
  assert_param(IS_DAC_ALIGN(Alignment));

  /* 加锁 */
  __HAL_LOCK(hdac);

  /* 更新 DAC 状态为忙 */
  hdac->State = HAL_DAC_STATE_BUSY;

  if (Channel == DAC_CHANNEL_1)
  {
    /* 设置通道 1 的 DMA 传输完成回调 */
    hdac->DMA_Handle1->XferCpltCallback = DAC_DMAConvCpltCh1;

    /* 设置通道 1 的 DMA 半传输完成回调 */
    hdac->DMA_Handle1->XferHalfCpltCallback = DAC_DMAHalfConvCpltCh1;

    /* 设置通道 1 的 DMA 错误回调 */
    hdac->DMA_Handle1->XferErrorCallback = DAC_DMAErrorCh1;

    /* 使能所选 DAC 通道 1 的 DMA 请求 */
    SET_BIT(hdac->Instance->CR, DAC_CR_DMAEN1);

    /* 根据对齐方式选择通道 1 对应的数据保持寄存器地址 */
    switch (Alignment)
    {
      case DAC_ALIGN_12B_R:
        /* 获取 DHR12R1 地址 */
        tmpreg = (uint32_t)&hdac->Instance->DHR12R1;
        break;
      case DAC_ALIGN_12B_L:
        /* 获取 DHR12L1 地址 */
        tmpreg = (uint32_t)&hdac->Instance->DHR12L1;
        break;
      default: /* DAC_ALIGN_8B_R 分支 */
        /* 获取 DHR8R1 地址 */
        tmpreg = (uint32_t)&hdac->Instance->DHR8R1;
        break;
    }
  }

  else
  {
    /* 设置通道 2 的 DMA 传输完成回调 */
    hdac->DMA_Handle2->XferCpltCallback = DAC_DMAConvCpltCh2;

    /* 设置通道 2 的 DMA 半传输完成回调 */
    hdac->DMA_Handle2->XferHalfCpltCallback = DAC_DMAHalfConvCpltCh2;

    /* 设置通道 2 的 DMA 错误回调 */
    hdac->DMA_Handle2->XferErrorCallback = DAC_DMAErrorCh2;

    /* 使能所选 DAC 通道 2 的 DMA 请求 */
    SET_BIT(hdac->Instance->CR, DAC_CR_DMAEN2);

    /* 根据对齐方式选择通道 2 对应的数据保持寄存器地址 */
    switch (Alignment)
    {
      case DAC_ALIGN_12B_R:
        /* 获取 DHR12R2 地址 */
        tmpreg = (uint32_t)&hdac->Instance->DHR12R2;
        break;
      case DAC_ALIGN_12B_L:
        /* 获取 DHR12L2 地址 */
        tmpreg = (uint32_t)&hdac->Instance->DHR12L2;
        break;
      default: /* DAC_ALIGN_8B_R 分支 */
        /* 获取 DHR8R2 地址 */
        tmpreg = (uint32_t)&hdac->Instance->DHR8R2;
        break;
    }
  }

  if (Channel == DAC_CHANNEL_1)
  {
#if defined(DAC_CR_DMAUDRIE1)
    /* 使能 DAC 通道 1 DMA 下溢中断 */
    __HAL_DAC_ENABLE_IT(hdac, DAC_IT_DMAUDR1);
#endif /* DAC_CR_DMAUDRIE1 */

    /* 启动 DMA 传输（中断模式） */
    status = HAL_DMA_Start_IT(hdac->DMA_Handle1, (uint32_t)pData, tmpreg, Length);
  }

  else
  {
#if defined(DAC_CR_DMAUDRIE2)
    /* 使能 DAC 通道 2 DMA 下溢中断 */
    __HAL_DAC_ENABLE_IT(hdac, DAC_IT_DMAUDR2);
#endif /* DAC_CR_DMAUDRIE2 */

    /* 启动 DMA 传输（中断模式） */
    status = HAL_DMA_Start_IT(hdac->DMA_Handle2, (uint32_t)pData, tmpreg, Length);
  }


  /* 解锁 */
  __HAL_UNLOCK(hdac);

  if (status == HAL_OK)
  {
    /* 使能外设通道 */
    __HAL_DAC_ENABLE(hdac, Channel);
  }
  else
  {
    hdac->ErrorCode |= HAL_DAC_ERROR_DMA;
  }

  /* 返回函数执行状态 */
  return status;
}

/**
  * @brief  禁用 DAC 并停止指定通道的 DMA 转换。
  * @param  hdac 指向包含指定 DAC 配置信息的 DAC_HandleTypeDef 结构体指针。
  * @param  Channel 所选 DAC 通道。
  *          参数取值可以是以下值之一：
  *            @arg DAC_CHANNEL_1: 选择 DAC 通道 1
  *            @arg DAC_CHANNEL_2: 选择 DAC 通道 2
  * @retval HAL 状态
  */
HAL_StatusTypeDef HAL_DAC_Stop_DMA(DAC_HandleTypeDef *hdac, uint32_t Channel)
{
  /* 检查 DAC 外设句柄 */
  if (hdac == NULL)
  {
    return HAL_ERROR;
  }

  /* 检查参数合法性 */
  assert_param(IS_DAC_CHANNEL(Channel));

  /* 禁用所选 DAC 通道的 DMA 请求 */
  hdac->Instance->CR &= ~(DAC_CR_DMAEN1 << (Channel & 0x10UL));

  /* 禁用外设通道 */
  __HAL_DAC_DISABLE(hdac, Channel);

  /* 中止对应的 DMA 传输 */

  /* 通道 1 */
  if (Channel == DAC_CHANNEL_1)
  {
    /* 中止 DMA 通道 1 */
    (void)HAL_DMA_Abort(hdac->DMA_Handle1);

#if defined(DAC_CR_DMAUDRIE1)
    /* 禁用 DAC 通道 1 DMA 下溢中断 */
    __HAL_DAC_DISABLE_IT(hdac, DAC_IT_DMAUDR1);
#endif /* DAC_CR_DMAUDRIE1 */
  }

  else /* 通道 2 */
  {
    /* 中止 DMA 通道 2 */
    (void)HAL_DMA_Abort(hdac->DMA_Handle2);

#if defined(DAC_CR_DMAUDRIE2)
    /* 禁用 DAC 通道 2 DMA 下溢中断 */
    __HAL_DAC_DISABLE_IT(hdac, DAC_IT_DMAUDR2);
#endif /* DAC_CR_DMAUDRIE2 */
  }


  /* 更新 DAC 状态为就绪 */
  hdac->State = HAL_DAC_STATE_READY;

  /* 返回函数执行状态 */
  return HAL_OK;
}

/**
  * @brief  处理 DAC 中断请求（用于 DMA 下溢中断）。
  * @param  hdac 指向包含指定 DAC 配置信息的 DAC_HandleTypeDef 结构体指针。
  * @retval 无
  */
void HAL_DAC_IRQHandler(DAC_HandleTypeDef *hdac)
{
#if !defined(DAC_SR_DMAUDR1) && !defined(DAC_SR_DMAUDR2)
  UNUSED(hdac);
#else
  uint32_t itsource = hdac->Instance->CR;
  uint32_t itflag   = hdac->Instance->SR;
#endif /* !DAC_SR_DMAUDR1 && !DAC_SR_DMAUDR2 */

#if defined(DAC_SR_DMAUDR1)
  if ((itsource & DAC_IT_DMAUDR1) == DAC_IT_DMAUDR1)
  {
    /* 检查 DAC 通道 1 的下溢标志 */
    if ((itflag & DAC_FLAG_DMAUDR1) == DAC_FLAG_DMAUDR1)
    {
      /* 将 DAC 状态置为错误状态 */
      hdac->State = HAL_DAC_STATE_ERROR;

      /* 设置 DAC 错误码为通道 1 DMA 下溢错误 */
      SET_BIT(hdac->ErrorCode, HAL_DAC_ERROR_DMAUNDERRUNCH1);

      /* 清除下溢标志 */
      __HAL_DAC_CLEAR_FLAG(hdac, DAC_FLAG_DMAUDR1);

      /* 禁用所选 DAC 通道 1 的 DMA 请求 */
      __HAL_DAC_DISABLE_IT(hdac, DAC_CR_DMAEN1);

      /* 错误回调 */
#if (USE_HAL_DAC_REGISTER_CALLBACKS == 1)
      hdac->DMAUnderrunCallbackCh1(hdac);
#else
      HAL_DAC_DMAUnderrunCallbackCh1(hdac);
#endif /* USE_HAL_DAC_REGISTER_CALLBACKS */
    }
  }
#endif /* DAC_SR_DMAUDR1 */

#if defined(DAC_SR_DMAUDR2)
  if ((itsource & DAC_IT_DMAUDR2) == DAC_IT_DMAUDR2)
  {
    /* 检查 DAC 通道 2 的下溢标志 */
    if ((itflag & DAC_FLAG_DMAUDR2) == DAC_FLAG_DMAUDR2)
    {
      /* 将 DAC 状态置为错误状态 */
      hdac->State = HAL_DAC_STATE_ERROR;

      /* 设置 DAC 错误码为通道 2 DMA 下溢错误 */
      SET_BIT(hdac->ErrorCode, HAL_DAC_ERROR_DMAUNDERRUNCH2);

      /* 清除下溢标志 */
      __HAL_DAC_CLEAR_FLAG(hdac, DAC_FLAG_DMAUDR2);

      /* 禁用所选 DAC 通道 2 的 DMA 请求 */
      __HAL_DAC_DISABLE_IT(hdac,  DAC_CR_DMAEN2);

      /* 错误回调 */
#if (USE_HAL_DAC_REGISTER_CALLBACKS == 1)
      hdac->DMAUnderrunCallbackCh2(hdac);
#else
      HAL_DACEx_DMAUnderrunCallbackCh2(hdac);
#endif /* USE_HAL_DAC_REGISTER_CALLBACKS */
    }
  }
#endif /* DAC_SR_DMAUDR2 */
}

/**
  * @brief  设置指定 DAC 通道的数据保持寄存器值。
  * @param  hdac 指向包含指定 DAC 配置信息的 DAC_HandleTypeDef 结构体指针。
  * @param  Channel 所选 DAC 通道。
  *          参数取值可以是以下值之一：
  *            @arg DAC_CHANNEL_1: 选择 DAC 通道 1
  *            @arg DAC_CHANNEL_2: 选择 DAC 通道 2
  * @param  Alignment 指定数据对齐方式。
  *          参数取值可以是以下值之一：
  *            @arg DAC_ALIGN_8B_R: 8 位右对齐
  *            @arg DAC_ALIGN_12B_L: 12 位左对齐
  *            @arg DAC_ALIGN_12B_R: 12 位右对齐
  * @param  Data 要写入所选数据保持寄存器的数值。
  * @retval HAL 状态
  */
HAL_StatusTypeDef HAL_DAC_SetValue(DAC_HandleTypeDef *hdac, uint32_t Channel, uint32_t Alignment, uint32_t Data)
{
  __IO uint32_t tmp = 0UL;

  /* 检查 DAC 外设句柄 */
  if (hdac == NULL)
  {
    return HAL_ERROR;
  }

  /* 检查参数合法性 */
  assert_param(IS_DAC_CHANNEL(Channel));
  assert_param(IS_DAC_ALIGN(Alignment));
  assert_param(IS_DAC_DATA(Data));

  tmp = (uint32_t)hdac->Instance;
  if (Channel == DAC_CHANNEL_1)
  {
    tmp += DAC_DHR12R1_ALIGNMENT(Alignment);
  }

  else
  {
    tmp += DAC_DHR12R2_ALIGNMENT(Alignment);
  }


  /* 写入所选 DAC 通道的数据保持寄存器 */
  *(__IO uint32_t *) tmp = Data;

  /* 返回函数执行状态 */
  return HAL_OK;
}

/**
  * @brief  通道 1 非阻塞模式（DMA）传输完成回调函数。
  * @param  hdac 指向包含指定 DAC 配置信息的 DAC_HandleTypeDef 结构体指针。
  * @retval 无
  */
__weak void HAL_DAC_ConvCpltCallbackCh1(DAC_HandleTypeDef *hdac)
{
  /* 防止未使用参数触发编译警告 */
  UNUSED(hdac);

  /* 注意：不应直接修改此弱定义函数；如需自定义回调，
           请在用户文件中重新实现 HAL_DAC_ConvCpltCallbackCh1。
   */
}

/**
  * @brief  通道 1 非阻塞模式（DMA）半传输完成回调函数。
  * @param  hdac 指向包含指定 DAC 配置信息的 DAC_HandleTypeDef 结构体指针。
  * @retval 无
  */
__weak void HAL_DAC_ConvHalfCpltCallbackCh1(DAC_HandleTypeDef *hdac)
{
  /* 防止未使用参数触发编译警告 */
  UNUSED(hdac);

  /* 注意：不应直接修改此弱定义函数；如需自定义回调，
           请在用户文件中重新实现 HAL_DAC_ConvHalfCpltCallbackCh1。
   */
}

/**
  * @brief  通道 1 DAC 错误回调函数。
  * @param  hdac 指向包含指定 DAC 配置信息的 DAC_HandleTypeDef 结构体指针。
  * @retval 无
  */
__weak void HAL_DAC_ErrorCallbackCh1(DAC_HandleTypeDef *hdac)
{
  /* 防止未使用参数触发编译警告 */
  UNUSED(hdac);

  /* 注意：不应直接修改此弱定义函数；如需自定义回调，
           请在用户文件中重新实现 HAL_DAC_ErrorCallbackCh1。
   */
}

/**
  * @brief  通道 1 DAC DMA 下溢回调函数。
  * @param  hdac 指向包含指定 DAC 配置信息的 DAC_HandleTypeDef 结构体指针。
  * @retval 无
  */
__weak void HAL_DAC_DMAUnderrunCallbackCh1(DAC_HandleTypeDef *hdac)
{
  /* 防止未使用参数触发编译警告 */
  UNUSED(hdac);

  /* 注意：不应直接修改此弱定义函数；如需自定义回调，
           请在用户文件中重新实现 HAL_DAC_DMAUnderrunCallbackCh1。
   */
}

/**
  * @}
  */

/** @defgroup DAC_Exported_Functions_Group3 外设控制函数
  *  @brief    外设控制函数
  *
@verbatim
  ==============================================================================
             ##### 外设控制函数 #####
  ==============================================================================
    [..]  本节提供用于以下操作的函数：
      (+) 配置通道。
      (+) 获取指定 DAC 通道最近一次的数据输出值。

@endverbatim
  * @{
  */

/**
  * @brief  返回所选 DAC 通道最近一次的数据输出值。
  * @param  hdac 指向包含指定 DAC 配置信息的 DAC_HandleTypeDef 结构体指针。
  * @param  Channel 所选 DAC 通道。
  *          参数取值可以是以下值之一：
  *            @arg DAC_CHANNEL_1: 选择 DAC 通道 1
  *            @arg DAC_CHANNEL_2: 选择 DAC 通道 2
  * @retval 所选 DAC 通道的数据输出值（DORx）。
  */
uint32_t HAL_DAC_GetValue(const DAC_HandleTypeDef *hdac, uint32_t Channel)
{
  uint32_t result;

  /* 检查 DAC 外设句柄 */
  assert_param(hdac != NULL);

  /* 检查参数合法性 */
  assert_param(IS_DAC_CHANNEL(Channel));

  if (Channel == DAC_CHANNEL_1)
  {
    result = hdac->Instance->DOR1;
  }

  else
  {
    result = hdac->Instance->DOR2;
  }

  /* 返回 DAC 通道数据输出寄存器值 */
  return result;
}

/**
  * @brief  配置所选的 DAC 通道。
  * @param  hdac 指向包含指定 DAC 配置信息的 DAC_HandleTypeDef 结构体指针。
  * @param  sConfig DAC 通道配置结构体指针。
  * @param  Channel 所选 DAC 通道。
  *          参数取值可以是以下值之一：
  *            @arg DAC_CHANNEL_1: 选择 DAC 通道 1（PA4，需配置为 GPIO_MODE_ANALOG）
  *            @arg DAC_CHANNEL_2: 选择 DAC 通道 2（PA5，需配置为 GPIO_MODE_ANALOG）
  * @retval HAL 状态
  */
HAL_StatusTypeDef HAL_DAC_ConfigChannel(DAC_HandleTypeDef *hdac,
                                        const DAC_ChannelConfTypeDef *sConfig, uint32_t Channel)
{
  HAL_StatusTypeDef status = HAL_OK;
  uint32_t tmpreg1;
  uint32_t tmpreg2;

  /* 检查 DAC 外设句柄及通道配置结构体指针 */
  if ((hdac == NULL) || (sConfig == NULL))
  {
    return HAL_ERROR;
  }

  /* 检查 DAC 参数合法性 */
  assert_param(IS_DAC_TRIGGER(sConfig->DAC_Trigger));
  assert_param(IS_DAC_OUTPUT_BUFFER_STATE(sConfig->DAC_OutputBuffer));
  assert_param(IS_DAC_CHANNEL(Channel));

  /* 加锁 */
  __HAL_LOCK(hdac);

  /* 更新 DAC 状态为忙 */
  hdac->State = HAL_DAC_STATE_BUSY;

  /* 读取 DAC CR 寄存器当前值 */
  tmpreg1 = hdac->Instance->CR;
  /* 清除 BOFFx、TENx、TSELx、WAVEx 与 MAMPx 位 */
  tmpreg1 &= ~(((uint32_t)(DAC_CR_MAMP1 | DAC_CR_WAVE1 | DAC_CR_TSEL1 | DAC_CR_TEN1 | DAC_CR_BOFF1))
               << (Channel & 0x10UL));
  /* 配置所选 DAC 通道的输出缓冲与触发源 */
  /* 根据 DAC_Trigger 设置 TSELx 和 TENx 位 */
  /* 根据 DAC_OutputBuffer 设置 BOFFx 位 */
  tmpreg2 = (sConfig->DAC_Trigger | sConfig->DAC_OutputBuffer);
  /* 根据通道号移位计算 CR 寄存器配置值 */
  tmpreg1 |= tmpreg2 << (Channel & 0x10UL);
  /* 写入 DAC CR 寄存器 */
  hdac->Instance->CR = tmpreg1;
  /* 默认关闭波形生成 */
  CLEAR_BIT(hdac->Instance->CR, (DAC_CR_WAVE1 << (Channel & 0x10UL)));

  /* 更新 DAC 状态为就绪 */
  hdac->State = HAL_DAC_STATE_READY;

  /* 解锁 */
  __HAL_UNLOCK(hdac);

  /* 返回函数执行状态 */
  return status;
}

/**
  * @}
  */

/** @defgroup DAC_Exported_Functions_Group4 外设状态与错误函数
  *  @brief   外设状态与错误查询函数
  *
@verbatim
  ==============================================================================
            ##### 外设状态与错误函数 #####
  ==============================================================================
    [..]
    本小节提供用于以下操作的函数：
      (+) 查询 DAC 当前状态。
      (+) 查询 DAC 错误码。

@endverbatim
  * @{
  */

/**
  * @brief  返回 DAC 句柄当前状态。
  * @param  hdac 指向包含指定 DAC 配置信息的 DAC_HandleTypeDef 结构体指针。
  * @retval HAL 状态
  */
HAL_DAC_StateTypeDef HAL_DAC_GetState(const DAC_HandleTypeDef *hdac)
{
  /* 返回 DAC 句柄状态 */
  return hdac->State;
}


/**
  * @brief  返回 DAC 错误码。
  * @param  hdac 指向包含指定 DAC 配置信息的 DAC_HandleTypeDef 结构体指针。
  * @retval DAC 错误码
  */
uint32_t HAL_DAC_GetError(const DAC_HandleTypeDef *hdac)
{
  return hdac->ErrorCode;
}

/**
  * @}
  */

/**
  * @}
  */

/** @addtogroup DAC_Exported_Functions
  * @{
  */

/** @addtogroup DAC_Exported_Functions_Group1
  * @{
  */
#if (USE_HAL_DAC_REGISTER_CALLBACKS == 1)
/**
  * @brief  注册用户自定义 DAC 回调函数，用于替代预定义的弱定义（__weak）回调。
  * @note   可在调用 HAL_DAC_Init() 之前、句柄处于 HAL_DAC_STATE_RESET 状态时调用本函数，
  *         以提前注册 HAL_DAC_MSPINIT_CB_ID 与 HAL_DAC_MSPDEINIT_CB_ID 回调。
  * @param  hdac DAC 句柄
  * @param  CallbackID 要注册的回调 ID。
  *         参数取值可以是以下值之一：
  *          @arg @ref HAL_DAC_CH1_COMPLETE_CB_ID       DAC 通道 1 传输完成回调 ID
  *          @arg @ref HAL_DAC_CH1_HALF_COMPLETE_CB_ID  DAC 通道 1 半传输完成回调 ID
  *          @arg @ref HAL_DAC_CH1_ERROR_ID             DAC 通道 1 错误回调 ID
  *          @arg @ref HAL_DAC_CH1_UNDERRUN_CB_ID       DAC 通道 1 下溢回调 ID
  *          @arg @ref HAL_DAC_CH2_COMPLETE_CB_ID       DAC 通道 2 传输完成回调 ID
  *          @arg @ref HAL_DAC_CH2_HALF_COMPLETE_CB_ID  DAC 通道 2 半传输完成回调 ID
  *          @arg @ref HAL_DAC_CH2_ERROR_ID             DAC 通道 2 错误回调 ID
  *          @arg @ref HAL_DAC_CH2_UNDERRUN_CB_ID       DAC 通道 2 下溢回调 ID
  *          @arg @ref HAL_DAC_MSPINIT_CB_ID            DAC MSP 初始化回调 ID
  *          @arg @ref HAL_DAC_MSPDEINIT_CB_ID          DAC MSP 反初始化回调 ID
  *
  * @param  pCallback 指向用户回调函数的指针
  * @retval HAL 状态
  */
HAL_StatusTypeDef HAL_DAC_RegisterCallback(DAC_HandleTypeDef *hdac, HAL_DAC_CallbackIDTypeDef CallbackID,
                                           pDAC_CallbackTypeDef pCallback)
{
  HAL_StatusTypeDef status = HAL_OK;

  /* 检查 DAC 外设句柄 */
  if (hdac == NULL)
  {
    return HAL_ERROR;
  }

  if (pCallback == NULL)
  {
    /* 更新错误码 */
    hdac->ErrorCode |= HAL_DAC_ERROR_INVALID_CALLBACK;
    return HAL_ERROR;
  }

  if (hdac->State == HAL_DAC_STATE_READY)
  {
    switch (CallbackID)
    {
      case HAL_DAC_CH1_COMPLETE_CB_ID :
        hdac->ConvCpltCallbackCh1 = pCallback;
        break;
      case HAL_DAC_CH1_HALF_COMPLETE_CB_ID :
        hdac->ConvHalfCpltCallbackCh1 = pCallback;
        break;
      case HAL_DAC_CH1_ERROR_ID :
        hdac->ErrorCallbackCh1 = pCallback;
        break;
      case HAL_DAC_CH1_UNDERRUN_CB_ID :
        hdac->DMAUnderrunCallbackCh1 = pCallback;
        break;

      case HAL_DAC_CH2_COMPLETE_CB_ID :
        hdac->ConvCpltCallbackCh2 = pCallback;
        break;
      case HAL_DAC_CH2_HALF_COMPLETE_CB_ID :
        hdac->ConvHalfCpltCallbackCh2 = pCallback;
        break;
      case HAL_DAC_CH2_ERROR_ID :
        hdac->ErrorCallbackCh2 = pCallback;
        break;
      case HAL_DAC_CH2_UNDERRUN_CB_ID :
        hdac->DMAUnderrunCallbackCh2 = pCallback;
        break;

      case HAL_DAC_MSPINIT_CB_ID :
        hdac->MspInitCallback = pCallback;
        break;
      case HAL_DAC_MSPDEINIT_CB_ID :
        hdac->MspDeInitCallback = pCallback;
        break;
      default :
        /* 更新错误码 */
        hdac->ErrorCode |= HAL_DAC_ERROR_INVALID_CALLBACK;
        /* 更新返回状态 */
        status =  HAL_ERROR;
        break;
    }
  }
  else if (hdac->State == HAL_DAC_STATE_RESET)
  {
    switch (CallbackID)
    {
      case HAL_DAC_MSPINIT_CB_ID :
        hdac->MspInitCallback = pCallback;
        break;
      case HAL_DAC_MSPDEINIT_CB_ID :
        hdac->MspDeInitCallback = pCallback;
        break;
      default :
        /* 更新错误码 */
        hdac->ErrorCode |= HAL_DAC_ERROR_INVALID_CALLBACK;
        /* 更新返回状态 */
        status =  HAL_ERROR;
        break;
    }
  }
  else
  {
    /* 更新错误码 */
    hdac->ErrorCode |= HAL_DAC_ERROR_INVALID_CALLBACK;
    /* 更新返回状态 */
    status =  HAL_ERROR;
  }

  return status;
}

/**
  * @brief  注销用户自定义 DAC 回调函数，将其恢复为预定义的弱定义（__weak）回调。
  * @note   可在调用 HAL_DAC_Init() 之前、句柄处于 HAL_DAC_STATE_RESET 状态时调用本函数，
  *         以注销 HAL_DAC_MSPINIT_CB_ID 与 HAL_DAC_MSPDEINIT_CB_ID 回调。
  * @param  hdac DAC 句柄
  * @param  CallbackID 要注销的回调 ID。
  *         参数取值可以是以下值之一：
  *          @arg @ref HAL_DAC_CH1_COMPLETE_CB_ID          DAC 通道 1 传输完成回调 ID
  *          @arg @ref HAL_DAC_CH1_HALF_COMPLETE_CB_ID     DAC 通道 1 半传输完成回调 ID
  *          @arg @ref HAL_DAC_CH1_ERROR_ID                DAC 通道 1 错误回调 ID
  *          @arg @ref HAL_DAC_CH1_UNDERRUN_CB_ID          DAC 通道 1 下溢回调 ID
  *          @arg @ref HAL_DAC_CH2_COMPLETE_CB_ID          DAC 通道 2 传输完成回调 ID
  *          @arg @ref HAL_DAC_CH2_HALF_COMPLETE_CB_ID     DAC 通道 2 半传输完成回调 ID
  *          @arg @ref HAL_DAC_CH2_ERROR_ID                DAC 通道 2 错误回调 ID
  *          @arg @ref HAL_DAC_CH2_UNDERRUN_CB_ID          DAC 通道 2 下溢回调 ID
  *          @arg @ref HAL_DAC_MSPINIT_CB_ID               DAC MSP 初始化回调 ID
  *          @arg @ref HAL_DAC_MSPDEINIT_CB_ID             DAC MSP 反初始化回调 ID
  *          @arg @ref HAL_DAC_ALL_CB_ID                   DAC 全部回调
  * @retval HAL 状态
  */
HAL_StatusTypeDef HAL_DAC_UnRegisterCallback(DAC_HandleTypeDef *hdac, HAL_DAC_CallbackIDTypeDef CallbackID)
{
  HAL_StatusTypeDef status = HAL_OK;

  /* 检查 DAC 外设句柄 */
  if (hdac == NULL)
  {
    return HAL_ERROR;
  }

  if (hdac->State == HAL_DAC_STATE_READY)
  {
    switch (CallbackID)
    {
      case HAL_DAC_CH1_COMPLETE_CB_ID :
        hdac->ConvCpltCallbackCh1 = HAL_DAC_ConvCpltCallbackCh1;
        break;
      case HAL_DAC_CH1_HALF_COMPLETE_CB_ID :
        hdac->ConvHalfCpltCallbackCh1 = HAL_DAC_ConvHalfCpltCallbackCh1;
        break;
      case HAL_DAC_CH1_ERROR_ID :
        hdac->ErrorCallbackCh1 = HAL_DAC_ErrorCallbackCh1;
        break;
      case HAL_DAC_CH1_UNDERRUN_CB_ID :
        hdac->DMAUnderrunCallbackCh1 = HAL_DAC_DMAUnderrunCallbackCh1;
        break;

      case HAL_DAC_CH2_COMPLETE_CB_ID :
        hdac->ConvCpltCallbackCh2 = HAL_DACEx_ConvCpltCallbackCh2;
        break;
      case HAL_DAC_CH2_HALF_COMPLETE_CB_ID :
        hdac->ConvHalfCpltCallbackCh2 = HAL_DACEx_ConvHalfCpltCallbackCh2;
        break;
      case HAL_DAC_CH2_ERROR_ID :
        hdac->ErrorCallbackCh2 = HAL_DACEx_ErrorCallbackCh2;
        break;
      case HAL_DAC_CH2_UNDERRUN_CB_ID :
        hdac->DMAUnderrunCallbackCh2 = HAL_DACEx_DMAUnderrunCallbackCh2;
        break;

      case HAL_DAC_MSPINIT_CB_ID :
        hdac->MspInitCallback = HAL_DAC_MspInit;
        break;
      case HAL_DAC_MSPDEINIT_CB_ID :
        hdac->MspDeInitCallback = HAL_DAC_MspDeInit;
        break;
      case HAL_DAC_ALL_CB_ID :
        hdac->ConvCpltCallbackCh1 = HAL_DAC_ConvCpltCallbackCh1;
        hdac->ConvHalfCpltCallbackCh1 = HAL_DAC_ConvHalfCpltCallbackCh1;
        hdac->ErrorCallbackCh1 = HAL_DAC_ErrorCallbackCh1;
        hdac->DMAUnderrunCallbackCh1 = HAL_DAC_DMAUnderrunCallbackCh1;

        hdac->ConvCpltCallbackCh2 = HAL_DACEx_ConvCpltCallbackCh2;
        hdac->ConvHalfCpltCallbackCh2 = HAL_DACEx_ConvHalfCpltCallbackCh2;
        hdac->ErrorCallbackCh2 = HAL_DACEx_ErrorCallbackCh2;
        hdac->DMAUnderrunCallbackCh2 = HAL_DACEx_DMAUnderrunCallbackCh2;

        hdac->MspInitCallback = HAL_DAC_MspInit;
        hdac->MspDeInitCallback = HAL_DAC_MspDeInit;
        break;
      default :
        /* 更新错误码 */
        hdac->ErrorCode |= HAL_DAC_ERROR_INVALID_CALLBACK;
        /* 更新返回状态 */
        status =  HAL_ERROR;
        break;
    }
  }
  else if (hdac->State == HAL_DAC_STATE_RESET)
  {
    switch (CallbackID)
    {
      case HAL_DAC_MSPINIT_CB_ID :
        hdac->MspInitCallback = HAL_DAC_MspInit;
        break;
      case HAL_DAC_MSPDEINIT_CB_ID :
        hdac->MspDeInitCallback = HAL_DAC_MspDeInit;
        break;
      default :
        /* 更新错误码 */
        hdac->ErrorCode |= HAL_DAC_ERROR_INVALID_CALLBACK;
        /* 更新返回状态 */
        status =  HAL_ERROR;
        break;
    }
  }
  else
  {
    /* 更新错误码 */
    hdac->ErrorCode |= HAL_DAC_ERROR_INVALID_CALLBACK;
    /* 更新返回状态 */
    status =  HAL_ERROR;
  }

  return status;
}
#endif /* USE_HAL_DAC_REGISTER_CALLBACKS */

/**
  * @}
  */

/**
  * @}
  */

/** @addtogroup DAC_Private_Functions
  * @{
  */

/**
  * @brief  通道 1 DMA 传输完成内部回调。
  * @param  hdma 指向包含指定 DMA 模块配置信息的 DMA_HandleTypeDef 结构体指针。
  * @retval 无
  */
void DAC_DMAConvCpltCh1(DMA_HandleTypeDef *hdma)
{
  DAC_HandleTypeDef *hdac = (DAC_HandleTypeDef *)((DMA_HandleTypeDef *)hdma)->Parent;

#if (USE_HAL_DAC_REGISTER_CALLBACKS == 1)
  hdac->ConvCpltCallbackCh1(hdac);
#else
  HAL_DAC_ConvCpltCallbackCh1(hdac);
#endif /* USE_HAL_DAC_REGISTER_CALLBACKS */

  hdac->State = HAL_DAC_STATE_READY;
}

/**
  * @brief  通道 1 DMA 半传输完成内部回调。
  * @param  hdma 指向包含指定 DMA 模块配置信息的 DMA_HandleTypeDef 结构体指针。
  * @retval 无
  */
void DAC_DMAHalfConvCpltCh1(DMA_HandleTypeDef *hdma)
{
  DAC_HandleTypeDef *hdac = (DAC_HandleTypeDef *)((DMA_HandleTypeDef *)hdma)->Parent;
  /* 调用半传输完成回调 */
#if (USE_HAL_DAC_REGISTER_CALLBACKS == 1)
  hdac->ConvHalfCpltCallbackCh1(hdac);
#else
  HAL_DAC_ConvHalfCpltCallbackCh1(hdac);
#endif  /* USE_HAL_DAC_REGISTER_CALLBACKS */
}

/**
  * @brief  通道 1 DMA 传输错误内部回调。
  * @param  hdma 指向包含指定 DMA 模块配置信息的 DMA_HandleTypeDef 结构体指针。
  * @retval 无
  */
void DAC_DMAErrorCh1(DMA_HandleTypeDef *hdma)
{
  DAC_HandleTypeDef *hdac = (DAC_HandleTypeDef *)((DMA_HandleTypeDef *)hdma)->Parent;

  /* 设置 DAC 错误码为 DMA 错误 */
  hdac->ErrorCode |= HAL_DAC_ERROR_DMA;

#if (USE_HAL_DAC_REGISTER_CALLBACKS == 1)
  hdac->ErrorCallbackCh1(hdac);
#else
  HAL_DAC_ErrorCallbackCh1(hdac);
#endif /* USE_HAL_DAC_REGISTER_CALLBACKS */

  hdac->State = HAL_DAC_STATE_READY;
}

/**
  * @}
  */

/**
  * @}
  */

#endif /* DAC */

#endif /* HAL_DAC_MODULE_ENABLED */
/**
  * @}
  */
