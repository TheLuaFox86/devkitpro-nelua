ifeq ($(strip $(DEVKITARM)),)
$(error "Please set DEVKITARM in your environment")
endif

include $(DEVKITARM)/3ds_rules

TARGET   := arm9
BUILD    := build
NELUA    ?= nelua
NELUAFLAGS ?= --print-code --no-cache

ARCH := -march=armv5te -mtune=arm946e-s

CFLAGS  := -g -Wall -O2 -ffreestanding -fno-builtin -fno-stack-protector \
           -ffunction-sections -fdata-sections $(ARCH)
CFLAGS  += -DARM9 -D__3DS__
LDFLAGS = -nostdlib -nostartfiles -Wl,-T,link.ld -Wl,--gc-sections -g $(ARCH)

OBJDIR := $(BUILD)
OBJ    := $(OBJDIR)/main.o
DEPS   := $(OBJ:.o=.d)

.PHONY: all clean

all: $(TARGET).elf

$(TARGET).elf: $(OBJ) Makefile link.ld
	@echo linking ... $(notdir $@)
	@$(CC) $(LDFLAGS) $(OBJ) -o $@
	@$(STRIP) -g $@

$(OBJDIR):
	@mkdir -p $@

$(OBJDIR)/main.c: main.nelua Makefile | $(OBJDIR)
	@echo generating ... $(notdir $<)
	@$(NELUA) $(NELUAFLAGS) --cc="$(CC)" $< > $@

$(OBJDIR)/main.o: $(OBJDIR)/main.c Makefile
	@echo compiling ... $(notdir $<)
	@$(CC) $(CFLAGS) -MMD -MP -MF $(@:.o=.d) -c $< -o $@

-include $(DEPS)

clean:
	rm -rf $(OBJDIR) $(TARGET).elf