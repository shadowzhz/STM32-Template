# STM32F407VET6 · HAL + LL 工程模板

裸机 Makefile 工程模板, 不依赖 CubeMX / Keil / STM32CubeIDE。
驱动源码取自 ST 官方仓库并随工程分发: `stm32f4xx_hal_driver` **v1.8.6**（HAL+LL）、`cmsis_device_f4` **v2.6.9**、CMSIS 内核头, 许可证见各目录内 LICENSE。

## 使用

```bash
make          # 编译, 生成 build/STM32F407VET6.hex, 打印 Flash/RAM 占用并检查溢出
make flash    # ST-Link + SWD 烧录 (Linux 权限不足时: sudo make flash)
make bin      # 需要时额外生成 .bin
make clean    # 清理
```

环境搭建（Ubuntu / macOS / Windows）见仓库根目录 [README.md](../../README.md)。
新建工程: 复制整个 `F407VET6` 目录改名即可, 源码路径是相对的, 位置随意。

## 目录结构

```
F407VET6/
├── User/          用户代码: main.c、时钟配置、stm32f4xx_it.c(中断)、
│                  stm32f4xx_hal_conf.h(HAL 模块开关)、启动文件、system
├── Hardware/      自己写的外设驱动模块 (xxx.c/xxx.h)
├── Drivers/       备用, 与 Hardware 同样会被自动搜索
├── Libraries/     STM32 HAL+LL 驱动、CMSIS —— 不要改动
├── Makefile       自动搜索 User/Drivers/Hardware 下所有源码, 新增文件无需改动
├── STM32F407VET6.ld
├── compile_commands.json  clangd 编译数据库
└── .zed/                  Zed 构建/烧录任务
```

## 启用新外设

编辑 `User/stm32f4xx_hal_conf.h`, 取消对应 `HAL_XXX_MODULE_ENABLED` 的注释即可,
源文件已在 Makefile 全量编译, 不需要动 Makefile（未启用的模块会被链接器 `--gc-sections` 裁掉, 不占 Flash）。

LL 用法示例见 `User/main.c` 的注释（LL 大部分函数内联在头文件里, 直接 include 对应 `stm32f4xx_ll_xxx.h` 即可）。

## 硬件浮点与内存说明

- **FPU 已开启**：Makefile 默认启用 `-mfpu=fpv4-sp-d16 -mfloat-abi=hard`，`SystemInit()` 自动打开 CP10/CP11 浮点协处理器，可直接做单精度 `float` 硬件加速运算。
- **RAM 与 CCMRAM**：STM32F407VET6 共 192KB RAM = 128KB 主 SRAM（`0x20000000`，支持 DMA）+ 64KB CCMRAM（`0x10000000`，仅 CPU 访问、不支持 DMA）。如需使用 CCMRAM 存放无需启动初值的缓冲区，可加 `__attribute__((section(".ccmram")))`。

## 换芯片（同系列如 F407ZGT6 / F407VGT6）

1. `STM32F407VET6.ld` 的 `FLASH` `LENGTH`（如 1MB 改为 `1024K`）；
2. `Makefile` 顶部的 `TARGET`、`FLASH_SIZE`（1MB 为 `1048576`）；
3. 若板载 25MHz 晶振：修改 `User/stm32f4xx_hal_conf.h` 的 `HSE_VALUE` 为 `25000000U`，并把 `User/main.c` 中 `PLL.PLLM` 从 `8` 改为 `25`。

## 板子假设

按常见 STM32F407VET6 核心板（黑板）预设: 8MHz 外部晶振 → PLL(M=8, N=336, P=2, Q=7) → 主频 168MHz（AHB=168MHz, APB1=42MHz, APB2=84MHz, USB=48MHz）;
演示程序翻转 PA6 上的 LED（低电平点亮）。换板子主要改 `User/main.c` 的引脚和 `HSE_VALUE`。
