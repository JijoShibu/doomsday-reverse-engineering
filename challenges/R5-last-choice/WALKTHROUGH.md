# R5 — The Last Choice

**Creation guide and solve walkthrough • Contains spoilers · Hard · 500 points**

Start with [shared setup](../../docs/setup.md). Artifact: `R5-last-choice.elf`; SHA-256 `0a517d7de2fb006c805873e7a4410ddf4733031b935f7d54e4cbc23caa7497df`.

Story: Doom placed the final authorization rule inside a machine with its own invented instruction language. Read that language and recover the token that allows the engine to surrender his authority.

Learning objective: distinguish a native interpreter from its guest bytecode, recover the instruction set, disassemble the guest program, and invert its stateful checks. Target solve time: 60–90 minutes, not independently calibrated.

## A. Create the challenge

### 1. Separate host checks from guest checks

Use a 24-character payload, giving a 30-byte complete flag. The host checks the wrapper and payload alphabet; the VM checks whether the payload is correct. Do not duplicate the secret comparison as a simple native plaintext check outside the VM.

The virtual machine needs eight unsigned eight-bit registers, an equality flag, a program counter, read-only input bytes and embedded bytecode. Initialize registers to zero. Interpret the program counter as an instruction index.

### 2. Specify the ten instructions

Every instruction is four bytes `[opcode, a, b, c]`. The fourth byte is reserved and must be zero. Arithmetic wraps modulo 256. All opcode values below are hexadecimal.

| Opcode | Mnemonic | Effect |
|---|---|---|
| `11` | LDI | `r[a] = b` |
| `27` | LDIN | `r[a] = payload[b]` |
| `35` | MOV | `r[a] = r[b]` |
| `48` | ADD | `r[a] = (r[a] + r[b]) mod 256` |
| `5C` | XOR | `r[a] = r[a] XOR r[b]` |
| `62` | ROL | rotate `r[a]` left by b bits; b must be 0–7 |
| `79` | CMP | set `equal = (r[a] == r[b])` |
| `83` | JNZ | if not equal, jump to instruction `a | (b << 8)` |
| `96` | JMP | always jump to instruction `a | (b << 8)` |
| `AB` | HALT | return a, with a in {0,1} and b zero |

Register indices must be 0–7. Input indices must fit the supplied payload length. Jump destinations must be valid even if the conditional branch will not be taken. Reject empty code, a byte length not divisible by four, unknown operations, nonzero reserved bytes, falling off the end, and more than 4,096 executed instructions.

### 3. Design a reversible sequence of checks

Start state at `0x6D`. For round i from 0 through 23:

```python
position = (7*i + 5) % 24
key = (0x53 + 29*i) & 0xFF
rotation = (i % 7) + 1
value = ROL8((payload[position] + state) & 0xFF, rotation) ^ key
target[i] = value
state = (state + value + i) & 0xFF
```

Because 7 and 24 are coprime, each input position is used exactly once. The next state depends on the checked transformed value. On a valid execution that value equals the stored target, so the solver can compute the next state without guessing unrecovered input bytes.

### 4. Assemble the bytecode

The organizer's assembler emits one `LDI R0,109`, then twelve instructions per round:

```text
LDIN R1, position
ADD  R1, R0
ROL  R1, rotation
LDI  R2, key
XOR  R1, R2
LDI  R3, target
CMP  R1, R3
JNZ  rejection_instruction
MOV  R4, R1
ADD  R0, R4
LDI  R5, round_increment
ADD  R0, R5
```

Keep a list of the unresolved JNZ instruction positions. After writing all rounds, add a final JMP, `HALT 0`, and `HALT 1`. Patch every rejection jump to instruction 290 and the final unconditional jump to 291. Target 290 is encoded with low byte `0x22` and high byte `0x01`.

The program size is `1 + 24*12 + 3 = 292` instructions, or 1,168 bytes. Generate only that array into `src/R5_data.h`. Do not store the input payload elsewhere in the binary.

### 5. Implement the interpreter

Fetch four bytes, check reserved operands, increment pc, then dispatch on the opcode. A branch overrides pc; HALT returns immediately. Integer promotion in C is handled by explicit casts back to `uint8_t` for additions and the shared rotation helper.

