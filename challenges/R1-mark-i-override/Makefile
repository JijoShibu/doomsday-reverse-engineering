.PHONY: all
all: build/R1-mark-i-override.elf

build/R1-mark-i-override.elf: src/R1.c src/common.h src/R1_data.h
	mkdir -p build
	gcc -std=c11 -O0 -fno-lto -fno-pie -no-pie -g0 -Wall -Wextra -Wconversion -Werror src/R1.c -o build/R1.unstripped
	strip --strip-all -o $@ build/R1.unstripped
