# R1 · Mark I Override

**Easy · 100 points**

A captured maintenance drone still contains its original Stark override. Recover the accepted command from its diagnostic program.

Recover bytes encoded with a fixed XOR key. Recover the full case-sensitive `DOOM{...}` flag.

## Quick start

Use Linux x86-64. From this challenge folder:

```bash
chmod +x challenge/R1-mark-i-override.elf
./challenge/R1-mark-i-override.elf --help
./challenge/R1-mark-i-override.elf
```

The last command waits for one candidate flag on standard input. Press Enter to submit it.

[Download the original ELF](challenge/R1-mark-i-override.elf) · [Hints](HINTS.md)

SHA-256: `3960b55f4567bfd88acea432589fc5616fa23be4020d67381fdaae293f132eea`

## Build and walkthrough

Run `make` to rebuild a practice copy from [the source](src/R1.c). Find setup and package commands in the [shared guide](../../docs/setup.md).

The [creation guide and walkthrough](WALKTHROUGH.md) explains the build, reverse engineering steps, and recovered flag. When you are ready to check your work, run:

```bash
python3 solve.py challenge/R1-mark-i-override.elf
```
