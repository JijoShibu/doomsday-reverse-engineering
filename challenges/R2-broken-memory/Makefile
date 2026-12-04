.PHONY: all
all: build/R2-broken-memory.elf

build/R2-broken-memory.elf: src/R2.c src/common.h src/R2_data.h
	mkdir -p build
	gcc -std=c11 -O0 -fno-lto -fno-pie -no-pie -g0 -Wall -Wextra -Wconversion -Werror src/R2.c -o build/R2.unstripped
	strip --strip-all -o $@ build/R2.unstripped
