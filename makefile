################################################################################
# MCU & toolchain
################################################################################
MCU         = atmega328p
CC          = avr-gcc
AR          = avr-ar
OBJCOPY     = avr-objcopy
AVRDUDE     = avrdude
PROGRAMMER  = usbasp
AVRDUDE_FLAGS = -c $(PROGRAMMER) -p $(MCU)

################################################################################
# Project name & dirs
################################################################################
TARGET      = $(notdir $(CURDIR))
SRCDIR      = .
LIBDIR      = lib

################################################################################
# Flags
################################################################################
CFLAGS      = -mmcu=$(MCU) -Os -Wall -I$(LIBDIR)
LDFLAGS     = -mmcu=$(MCU)

################################################################################
# Sources
################################################################################
# main
SRC_MAIN    = $(SRCDIR)/main.c
OBJ_MAIN    = $(SRC_MAIN:.c=.o)

# 所有 lib/*.c
LIBSRC      = $(wildcard $(LIBDIR)/*.c)
LIBOBJ      = $(LIBSRC:.c=.o)
# 轉成對應的 archive 名稱 lib/libfoo.a
LIBA        = $(patsubst $(LIBDIR)/%.c,$(LIBDIR)/lib%.a,$(LIBSRC))

################################################################################
# Targets
################################################################################

.PHONY: all clean flash size

all: $(TARGET).hex size

# ------------------------------------------------------------------
# 1) compile main.o
# ------------------------------------------------------------------
$(OBJ_MAIN): $(SRC_MAIN) $(LIBDIR)/strutils.h
	@echo "  CC  $@"
	$(CC) $(CFLAGS) -c $< -o $@

# ------------------------------------------------------------------
# 2) compile each lib/*.c → lib/*.o
# ------------------------------------------------------------------
$(LIBOBJ): %.o: %.c
	@echo "  CC  $@"
	$(CC) $(CFLAGS) -c $< -o $@

# ------------------------------------------------------------------
# 3) archive each lib/*.o → lib/lib*.a
# ------------------------------------------------------------------
$(LIBA): $(LIBDIR)/lib%.a: $(LIBDIR)/%.o
	@echo "  AR  $@"
	$(AR) rcs $@ $<

# ------------------------------------------------------------------
# 4) link main + all libs → ELF
# ------------------------------------------------------------------
$(TARGET).elf: $(OBJ_MAIN) $(LIBA)
	@echo "  LD  $@"
	$(CC) $(LDFLAGS) $^ -o $@ -L$(LIBDIR)

# ------------------------------------------------------------------
# 5) ELF → HEX
# ------------------------------------------------------------------
$(TARGET).hex: $(TARGET).elf
	@echo "  OBJCOPY  $@"
	$(OBJCOPY) -O ihex -R .eeprom $< $@

# ------------------------------------------------------------------
# flash, fuse, size, clean
# ------------------------------------------------------------------
flash: $(TARGET).hex
	@echo "  FLASH"
	$(AVRDUDE) $(AVRDUDE_FLAGS) -U flash:w:$<

fuse:
	$(AVRDUDE) $(AVRDUDE_FLAGS) -U lfuse:w:0xE2:m

fuse_xtal:
	$(AVRDUDE) $(AVRDUDE_FLAGS) -U lfuse:w:0xFF:m

readfuse:
	$(AVRDUDE) $(AVRDUDE_FLAGS) -U lfuse:r:-:i -U hfuse:r:-:i -U efuse:r:-:i

size: $(TARGET).elf
	@echo "[Memory Usage]"
	@avr-size $<

clean:
	@echo "  CLEAN"
	-del /Q *.o *.elf *.hex 2>nul || rm -f *.o *.elf *.hex
	-del /Q $(LIBOBJ) $(LIBA) 2>nul || rm -f $(LIBOBJ) $(LIBA)
