# ============================================
# Makefile for MicroMouse Wall Following
# Target: ATmega328P (Arduino Nano V3.0)
# ============================================

# Force Windows shell
SHELL = cmd

# Microcontroller settings
MCU = atmega328p
F_CPU = 16000000UL
BAUD = 115200

# Programmer settings (Arduino bootloader)
PROGRAMMER = arduino
# ⚠️ IMPORTANT: Change this to your actual COM port!
# Windows: COM3, COM4, etc.
# Linux/Mac: /dev/ttyUSB0, /dev/ttyACM0, etc.
PORT = COM3

# Compiler and tools
CC = avr-gcc
OBJCOPY = avr-objcopy
OBJDUMP = avr-objdump
SIZE = avr-size
AVRDUDE = avrdude

# Compiler flags
CFLAGS = -mmcu=$(MCU)
CFLAGS += -DF_CPU=$(F_CPU)
CFLAGS += -DBAUD=$(BAUD)
CFLAGS += -Os                    # Optimize for size
CFLAGS += -Wall                  # Enable all warnings
CFLAGS += -Wextra                # Extra warnings
CFLAGS += -Iinclude              # Include directory
CFLAGS += -ffunction-sections    # Place functions in separate sections
CFLAGS += -fdata-sections        # Place data in separate sections

# Linker flags
LDFLAGS = -mmcu=$(MCU)
LDFLAGS += -Wl,--gc-sections     # Remove unused sections
LDFLAGS += -Wl,-Map,$(TARGET).map # Generate map file

# AVRDUDE flags
AVRFLAGS = -c $(PROGRAMMER)
AVRFLAGS += -p $(MCU)
AVRFLAGS += -P $(PORT)
AVRFLAGS += -b 57600             # Baud rate for programming (CH340 chip)

# Project files
TARGET = micromouse
SRC_DIR = src
INC_DIR = include
BUILD_DIR = build

# Source files
SRC = $(wildcard $(SRC_DIR)/*.c)
OBJ = $(SRC:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)

# ============================================
# Build targets
# ============================================

.PHONY: all build clean flash fuses size hex asm help

# Default target
all: build size

# Build the project
build: $(BUILD_DIR) $(BUILD_DIR)/$(TARGET).hex

# Create build directory
$(BUILD_DIR):
	@if not exist "$(BUILD_DIR)" mkdir "$(BUILD_DIR)"

# Link object files to create ELF
$(BUILD_DIR)/$(TARGET).elf: $(OBJ)
	$(CC) $(LDFLAGS) -o $@ $^

# Convert ELF to HEX (for flashing)
$(BUILD_DIR)/$(TARGET).hex: $(BUILD_DIR)/$(TARGET).elf
	$(OBJCOPY) -O ihex -R .eeprom $< $@

# Compile C source files to object files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	@if not exist "$(BUILD_DIR)" mkdir "$(BUILD_DIR)"
	$(CC) $(CFLAGS) -c -o $@ $<

# Display size information
size: $(BUILD_DIR)/$(TARGET).elf
	$(SIZE) --format=avr --mcu=$(MCU) $<

# Create assembly listing
asm: $(BUILD_DIR)/$(TARGET).elf
	$(OBJDUMP) -h -S $< > $(BUILD_DIR)/$(TARGET).lst

# Flash program to microcontroller
flash: $(BUILD_DIR)/$(TARGET).hex
	$(AVRDUDE) $(AVRFLAGS) -U flash:w:$<:i

# Set fuses (use with caution!)
# These are default fuses for Arduino Nano with 16MHz crystal
fuses:
	@echo.
	@echo WARNING: Setting fuses!
	@echo ===================================
	@echo Low Fuse:  0xFF (16MHz external crystal)
	@echo High Fuse: 0xDE (default)
	@echo Ext Fuse:  0xFD (BOD 2.7V)
	@echo ===================================
	@pause
	$(AVRDUDE) $(AVRFLAGS) -U lfuse:w:0xff:m -U hfuse:w:0xde:m -U efuse:w:0xfd:m

# ============================================
# CALIBRATION PROGRAM
# ============================================

# Compile and flash the encoder calibration program
calibrate:
	@echo ====================================
	@echo Building Encoder Calibration Tool
	@echo ====================================
	@if not exist $(BUILD_DIR) mkdir $(BUILD_DIR)
	$(CC) $(CFLAGS) -o $(BUILD_DIR)/sample.elf sample.c
	$(OBJCOPY) -O ihex -R .eeprom $(BUILD_DIR)/sample.elf $(BUILD_DIR)/sample.hex
	@echo Flashing calibration program...
	$(AVRDUDE) $(AVRFLAGS) -U flash:w:$(BUILD_DIR)/sample.hex:i
	@echo ====================================
	@echo Calibration program uploaded!
	@echo Open Serial Monitor at 115200 baud
	@echo ====================================

# Clean build files
clean:
	-@if exist $(BUILD_DIR) rmdir /s /q $(BUILD_DIR)
	@echo Clean complete!

# Help target
help:
	@echo MicroMouse Makefile Help
	@echo make - Build the project
	@echo make flash - Upload to microcontroller
	@echo make calibrate - Flash encoder calibration tool
	@echo make clean - Remove build files

# ============================================
# Dependencies
# ============================================

# Auto-generate dependencies
-include $(OBJ:.o=.d)

$(BUILD_DIR)/%.d: $(SRC_DIR)/%.c
	@$(CC) $(CFLAGS) -MM -MT $(@:.d=.o) $< > $@
