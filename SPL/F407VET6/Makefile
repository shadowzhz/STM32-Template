TARGET = STM32F407VET6

CC = arm-none-eabi-gcc
AS = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE = arm-none-eabi-size

CPU = -mcpu=cortex-m4
FPU = -mfpu=fpv4-sp-d16
FLOAT-ABI = -mfloat-abi=hard
MCU = $(CPU) -mthumb $(FPU) $(FLOAT-ABI)


# STM32F407VET6 (512KB Flash, 128KB SRAM; 另有 64KB CCMRAM 可通过 .ccmram 段使用)
FLASH_SIZE = 524288
RAM_SIZE   = 131072


OPT ?= -O0

CFLAGS = $(MCU) \
         -std=gnu11 \
         -Wall \
         -ffunction-sections \
         -fdata-sections \
         $(OPT) \
         -g3 \
         -DUSE_STDPERIPH_DRIVER \
         -DSTM32F40_41xxx \
         -DHSE_VALUE=8000000 \
         -ILibraries/CMSIS/Include \
         -ILibraries/CMSIS/Device/ST/STM32F4xx/Include \
         -ILibraries/STM32F4xx_StdPeriph_Driver/inc


BUILD_DIR = build
OBJ_DIR = $(BUILD_DIR)/obj

# 规格文件：优先使用 Newlib-nano + nosys；若在移除 newlib 的现代 Linux (Ubuntu 24.10+) 下则自动切换为 picolibc
SPECS ?= $(if $(filter-out nano.specs,$(strip $(shell $(CC) $(MCU) -print-file-name=nano.specs))),--specs=nano.specs --specs=nosys.specs,--specs=picolibc.specs)

LDFLAGS = $(MCU) \
          -TSTM32F407VET6.ld \
          $(SPECS) \
          -Wl,--gc-sections \
          -Wl,-Map=$(BUILD_DIR)/$(TARGET).map



# ============================================================
# 自动搜索源码
# ============================================================

# 递归搜索文件宏（纯 Make 原生，跨平台且无外部 find 依赖）
rwildcard = $(foreach d,$(wildcard $(1:=/*)),$(call rwildcard,$d,$2) $(filter $(subst *,%,$2),$d))

SEARCH_DIRS := User Drivers Hardware System App

SRC = $(call rwildcard,$(SEARCH_DIRS),*.c)

# 自动搜索头文件目录
INC_DIRS = $(sort $(dir $(call rwildcard,$(SEARCH_DIRS),*)))

CFLAGS += $(addprefix -I,$(INC_DIRS))


# STM32F4 标准外设库（排除 F42x/F43x/F446/F469 专属外设源文件，F407 使用 FSMC 而非 FMC）
SPL_EXCLUDE := \
	Libraries/STM32F4xx_StdPeriph_Driver/src/stm32f4xx_cec.c \
	Libraries/STM32F4xx_StdPeriph_Driver/src/stm32f4xx_dfsdm.c \
	Libraries/STM32F4xx_StdPeriph_Driver/src/stm32f4xx_dma2d.c \
	Libraries/STM32F4xx_StdPeriph_Driver/src/stm32f4xx_dsi.c \
	Libraries/STM32F4xx_StdPeriph_Driver/src/stm32f4xx_flash_ramfunc.c \
	Libraries/STM32F4xx_StdPeriph_Driver/src/stm32f4xx_fmc.c \
	Libraries/STM32F4xx_StdPeriph_Driver/src/stm32f4xx_fmpi2c.c \
	Libraries/STM32F4xx_StdPeriph_Driver/src/stm32f4xx_lptim.c \
	Libraries/STM32F4xx_StdPeriph_Driver/src/stm32f4xx_ltdc.c \
	Libraries/STM32F4xx_StdPeriph_Driver/src/stm32f4xx_qspi.c \
	Libraries/STM32F4xx_StdPeriph_Driver/src/stm32f4xx_sai.c \
	Libraries/STM32F4xx_StdPeriph_Driver/src/stm32f4xx_spdifrx.c

SRC += $(filter-out $(SPL_EXCLUDE),$(wildcard Libraries/STM32F4xx_StdPeriph_Driver/src/*.c))


# 启动文件
ASRC = User/startup_stm32f40_41xxx.s



# ============================================================
# OBJ
# ============================================================

OBJ = $(patsubst %.c,$(OBJ_DIR)/%.o,$(SRC))
OBJ += $(patsubst %.s,$(OBJ_DIR)/%.o,$(ASRC))



OBJ_DIRS := $(sort $(patsubst %/,%,$(BUILD_DIR) $(OBJ_DIR) $(dir $(OBJ))))

# ============================================================
# 默认只生成 HEX
# ============================================================

include build-output.mk

all: $(BUILD_DIR)/$(TARGET).hex



# ============================================================
# ELF
# ============================================================

$(BUILD_DIR)/$(TARGET).elf: $(OBJ) | $(BUILD_DIR)
	$(call stm32_step,LINK,$@,36)
	$(call stm32_link,$(OBJ))
	$(stm32_check_size)

# ============================================================
# C编译
# ============================================================

$(OBJ_DIR)/%.o: %.c | $(OBJ_DIRS)
	$(call stm32_compile_step,CC)
	$(stm32_quiet)$(CC) $(CFLAGS) -MMD -MP -c $< -o $@



# ============================================================
# 汇编
# ============================================================

$(OBJ_DIR)/%.o: %.s | $(OBJ_DIRS)
	$(call stm32_compile_step,AS)
	$(stm32_quiet)$(CC) $(CFLAGS) -c $< -o $@



# ============================================================
# 目录创建（先建 build 与 build/obj，再建子目录，避免并发竞态）
# ============================================================

$(OBJ_DIR): | $(BUILD_DIR)
$(filter-out $(BUILD_DIR) $(OBJ_DIR),$(OBJ_DIRS)): | $(OBJ_DIR)

$(OBJ_DIRS):
	$(call stm32_mkdir,$@)



# ============================================================
# HEX
# ============================================================

$(BUILD_DIR)/$(TARGET).hex: $(BUILD_DIR)/$(TARGET).elf

	$(stm32_quiet)$(OBJCOPY) -O ihex $< $@
	$(call stm32_step,DONE,$@,32)



# ============================================================
# BIN（需要时 make bin）
# ============================================================

bin: $(BUILD_DIR)/$(TARGET).bin


$(BUILD_DIR)/$(TARGET).bin: $(BUILD_DIR)/$(TARGET).elf

	$(stm32_quiet)$(OBJCOPY) -O binary $< $@
	$(call stm32_step,DONE,$@,32)



# ============================================================
# 烧录 (Linux 提示无权限时: sudo make flash, 或安装 openocd 的 udev 规则)
# ============================================================

flash: $(BUILD_DIR)/$(TARGET).elf
	openocd -f interface/stlink.cfg -f target/stm32f4x.cfg -c "program $(BUILD_DIR)/$(TARGET).elf verify reset exit"



# ============================================================
# 清理
# ============================================================

clean:
ifeq ($(OS),Windows_NT)
	powershell.exe -NoProfile -Command "if (Test-Path -LiteralPath '$(BUILD_DIR)') { Remove-Item -LiteralPath '$(BUILD_DIR)' -Recurse -Force -ErrorAction Stop }"
else
	rm -rf $(BUILD_DIR)
endif



# 自动依赖

-include $(OBJ:.o=.d)



.PHONY: all clean flash bin
