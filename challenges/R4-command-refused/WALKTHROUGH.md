# R4 — The Command That Must Be Refused

**Creation guide and solve walkthrough • Contains spoilers · Medium · 250 points**

Start with [shared setup](../../docs/setup.md). Artifact: `R4-command-refused.elf`; SHA-256 `8d300d73f7858d778e1d0d8d5cce3954397321ebdf34c5e3d5f4259af198e3c7`.

Story: an old service validator distinguishes between destroying the engine and releasing its captives. Recover the input that selects the safe path.

Learning objective: translate comparisons into byte-sized equations, solve them with a constraint solver, and prove the accepted input is unique. Target solve time: 30–45 minutes, not independently calibrated.

## A. Create the challenge

### 1. Define the unknown bytes

Use a 16-character lowercase-letter/digit payload. The full flag is 22 bytes; check its wrapper separately. All arithmetic constraints operate on payload positions 0–15, corresponding to full-input positions 5–20.

### 2. Build guaranteed-consistent arithmetic targets

Split the payload into four groups of four bytes `(a,b,c,d)`. Generate targets from the selected flag:

```text
t0 = a + 2*b  (mod 256)
t1 = b + 2*c  (mod 256)
t2 = c + 2*d  (mod 256)
t3 = d + 2*a  (mod 256)
```

Do not invent unrelated target values and hope a printable solution exists. Deriving them from a known valid payload guarantees consistency.

### 3. Add cross-group checks

For k=0,1,2,3, generate `payload[k] XOR payload[k+4] XOR payload[k+8] XOR payload[k+12]`. The generated header stores the sixteen arithmetic targets followed by four XOR targets.

These XOR checks connect groups but are redundant for mathematical uniqueness: each four-variable arithmetic system is already invertible modulo 256.

### 4. Implement precise C arithmetic

Cast each addition to `uint8_t` before comparing it with the corresponding target. Accumulate mismatches with OR across all arithmetic and XOR checks. Do not identify individual failed checks in output.

```c
#include "common.h"
#include "R4_data.h"

static int verify_candidate(const uint8_t *s, size_t n) {
    if (!valid_format(s, n, 16)) return 0;
    const uint8_t *p = s + 5;
    uint8_t mismatch = 0;
    for (size_t group = 0; group < 4; ++group) {
        size_t j = group * 4;
        for (size_t k = 0; k < 4; ++k) {
            uint8_t value = (uint8_t)(p[j + k] + 2u * p[j + (k + 1) % 4]);
            mismatch |= (uint8_t)(value ^ rules.targets[j + k]);
        }
    }
    for (size_t k = 0; k < 4; ++k)
        mismatch |= (uint8_t)(p[k] ^ p[4 + k] ^ p[8 + k] ^ p[12 + k] ^ rules.cross[k]);
    return mismatch == 0;
}

int main(int argc, char **argv) {
    int option = options(argc, argv, "The Command That Must Be Refused", 0);
    if (option != -1) return option;
    return run_challenge(verify_candidate, "CONSENT safe-recovery command accepted.");
}
```


### 5. Prove one solution before release

Eliminate variables in the first group. Starting with `a+2b=t0`, substitute `b=t1-2c`, `c=t2-2d`, and `d=t3-2a`. This gives:

```text
-15*a = t0 - 2*t1 + 4*t2 - 8*t3  (mod 256)
```

The coefficient is invertible because `(-15)*17 = -255 = 1 (mod 256)`. Therefore:

```text
a = 17*(t0 - 2*t1 + 4*t2 - 8*t3)  (mod 256)
d = t3 - 2*a                       (mod 256)
c = t2 - 2*d                       (mod 256)
b = t1 - 2*c                       (mod 256)
```

This determines all four bytes uniquely. Repeat for each group. Independently verify the complete validator with Z3, including the alphabet restrictions and cross checks.

### 6. Compile the practice ELF

```bash
make
sha256sum build/R4-command-refused.elf challenge/R4-command-refused.elf
```


Use `-O1` and confirm the table-driven checks remain visible. The generator must emit constants only; never compile a plaintext expected payload for convenience.

## B. Solve the released ELF

### 1. Locate the validation logic

```bash
./challenge/R4-command-refused.elf --help
strings -a -n 3 challenge/R4-command-refused.elf
objdump -d -Mintel challenge/R4-command-refused.elf
objdump -s -j .rodata challenge/R4-command-refused.elf
```

Follow input to the success branch. Separate the prefix/length/alphabet checks from the arithmetic body. Label the pointer advanced five bytes as the payload pointer. Record the four-byte grouping and the wraparound implied by byte-sized results.

A decompiler might promote byte values to larger integer expressions. Confirm where results are truncated before transcribing equations; the intended operation is modulo 256, not unbounded integer equality.

### 2. Extract the targets

The twenty-byte rules struct begins at virtual address `0x402140`, file offset `0x2140`. Its first sixteen bytes are the group targets; the last four are the cross checks.

| Group | t0 | t1 | t2 | t3 |
|---:|---:|---:|---:|---:|
| 0 | 234 | 12 | 208 | 39 |
| 1 | 108 | 104 | 97 | 101 |
| 2 | 72 | 77 | 65 | 61 |
| 3 | 214 | 251 | 70 | 81 |

