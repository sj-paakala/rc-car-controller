CC = xtensa-lx106-elf-gcc
OBJDUMP = xtensa-lx106-elf-objdump
SIZE = xtensa-lx106-elf-size
NM = xtensa-lx106-elf-nm

PORT = /dev/cu.usbserial-140

CFLAGS = -std=c11 -ffreestanding
CFLAGS += -fno-builtin -mtext-section-literals -mlongcalls
CFLAGS += -Wall -Wextra -O0 -g
CFLAGS += -Iinclude -MMD -MP

LDFLAGS = -nostdlib -T linker.ld
LDFLAGS += -Wl,-Map=build/firmware.map

SOURCES = $(wildcard src/*.c)
OBJECTS = build/startup.o
OBJECTS += $(patsubst src/%.c,build/%.o,$(SOURCES))
DEPS = $(OBJECTS:.o=.d)

.PHONY: all clean disasm size sections symbols image

all: build/firmware.elf build/firmware-0x00000.bin

build/%.o: src/%.c Makefile
	mkdir -p build
	$(CC) $(CFLAGS) -c $< -o $@

build/startup.o: src/startup.S Makefile
	mkdir -p build
	$(CC) -c $< -o $@

build/firmware.elf: $(OBJECTS) linker.ld
	$(CC) $(LDFLAGS) $(OBJECTS) -o $@ -lgcc

build/firmware-0x00000.bin: build/firmware.elf
	esptool --chip esp8266 elf2image \
		--flash-mode dio \
		--flash-freq 40m \
		--flash-size 4MB \
		-o build/firmware- $<

image: build/firmware-0x00000.bin
	esptool --chip esp8266 image-info $<

disasm: build/firmware.elf
	$(OBJDUMP) -d $<

size: build/firmware.elf
	$(SIZE) $<

sections: build/firmware.elf
	$(OBJDUMP) -h $<

symbols: build/firmware.elf
	$(NM) -n $<

clean:
	rm -rf build

-include $(DEPS)

.PHONY: flash monitor

flash: build/firmware-0x00000.bin
	esptool --chip esp8266 --port $(PORT) write-flash 0x00000 $<

monitor:
	picocom -b 74880 $(PORT)

.PHONY: check
check:
	$(CC) $(CFLAGS) -fsyntax-only $(SOURCES)
