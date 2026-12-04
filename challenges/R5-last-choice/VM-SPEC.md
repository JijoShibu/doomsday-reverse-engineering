# R5 virtual machine — PRIVATE

The public executable does not include this document or mnemonic names.

- Eight unsigned eight-bit registers, initialized to zero.
- Equality flag initialized false; instruction pointer starts at zero.
- Fixed instruction width: four bytes `[opcode, a, b, c]`.
- `c` is reserved and must be zero. Unused operands must be zero in generated code.
- Jump targets use `a | (b << 8)` as an absolute instruction index, not a byte offset.
- Register and input indices are checked before access. Bytecode length must be a nonzero multiple of four.
- Unknown opcodes, invalid operands, out-of-bounds fetches/jumps, falling off the program, or exceeding 4096 steps reject.
- Arithmetic wraps modulo 256; rotations accept counts 0 through 7.
- The host separately checks the full flag wrapper and 24-character payload alphabet.

| Opcode | Mnemonic | Operands and effect |
|---|---|---|
| 11 | LDI | `r[a] = b` |
| 27 | LDIN | `r[a] = payload[b]` |
| 35 | MOV | `r[a] = r[b]` |
| 48 | ADD | `r[a] = (r[a] + r[b]) mod 256` |
| 5c | XOR | `r[a] ^= r[b]` |
| 62 | ROL | `r[a] = ROL8(r[a], b)` |
| 79 | CMP | `equal = (r[a] == r[b])` |
| 83 | JNZ | If not equal, jump to target |
| 96 | JMP | Always jump to target |
| ab | HALT | Return `a`; a must be 0 or 1 and b must be zero |

Jump operands are validated even when the branch is not taken. The next instruction is normally fetched at pc+1.
R0 stores the evolving state. R1 holds the current transformed input byte. R2 holds the XOR key, R3 the comparison target, R4 copies the transformed value for the state update, and R5 holds the round increment.
The program contains one initialization, 24 rounds of 12 instructions, one final jump, and two HALTs: 292 instructions / 1168 bytes.
