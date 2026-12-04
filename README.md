# DOOMSDAY reverse engineering challenges

Five offline CTF puzzles for Linux x86-64. Each challenge folder has a README, the original stripped ELF, a creation guide and walkthrough, and the supporting source and solver.

**Spoilers:** the walkthroughs reveal the recovered flags. Start with the challenge README and binary to try each puzzle first.

| ID | Challenge | Difficulty | Points |
|---|---|---|---:|
| R1 | [Mark I Override](challenges/R1-mark-i-override/README.md) | Easy | 100 |
| R2 | [The Doombot's Broken Memory](challenges/R2-broken-memory/README.md) | Easy | 100 |
| R3 | [The Engine's Heartbeat](challenges/R3-engine-heartbeat/README.md) | Medium | 250 |
| R4 | [The Command That Must Be Refused](challenges/R4-command-refused/README.md) | Medium | 250 |
| R5 | [The Last Choice](challenges/R5-last-choice/README.md) | Hard | 500 |

Open a challenge folder and follow its quick start. Use Ubuntu 24.04 x86-64, a compatible Linux system, or WSL2 on x86-64 Windows. The ELF reads a candidate from standard input. The Python solvers use Python 3.10 or newer and R4 also uses Z3.

See the [shared setup](docs/setup.md) for tools and file layout. All five binaries run offline.

For a single printable guide, see the [PDF workbook](docs/DOOMSDAY-workbook.pdf). It was written for the original organizer workspace. Use the individual walkthroughs for commands that match this repository.
