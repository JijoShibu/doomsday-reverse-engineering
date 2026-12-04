.PHONY: all
all: build/R4-command-refused.elf

build/R4-command-refused.elf: src/R4.c src/common.h src/R4_data.h
	mkdir -p build
	gcc -std=c11 -O1 -fno-lto -fno-pie -no-pie -g0 -Wall -Wextra -Wconversion -Werror src/R4.c -o build/R4.unstripped
	strip --strip-all -o $@ build/R4.unstripped
