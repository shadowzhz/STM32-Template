# STM32F103VET6 · HAL + LL 工程模板

裸机 Makefile 工程模板, 不依赖 CubeMX / Keil / STM32CubeIDE。
驱动源码取自 ST 官方仓库并随工程分发: `stm32f1xx-hal-driver` **v1.1.10**（HAL+LL）、`cmsis_device_f1`、CMSIS 内核头, 许可证见各目录内 LICENSE。

## 环境要求

**Linux / macOS**:

```bash
sudo apt update && sudo apt install -y gcc-arm-none-eabi make openocd libnewlib-arm-none-eabi 2>/dev/null || sudo apt install -y gcc-arm-none-eabi make openocd   # Debian/Ubuntu, macOS 用 brew
```

**Windows（原生，全程 PowerShell，不需要打开 MSYS2 终端）**:

1. 安装 MSYS2: 去 [清华镜像 MSYS2 目录](https://mirrors.tuna.tsinghua.edu.cn/msys2/distrib/x86_64/) 下载最新的 `msys2-x86_64-*.exe` 双击安装, 路径保持默认 `C:\msys64`
2. PowerShell 换清华源并装 make 和 openocd（若因运行时自更新中断, 再执行一遍）:

   ```powershell
   C:\msys64\usr\bin\bash -lc "sed -i 's#https://mirror.msys2.org#https://mirrors.tuna.tsinghua.edu.cn/msys2#g' /etc/pacman.d/mirrorlist.* && pacman -Syu --noconfirm && pacman -S --noconfirm make mingw-w64-x86_64-openocd"
   ```

3. 把工具加入用户 PATH, 重开终端生效:

   ```powershell
   [Environment]::SetEnvironmentVariable("Path", [Environment]::GetEnvironmentVariable("Path","User") + ";C:\msys64\usr\bin;C:\msys64\mingw64\bin", "User")
   ```

4. 安装 Arm GNU Toolchain: 去 [清华镜像 arm-gnu-toolchain 目录](https://mirrors.tuna.tsinghua.edu.cn/arm-gnu-toolchain/) 进最新版本文件夹, 下载 `arm-gnu-toolchain-*-mingw-w64-i686-arm-none-eabi.exe`, 安装时勾选 *Add to PATH*
5. 安装 ST-Link 驱动 STSW-LINK009（st.com 下载）, 使用 Zed 打开工程即可

> 注意: make 必须用 MSYS2 提供的版本（含 POSIX shell, Makefile 配方需要 awk/rm 等）,
> 不要用 scoop/choco 装的原生 make.exe（不带 shell, 编译会失败）。

注意: Zed 通过 `compile_commands.json` + `clangd` 提供代码补全与跳转（`.clangd` 可按需配置过滤误报）；若更换芯片或新增目录后补全异常，重新生成 `compile_commands.json` 即可。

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
├── User/          用户代码: main.c、时钟配置、stm32f1xx_it.c(中断)、
│                  stm32f1xx_hal_conf.h(HAL 模块开关)、启动文件、system
├── Hardware/      自己写的外设驱动模块 (xxx.c/xxx.h)
├── Drivers/       备用, 与 Hardware 同样会被自动搜索
├── Libraries/     STM32 HAL+LL 驱动、CMSIS —— 不要改动
├── Makefile       自动搜索 User/Drivers/Hardware 下所有源码, 新增文件无需改动
├── STM32F103VET6.ld
├── compile_commands.json  clangd 编译数据库
└── .zed/                  Zed 构建/烧录任务
```

## 启用新外设

编辑 `User/stm32f1xx_hal_conf.h`, 取消对应 `HAL_XXX_MODULE_ENABLED` 的注释即可,
源文件已在 Makefile 全量编译, 不需要动 Makefile（未启用的模块会被链接器 `--gc-sections` 裁掉, 不占 Flash）。

LL 用法示例见 `User/main.c` 的注释（LL 大部分函数内联在头文件里, 直接 include 对应 `stm32f1xx_ll_xxx.h` 即可）。

## 板子假设

按 STM32F103VET6（大容量 512KB Flash / 64KB RAM，LQFP100）预设: 8MHz 外部晶振 → PLL×9 → 主频 72MHz;
示例程序翻转 `PC13` 上的 LED（低电平点亮）。不同开发板请按原理图修改 `User/main.c` 的引脚和 `User/stm32f1xx_hal_conf.h` 的 `HSE_VALUE`（以及需要用到的 `DAC`/`SD`/`SRAM`/`NOR`/`NAND` 等模块宏）。

## 更多

F1 专属坑（AFIO/重映射/JTAG 引脚）、中断回调规则、DMA 注意事项、编译烧录故障速查,
见 [HAL/新手注意事项.md](../新手注意事项.md)（随 `F103VET6` 复制时不自动携带, 建议工程目录里保留一份）。