Cross-group XOR targets, in k order: `24, 30, 22, 94`.

Keep these values as byte values. Decimal versus hexadecimal display is only notation: decimal 234 is hexadecimal EA.

### 3. Translate the comparisons into Z3

Create sixteen `BitVec(..., 8)` variables. Unlike unbounded Z3 integers, eight-bit bit-vectors wrap naturally. Use explicit `UGE` and `ULE` for unsigned alphabet bounds, and `And`/`Or` for Boolean combinations.

For each group, add the four addition equations. Then add the four XOR equations. Restrict each unknown to `a`–`z` or `0`–`9`, matching the native validator.

The Ubuntu 24.04 toolchain includes Z3 4.8.12. Use explicit `And(...)`; do not rely on Boolean `&` operator overloads available in some other versions. The worked script below is compatible with the recorded version.

### 4. Obtain a model and test uniqueness

`solver.check() == sat` means at least one satisfying assignment exists. Read each byte's value from the model and construct the flag wrapper.

Then add a disjunction that says at least one payload byte differs from that full assignment:

```python
solver.add(Or(*[byte != value for byte, value in zip(payload, answer)]))
assert solver.check() == unsat
```

This blocks the entire first solution. Do not instead require every byte to differ; that would fail to rule out alternatives that differ in only one or a few places.

### 5. Cross-check with modular algebra

For group 0, the formula gives `a = 17*(234 - 2*12 + 4*208 - 8*39) mod 256 = 122`, which is ASCII `z`.

Then `d = (39 - 2*122) mod 256 = 51`, `c = (208 - 2*51) mod 256 = 106`, and `b = (12 - 2*106) mod 256 = 56`. The group's input order `(a,b,c,d)` is therefore `z8j3`, not the order in which variables were calculated.

Repeat for the other groups and verify the four XOR targets. This independent derivation helps catch transcription mistakes in a solver.

## C. Builder checks and hints

Require the generated flag to satisfy every comparison, all one-byte mutations to fail, and the second-model check to return `unsat`. The current release's saved report records that uniqueness proof. No hash cracking, dictionary search or enormous brute-force search is required.

Common mistakes are including the `DOOM{` bytes among the sixteen unknowns, using unbounded integers, swapping target order, interpreting byte comparisons as signed, and assembling variables in substitution order rather than original input order.

Free hint: “Treat the comparisons as a system of rules about the input.” Paid hint, 25 points: model payload characters as eight-bit variables; arithmetic wraps modulo 256.

## Recover and verify with the worked script

This complete example uses the offset established in the walkthrough. It checks the exact release SHA-256 before reading that location, so it will refuse a different binary rather than silently read stale offsets. It reads only the player ELF; no source, generated header, instance configuration, or flag file is used.

```python
#!/usr/bin/env python3
"""Worked solution for the frozen R4 release; no organizer secrets are read."""
import hashlib
from pathlib import Path
import sys

if len(sys.argv) != 2:
    raise SystemExit('Pass the path to the player ELF as the only argument.')
data = Path(sys.argv[1]).read_bytes()
if hashlib.sha256(data).hexdigest() != '8d300d73f7858d778e1d0d8d5cce3954397321ebdf34c5e3d5f4259af198e3c7':
    raise SystemExit('Different ELF build: locate the data again before reusing these offsets.')

from z3 import And, BitVec, Or, Solver, UGE, ULE, sat, unsat

raw = data[0x2140:0x2140 + 20]
targets, cross = raw[:16], raw[16:]
payload = [BitVec(f'p{i}', 8) for i in range(16)]
solver = Solver()
for byte in payload:
    solver.add(Or(And(UGE(byte, ord('a')), ULE(byte, ord('z'))),
                  And(UGE(byte, ord('0')), ULE(byte, ord('9')))))
for start in range(0, 16, 4):
    for k in range(4):
        solver.add(payload[start+k] + 2*payload[start+(k+1) % 4] == targets[start+k])
for k in range(4):
    solver.add(payload[k] ^ payload[k+4] ^ payload[k+8] ^ payload[k+12] == cross[k])
assert solver.check() == sat
model = solver.model()
answer = bytes(model.eval(byte).as_long() for byte in payload)
# Exclude the first complete assignment; UNSAT proves there is no second flag.
solver.add(Or(*[byte != value for byte, value in zip(payload, answer)]))
assert solver.check() == unsat
print((b'DOOM{' + answer + b'}').decode('ascii'))
```


The script is saved as [solve.py](solve.py). The following command pipes its answer into the **original ELF**. `pipefail` catches a failure on either side of the pipe.

```bash
set -o pipefail
python3 solve.py challenge/R4-command-refused.elf | ./challenge/R4-command-refused.elf
```


Expected program output:

```text
CONSENT safe-recovery command accepted.
```

The private answer for the frozen release is:

DOOM{z8j3xzwujooip3dq}

Submit the complete case-sensitive answer to the scoreboard. A patched executable printing the success sentence alone does not earn credit.

## Verify your build

1. Run the worked solver on the shipped ELF and check that the answer is accepted.
2. Change one payload byte and check that the modified input is rejected.
3. Compare the shipped file's SHA-256 with the value in the README.
4. Read the [release test notes](TESTING.md) for the original automated checks.
