CROSS_COMPILE ?= arm-none-eabi-
CC := $(CROSS_COMPILE)gcc
SIZE := $(CROSS_COMPILE)size

BUILD_DIR := build
FIRMWARE := $(BUILD_DIR)/avoid-obstacle.elf
LINKER_SCRIPT := STM32F303VCTX_FLASH.ld

CPU_FLAGS := -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard
INCLUDE_DIRS := Core/Inc Drivers/STM32F3xx_HAL_Driver/Inc \
	Drivers/STM32F3xx_HAL_Driver/Inc/Legacy \
	Drivers/CMSIS/Device/ST/STM32F3xx/Include Drivers/CMSIS/Include
CPPFLAGS += -DDEBUG -DUSE_HAL_DRIVER -DSTM32F303xC $(addprefix -I,$(INCLUDE_DIRS))
CFLAGS ?= -O0 -g3 -Wall -Wextra

C_SOURCES := $(wildcard Core/Src/*.c Drivers/STM32F3xx_HAL_Driver/Src/*.c)
ASM_SOURCES := Core/Startup/startup_stm32f303vctx.s
OBJECTS := $(addprefix $(BUILD_DIR)/,$(C_SOURCES:.c=.o) $(ASM_SOURCES:.s=.o))

.PHONY: all size

all: $(FIRMWARE)

$(FIRMWARE): $(OBJECTS) $(LINKER_SCRIPT) Makefile
	$(CC) $(CPU_FLAGS) --specs=nano.specs --specs=nosys.specs -static \
		-T$(LINKER_SCRIPT) -Wl,--gc-sections,-Map,$(@:.elf=.map) -u _printf_float \
		$(LDFLAGS) $(OBJECTS) -Wl,--start-group -lc -lm -Wl,--end-group -o $@

$(BUILD_DIR)/%.o: %.c Makefile
	@mkdir -p $(@D)
	$(CC) $(CPU_FLAGS) $(CPPFLAGS) $(CFLAGS) --specs=nano.specs -std=gnu11 \
		-ffunction-sections -fdata-sections -MMD -MP -c $< -o $@

$(BUILD_DIR)/%.o: %.s Makefile
	@mkdir -p $(@D)
	$(CC) $(CPU_FLAGS) $(ASFLAGS) -c $< -o $@

size: $(FIRMWARE)
	$(SIZE) $(FIRMWARE)

-include $(OBJECTS:.o=.d)
