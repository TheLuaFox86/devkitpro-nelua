FIRM_NAME ?= hello-world
ARM9_ELF := arm9/arm9.elf
ARM11_ELF := arm11/arm11.elf
FIRMTOOL ?= firmtool
RM ?= rm -f

.PHONY: all clean .FORCE
.FORCE:

all: $(FIRM_NAME).firm

$(FIRM_NAME).firm: $(ARM9_ELF) $(ARM11_ELF)
	@$(FIRMTOOL) build $@ -i -D $(ARM9_ELF) $(ARM11_ELF) -C NDMA XDMA

$(ARM9_ELF): .FORCE
	@$(MAKE) -C arm9

$(ARM11_ELF): .FORCE
	@$(MAKE) -C arm11

clean:
	@$(MAKE) -C arm9 clean
	@$(MAKE) -C arm11 clean
	$(RM) $(FIRM_NAME).firm
