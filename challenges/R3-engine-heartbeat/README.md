# R3 · The Engine's Heartbeat

**Medium · 250 points**

A sensor program labels living realities as ordinary power loads. Recover its captured telemetry and decode the real diagnostic message.

Undo a byte permutation, rotations, and position-dependent addition. Recover the full case-sensitive `DOOM{...}` flag.

## Quick start

Use Linux x86-64. From this challenge folder:

```bash
chmod +x challenge/R3-engine-heartbeat.elf
./challenge/R3-engine-heartbeat.elf --help
./challenge/R3-engine-heartbeat.elf
```

The last command waits for one candidate flag on standard input. Press Enter to submit it.

Run `./challenge/R3-engine-heartbeat.elf --capture` to display the captured telemetry.

[Download the original ELF](challenge/R3-engine-heartbeat.elf) · [Hints](HINTS.md)

SHA-256: `a6c229692d6e537111b81abd609d4c5320f95b606057330bcd03d851b7889040`

## Build and walkthrough

Run `make` to rebuild a practice copy from [the source](src/R3.c). Find setup and package commands in the [shared guide](../../docs/setup.md).

The [creation guide and walkthrough](WALKTHROUGH.md) explains the build, reverse engineering steps, and recovered flag. When you are ready to check your work, run:

```bash
python3 solve.py challenge/R3-engine-heartbeat.elf
```
