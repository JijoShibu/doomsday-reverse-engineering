# R2 · The Doombot's Broken Memory

**Easy · 100 points**

A damaged Doombot remembers a route into BLACKSPIRE, but its diagnostic tool assembles the route key in the wrong-looking order. Recover the original key.

Reassemble fragments using an index table, or inspect the result with GDB. Recover the full case-sensitive `DOOM{...}` flag.

## Quick start

Use Linux x86-64. From this challenge folder:

```bash
chmod +x challenge/R2-broken-memory.elf
./challenge/R2-broken-memory.elf --help
./challenge/R2-broken-memory.elf
```

The last command waits for one candidate flag on standard input. Press Enter to submit it.

[Download the original ELF](challenge/R2-broken-memory.elf) · [Hints](HINTS.md)

SHA-256: `e07bda2ec5d5c4d3963ed5d90b543840d2d7a12383f4385c6e067fa7919f3eed`

## Build and walkthrough

Run `make` to rebuild a practice copy from [the source](src/R2.c). Find setup and package commands in the [shared guide](../../docs/setup.md).

The [creation guide and walkthrough](WALKTHROUGH.md) explains the build, reverse engineering steps, and recovered flag. When you are ready to check your work, run:

```bash
python3 solve.py challenge/R2-broken-memory.elf
```
