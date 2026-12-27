CC = xtensa-lx106-elf-gcc
OBJDUMP = xtensa-lx106-elf-objdump
SIZE = xtensa-lx106-elf-size

CFLAGS = -std=c11 -ffreestanding
CFLAGS += -fno-builtin -mtext-section-literals
CFLAGS += -Wall -Wextra -O0 -g

.PHONY: all clean disasm size

all: build/main.o

build/main.o: src/main.c Makefile
	mkdir -p build
	$(CC) $(CFLAGS) -c $< -o $@

disasm: build/main.o
	$(OBJDUMP) -d $<

size: build/main.o
	$(SIZE) $<

clean:
	rm -rf build