```c
#include "common.h"
#include "R5_data.h"

static int vm_run(const uint8_t *code, size_t size, const uint8_t *payload, size_t length) {
    uint8_t r[8] = {0};
    size_t pc = 0;
    int equal = 0;
    if (!size || size % 4) return 0;
    for (unsigned int steps = 0; steps < 4096; ++steps) {
        if (pc >= size / 4) return 0;
        const uint8_t *ins = code + pc * 4;
        uint8_t op = ins[0], a = ins[1], b = ins[2], c = ins[3];
        if (c) return 0;
        ++pc;
        switch (op) {
            case 0x11:
                if (a >= 8) return 0;
                r[a] = b; break;
            case 0x27:
                if (a >= 8 || b >= length) return 0;
                r[a] = payload[b]; break;
            case 0x35:
                if (a >= 8 || b >= 8) return 0;
                r[a] = r[b]; break;
            case 0x48:
                if (a >= 8 || b >= 8) return 0;
                r[a] = (uint8_t)(r[a] + r[b]); break;
            case 0x5c:
                if (a >= 8 || b >= 8) return 0;
                r[a] ^= r[b]; break;
            case 0x62:
                if (a >= 8 || b >= 8) return 0;
                r[a] = rol8(r[a], b); break;
            case 0x79:
                if (a >= 8 || b >= 8) return 0;
                equal = r[a] == r[b]; break;
            case 0x83:
            case 0x96: {
                size_t target = (size_t)a | ((size_t)b << 8);
                if (target >= size / 4) return 0;
                if (op == 0x96 || !equal) pc = target;
                break;
            }
            case 0xab:
                if (a > 1 || b) return 0;
                return a == 1;
            default: return 0;
        }
    }
    return 0;
}

static int verify_candidate(const uint8_t *s, size_t n) {
    if (!valid_format(s, n, 24)) return 0;
    return vm_run(program, sizeof(program), s + 5, 24);
}

int main(int argc, char **argv) {
    int option = options(argc, argv, "The Last Choice", 0);
    if (option != -1) return option;
    return run_challenge(verify_candidate, "Release authorization accepted. The future is yours to choose.");
}
```


The normal wrapper checks the full flag before passing only its payload to `vm_run`. The success sentence conveys the story result, not the flag.

### 6. Compile and validate a practice copy

```bash
make
sha256sum build/R5-last-choice.elf challenge/R5-last-choice.elf
```


The reference build uses `-O1`, ordinary C dispatch and no packer, anti-debugging or self-modification. The original build used an independent Python emulator to check agreement with native execution. The existing report includes 13,018 VM differential cases and seventeen malformed fixtures, including a loop that must hit the step limit.

## B. Reverse-engineer the released ELF

### 1. Find the interpreter rather than searching for a password

```bash
./challenge/R5-last-choice.elf --help
strings -a -n 3 challenge/R5-last-choice.elf
objdump -d -Mintel challenge/R5-last-choice.elf
objdump -s -j .rodata challenge/R5-last-choice.elf
```

Follow input from the success/failure decision. After the wrapper checks, find a repeated instruction-fetch loop with a small register array and dispatch on one byte. It is interpreting data as an invented program.

The native CPU still executes x86-64 instructions; the guest bytecode is a separate instruction language. Disassembling the bytecode directly as x86-64 will produce meaningless instructions.

### 2. Map opcode behavior from the dispatcher

For each case, write down which operand indexes a register, which is an immediate, and what happens to pc. Distinguish `LDI` from `LDIN`: one loads an immediate byte and the other loads a byte from the candidate.

Pay attention to the equality flag. `JNZ` means the preceding comparison was unequal in this VM; it is not directly reading an x86 flags register from a previous guest addition. Compare your recovered meanings against the private ISA table only after attempting the analysis.

### 3. Find and extract the guest program

The program begins at virtual address `0x402140`, file offset `0x2140`. It is 1,168 bytes long. The first instruction bytes are `11 00 6d 00`: opcode 0x11 loads immediate 0x6D into register 0.

The four-byte stride explains how pc indexes the array. Locate the start through the pointer passed into the dispatch loop, and verify its length from the fetch bounds or call arguments. Do not rely on an unexplained raw-byte signature when the data reference is available.

### 4. Write a small disassembler

Split the extracted bytes into groups of four. Map opcodes to the recovered mnemonics. For jumps combine the low and high operand bytes into an instruction index; render other operands according to their instruction roles.

Compare your result with the [reference bytecode listing](bytecode-disassembly.txt).

Its listing shows operands as decimal numbers without an `R` prefix, so interpretation depends on the opcode. For example, `LDI 2,83` means register 2 receives immediate decimal 83, while `XOR 1,2` means register 1 is XORed with register 2.

The first round decodes to:

```text
0000  LDI  R0, 109
0001  LDIN R1, 5
0002  ADD  R1, R0
0003  ROL  R1, 1
0004  LDI  R2, 83
0005  XOR  R1, R2
0006  LDI  R3, 22
0007  CMP  R1, R3
0008  JNZ  290
0009  MOV  R4, R1
0010  ADD  R0, R4
0011  LDI  R5, 0
0012  ADD  R0, R5
```

Round 1 loads input position 12, rotates by 2, uses key 112, compares with target 175, and adds increment 1 to the state. Continue decoding to confirm the twelve-instruction structure is repeated 24 times.

### 5. Derive the inverse of one round

The forward equation is:

```text
target = ROL8((input_byte + state) mod 256, rotation) XOR key
```

