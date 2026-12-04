# Shared setup

Use an x86-64 Linux shell. If you use Windows, open an x86-64 WSL2 Ubuntu distribution. Ubuntu 24.04 is the reference environment.

```bash
sudo apt update
sudo apt install gcc libc6-dev make binutils file gdb python3 python3-z3
```

`gcc` and `make` rebuild the program. `file`, `readelf`, and `objdump` inspect the binary. GDB is optional for the R2 debugger route. Z3 is needed only for the R4 solver.

Every folder has a `challenge/` directory with the original ELF, `src/` with the C source and frozen generated header, and a `solve.py` tied to the exact ELF in that folder. `make` creates a practice binary in the ignored `build/` directory. A different compiler or linker can change its bytes and offsets. Use the original binary for the worked solver and check its SHA-256 against the value in the README.

To map an address inside a section to its file offset, use `section_file_offset + (virtual_address - section_virtual_address)`. Find both section bases with `readelf -SW`. The walkthroughs show where to start on each frozen binary.
