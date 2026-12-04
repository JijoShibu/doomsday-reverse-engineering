# R4 · The Command That Must Be Refused

**Medium · 250 points**

An old service validator distinguishes between destroying the engine and releasing its captives. Recover the input that selects the safe path.

Model eight-bit equations in Z3 and check that the answer is unique. Recover the full case-sensitive `DOOM{...}` flag.

## Quick start

Use Linux x86-64. From this challenge folder:

```bash
chmod +x challenge/R4-command-refused.elf
./challenge/R4-command-refused.elf --help
./challenge/R4-command-refused.elf
```

The last command waits for one candidate flag on standard input. Press Enter to submit it.

[Download the original ELF](challenge/R4-command-refused.elf) · [Hints](HINTS.md)

SHA-256: `8d300d73f7858d778e1d0d8d5cce3954397321ebdf34c5e3d5f4259af198e3c7`

## Build and walkthrough

Run `make` to rebuild a practice copy from [the source](src/R4.c). Find setup and package commands in the [shared guide](../../docs/setup.md).

The [creation guide and walkthrough](WALKTHROUGH.md) explains the build, reverse engineering steps, and recovered flag. When you are ready to check your work, run:

Install `python3-z3` before running this mission's solver.

```bash
python3 solve.py challenge/R4-command-refused.elf
```