Undo operations in reverse order: XOR with the key, rotate right, then subtract the old state modulo 256:

```text
input_byte = (ROR8(target XOR key, rotation) - state) mod 256
next_state = (state + target + increment) mod 256
```

Use the old state for recovery, then update it. Place the recovered byte at the position named by LDIN, not at the round number.

Work round 0 by hand: target 22 XOR key 83 is 69 (`0x45`). Rotating right once gives 162 (`0xA2`). Subtracting state 109 gives 53, ASCII `5`, at payload position 5. The next state is `109+22+0 = 131`.

For round 1, target 175 XOR key 112 is 223; rotate right twice to get 247, subtract 131 to get 116 (`t`) at payload position 12. The next state wraps to `(131+175+1) mod 256 = 51`.

### 6. Recover all positions and validate

The worked solver below reads each round's position, rotation, key, target and increment from the bytecode. It does not hardcode the secret flag or copy the generator's target list. It asserts that all positions are visited once.

After reconstructing the payload, add the wrapper and test the original ELF. For an extra check, change one payload byte and confirm that the original ELF rejects it. Finding a unique invertible solution follows from visiting each byte once and knowing each round's old state from earlier targets.

## C. Mistakes, evaluation and hints

- Do not treat jump targets as byte offsets; target 290 refers to byte offset 1160 within the bytecode.
- Do not discard the high target byte or confuse decimal listing values with hexadecimal opcodes.
- Do not rotate a 32-bit value when the instruction operates on eight bits.
- Do not update the state before recovering the current byte or append bytes in round order.
- Invalid jumps, nonzero reserved operands and infinite loops must reject safely. Malformed bytecode is tested privately; there is no public bytecode-upload interface.
- Preserve the analytical difficulty. Adding unrelated packing or anti-debugging is outside this mission's design.

Free hint: “The main loop executes instructions stored as data.” Paid hint, 50 points: map the dispatcher's cases and instruction width, then trace how the validation state changes after each comparison.

## Recover and verify with the worked script

This complete example uses the offset established in the walkthrough. It checks the exact release SHA-256 before reading that location, so it will refuse a different binary rather than silently read stale offsets. It reads only the player ELF; no source, generated header, instance configuration, or flag file is used.

```python
#!/usr/bin/env python3
"""Worked solution for the frozen R5 release; no organizer secrets are read."""
import hashlib
from pathlib import Path
import sys

if len(sys.argv) != 2:
    raise SystemExit('Pass the path to the player ELF as the only argument.')
data = Path(sys.argv[1]).read_bytes()
if hashlib.sha256(data).hexdigest() != '0a517d7de2fb006c805873e7a4410ddf4733031b935f7d54e4cbc23caa7497df':
    raise SystemExit('Different ELF build: locate the data again before reusing these offsets.')

code = data[0x2140:0x2140 + 1168]
instructions = [tuple(code[i:i+4]) for i in range(0, len(code), 4)]
assert len(instructions) == 292
assert instructions[0][:2] == (0x11, 0)  # LDI R0, initial_state
state = instructions[0][2]
payload = bytearray(24)
seen = set()
expected_ops = [0x27, 0x48, 0x62, 0x11, 0x5C, 0x11,
                0x79, 0x83, 0x35, 0x48, 0x11, 0x48]

def ror8(value, count):
    return ((value >> count) | (value << (8-count))) & 0xFF

for round_index in range(24):
    start = 1 + 12*round_index
    body = instructions[start:start+12]
    assert [ins[0] for ins in body] == expected_ops
    position = body[0][2]      # LDIN R1, position
    rotation = body[2][2]      # ROL R1, count
    key = body[3][2]           # LDI R2, key
    target = body[5][2]        # LDI R3, expected_value
    increment = body[10][2]    # LDI R5, state_increment
    assert position < 24 and position not in seen
    seen.add(position)
    payload[position] = (ror8(target ^ key, rotation) - state) & 0xFF
    state = (state + target + increment) & 0xFF
assert len(seen) == 24
print((b'DOOM{' + payload + b'}').decode('ascii'))
```


The script is saved as [solve.py](solve.py). The following command pipes its answer into the **original ELF**. `pipefail` catches a failure on either side of the pipe.

```bash
set -o pipefail
python3 solve.py challenge/R5-last-choice.elf | ./challenge/R5-last-choice.elf
```


Expected program output:

```text
Release authorization accepted. The future is yours to choose.
```

The private answer for the frozen release is:

DOOM{bfqvk5xmtu3ntym3o7xfan0e}

Submit the complete case-sensitive answer to the scoreboard. A patched executable printing the success sentence alone does not earn credit.

## Verify your build

1. Run the worked solver on the shipped ELF and check that the answer is accepted.
2. Change one payload byte and check that the modified input is rejected.
3. Compare the shipped file's SHA-256 with the value in the README.
4. Read the [release test notes](TESTING.md) for the original automated checks.
