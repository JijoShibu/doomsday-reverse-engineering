.PHONY: all
all: build/R3-engine-heartbeat.elf

build/R3-engine-heartbeat.elf: src/R3.c src/common.h src/R3_data.h
	mkdir -p build
	gcc -std=c11 -O1 -fno-lto -fno-pie -no-pie -g0 -Wall -Wextra -Wconversion -Werror src/R3.c -o build/R3.unstripped
	strip --strip-all -o $@ build/R3.unstripped
