.PHONY: all
all: build/R5-last-choice.elf

build/R5-last-choice.elf: src/R5.c src/common.h src/R5_data.h
	mkdir -p build
	gcc -std=c11 -O1 -fno-lto -fno-pie -no-pie -g0 -Wall -Wextra -Wconversion -Werror src/R5.c -o build/R5.unstripped
	strip --strip-all -o $@ build/R5.unstripped
