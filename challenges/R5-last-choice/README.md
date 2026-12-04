# R5 · The Last Choice

**Hard · 500 points**

Doom placed the final authorization rule inside a machine with its own invented instruction language. Read that language and recover the token that allows the engine to surrender his authority.

Read a custom instruction set and undo stateful checks. Recover the full case-sensitive `DOOM{...}` flag.

## Quick start

Use Linux x86-64. From this challenge folder:

```bash
chmod +x challenge/R5-last-choice.elf
./challenge/R5-last-choice.elf --help
./challenge/R5-last-choice.elf
```

The last command waits for one candidate flag on standard input. Press Enter to submit it.

[Download the original ELF](challenge/R5-last-choice.elf) · [Hints](HINTS.md)

SHA-256: `0a517d7de2fb006c805873e7a4410ddf4733031b935f7d54e4cbc23caa7497df`

## Build and walkthrough

Run `make` to rebuild a practice copy from [the source](src/R5.c). Find setup and package commands in the [shared guide](../../docs/setup.md).

The [creation guide and walkthrough](WALKTHROUGH.md) explains the build, reverse engineering steps, and recovered flag. When you are ready to check your work, run:

```bash
python3 solve.py challenge/R5-last-choice.elf
```
