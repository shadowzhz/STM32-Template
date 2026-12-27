# STM32F103VET6 · 标准外设库(SPL)工程模板

裸机 Makefile 工程模板, 不依赖 CubeMX / Keil / STM32CubeIDE。
库为 ST 标准外设库 **STM32F10x StdPeriph V3.5.0**（最终版）, 源码随工程分发, 位于 `Libraries/`。

## 环境要求

环境搭建（Ubuntu / macOS / Windows）见仓库根目录 [README.md](../../README.md)。

注意: Zed 通过 `compile_commands.json` + `clangd` 提供代码补全与跳转（`.clangd` 可按需配置过滤误报）；若在 Windows 使用、更换芯片或新增目录后补全异常，重新生成 `compile_commands.json` 即可。

## 使用

```bash
make          # 编译, 生成 build/STM32F103VET6.hex, 打印 Flash/RAM 占用并检查溢出
make flash    # ST-Link + SWD 烧录 (Linux 权限不足时: sudo make flash)
make bin      # 需要时额外生成 .bin
make clean    # 清理
```

新建工程: 复制整个 `F103VET6` 目录改名即可, 源码路径是相对的, 位置随意。

## 目录结构

```
F103VET6/
├── User/          用户代码: main.c、stm32f10x_it.c/.h(中断)、stm32f10x_conf.h(外设头开关)、
│                  startup_stm32f10x_hd.s(启动文件)、system_stm32f10x.c
├── Hardware/      自己写的外设驱动模块 (xxx.c/xxx.h)
├── Drivers/       备用, 与 Hardware 同样会被自动搜索
├── Libraries/     CMSIS + STM32F10x_StdPeriph_Driver —— 不要改动
├── Makefile       自动搜索 User/Drivers/Hardware 下所有源码, 新增文件无需改动
├── STM32F103VET6.ld
└── compile_commands.json  clangd 编译数据库
```

## 启用新外设

`User/stm32f10x_conf.h` 中已引入常用外设头文件。
标准库源文件已在 Makefile 全量编译, 不需要动 Makefile。若需要精简头文件或按需引入，可在该文件中注释对应外设。

## 换芯片（同系列）

三处一起改:
1. Makefile 里 `-DSTM32F10X_HD` 宏、`ASRC` 启动文件（如中容量换 `-DSTM32F10X_MD` + `startup_stm32f10x_md.s`）, 并重新生成 `compile_commands.json`;
2. `STM32F103VET6.ld` 的 FLASH/RAM `LENGTH`;
3. Makefile 顶部的 `FLASH_SIZE`/`RAM_SIZE`。

## 板子假设

按 STM32F103VET6（大容量 512KB Flash / 64KB RAM，LQFP100）预设: 8MHz 外部晶振, 72MHz 主频;
示例程序翻转 `PC13` 上的 LED（低电平点亮），不同开发板请按原理图修改 `User/main.c` 中的引脚。
