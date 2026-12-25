# STM32F407VET6 · 标准外设库(SPL)工程模板

裸机 Makefile 工程模板, 不依赖 CubeMX / Keil / STM32CubeIDE。
库为 ST 标准外设库 **STM32F4xx StdPeriph Driver V1.8.0**（源码随工程分发，位于 `Libraries/`）。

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
├── User/          用户代码: main.c、stm32f4xx_it.c/.h(中断)、stm32f4xx_conf.h(外设头开关)、
│                  startup_stm32f40_41xxx.s(启动文件)、system_stm32f4xx.c
├── Hardware/      自己写的外设驱动模块 (xxx.c/xxx.h)
├── Drivers/       备用, 与 Hardware 同样会被自动搜索
├── Libraries/     CMSIS + STM32F4xx_StdPeriph_Driver —— 不要改动
├── Makefile       自动搜索 User/Drivers/Hardware 下所有源码, 新增文件无需改动
├── STM32F407VET6.ld
├── compile_commands.json  clangd 编译数据库
└── .zed/                  Zed 构建/烧录任务
```

## 启用新外设

`User/stm32f4xx_conf.h` 中已引入 F407 全部常用外设头文件（已自动排除仅 F42x/F43x 支持的 FMC 等模块）。
标准库源文件已在 Makefile 全量编译, 不需要动 Makefile（未用到的函数由 `--gc-sections` 自动裁掉）。

## 硬件浮点与内存说明

- **FPU 已开启**：Makefile 默认启用 `-mfpu=fpv4-sp-d16 -mfloat-abi=hard`，`SystemInit()` 自动使能 CP10/CP11 浮点协处理器。
- **RAM 与 CCMRAM**：STM32F407VET6 共 192KB RAM = 128KB 主 SRAM（`0x20000000`，支持 DMA）+ 64KB CCMRAM（`0x10000000`，仅 CPU 访问、不支持 DMA）。

## 换芯片（同系列如 F407ZGT6 / F407VGT6）

1. `STM32F407VET6.ld` 的 `FLASH` `LENGTH`（如 1MB 改为 `1024K`）；
2. `Makefile` 顶部的 `TARGET`、`FLASH_SIZE`（1MB 为 `1048576`）；
3. 若板载 25MHz 晶振：修改 `Makefile` 中的 `-DHSE_VALUE=25000000` 并把 `User/system_stm32f4xx.c` 中 `PLL_M` 从 `8` 改为 `25`。

## 板子假设

按常见 STM32F407VET6 核心板（黑板）预设: 8MHz 外部晶振 → PLL(M=8, N=336, P=2, Q=7) → 主频 168MHz（AHB=168MHz, APB1=42MHz, APB2=84MHz, USB=48MHz）;
演示程序翻转 PA6 上的 LED（低电平点亮）。
