# R1 — Mark I Override

**Creation guide and solve walkthrough • Contains spoilers · Easy · 100 points**

Start with [shared setup](../../docs/setup.md). This guide describes `R1-mark-i-override.elf`, SHA-256 `3960b55f4567bfd88acea432589fc5616fa23be4020d67381fdaae293f132eea`.

Story: a captured maintenance drone still contains its original Stark override. Recover the accepted command from its diagnostic program.

Learning objective: locate a byte comparison, identify a fixed XOR key, extract the encoded bytes and invert the operation. Intended solve time: 10–20 minutes for the relevant audience; this is not an independent playtest result.

## A. Create the challenge

### 1. Define the accepted input

Choose a 16-character payload using lowercase letters and digits, then add `DOOM{` and `}`. The whole flag is 22 bytes. The event instance already exists privately; reproduce it by reading `instance.json`, not choosing a replacement.

### 2. Encode the flag during generation

To generate the header, encode the full ASCII flag by applying XOR with `0x5A` to every byte:

```python
encoded = bytes(value ^ 0x5A for value in flag.encode('ascii'))
```

Write the resulting values as `static const uint8_t encoded[22]` into `src/R1_data.h`. Do not include the plaintext flag in the C source, success string, help text, or comments compiled into debug metadata.

XOR changes the bits selected by the key. Its useful property here is `(x XOR k) XOR k = x`. For example, ASCII `D` is `0x44`; `0x44 XOR 0x5A = 0x1E`, and applying `0x5A` to `0x1E` restores `0x44`.

### 3. Implement the comparison

Check the format before indexing any bytes. For each candidate position compute `candidate[i] XOR 0x5A XOR encoded[i]`, then OR that difference into a mismatch byte. Accept only when the accumulated value is zero.

The validator never needs to reconstruct the expected plaintext flag. It transforms the player's input instead. That makes this a small analysis task rather than a trivial dump of a prebuilt expected string.

### 4. Add ordinary program entry and messages

Use the shared helpers for bounded input, options and result printing. The complete mission source is:

```c
#include "common.h"
#include "R1_data.h"

static int verify_candidate(const uint8_t *s, size_t n) {
    if (!valid_format(s, n, 16)) return 0;
    uint8_t mismatch = 0;
    for (size_t i = 0; i < sizeof(encoded); ++i)
        mismatch |= (uint8_t)((s[i] ^ 0x5au) ^ encoded[i]);
    return mismatch == 0;
}

int main(int argc, char **argv) {
    int option = options(argc, argv, "Mark I Override", 0);
    if (option != -1) return option;
    return run_challenge(verify_candidate, "Maintenance drone override accepted.");
}
```


### 5. Compile a private practice copy

Run from this challenge folder. The included generated header holds the frozen constants. The build writes to `build/`.

```bash
make
sha256sum build/R1-mark-i-override.elf challenge/R1-mark-i-override.elf
```


Compare the two hashes after building. A different toolchain may produce different bytes. The worked solver targets the shipped ELF in `challenge/`.

### 6. Review the intended difficulty

Keep one direct loop, one fixed key and one array. Do not add extra encodings, fake tables, packing or anti-debugging. Compile at `-O0` so beginners can recognize byte access and comparison. `strings` must not show the complete flag.

## B. Solve the released ELF

### 1. Triage the file

```bash
file challenge/R1-mark-i-override.elf
sha256sum challenge/R1-mark-i-override.elf
./challenge/R1-mark-i-override.elf --help
strings -a -n 3 challenge/R1-mark-i-override.elf
objdump -d -Mintel challenge/R1-mark-i-override.elf
```

The strings identify the program and its result messages but do not reveal the complete flag. Follow the branch selecting the success message backwards to the candidate check. In a decompiler, this appears as a format check followed by a loop over 22 bytes; the original function name is absent.

### 2. Recognize XOR and the comparison array

In this release, the loop contains the following relevant assembly observations:

```text
0x401588: add rax, 0x402150   ; address of stored byte i
0x401591: xor eax, edx        ; combine stored and candidate bytes
0x401593: xor eax, 0x5a       ; fixed XOR key
0x401596: or  BYTE PTR [...], al
```

The compiler combines the two XOR operations in an equivalent order. Follow the operands rather than requiring assembly to look exactly like the source. The final OR accumulates differences: all must be zero for acceptance.

### 3. Extract exactly 22 bytes

The encoded array is at virtual address `0x402150`, file offset `0x2150`. Use the section mapping described in shared setup to derive this file offset.

```bash
readelf -SW challenge/R1-mark-i-override.elf
objdump -s -j .rodata challenge/R1-mark-i-override.elf
```

The bytes are:

```text
1e 15 15 17 21 6a 36 33 62 62 37 2c 3f 30 31 23 3e 6b 20 6d 35 27
```

Check the first five inversions: `1e 15 15 17 21` XOR `5a` gives `44 4f 4f 4d 7b`, which is `DOOM{`. This confirms both the location and operation before decoding the remaining bytes.

### 4. Recover the input

XOR every extracted byte with `0x5A`. Interpret the result as ASCII, preserve its exact case, and submit the entire 22-byte string. The runnable implementation and verification command appear below.

Common mistakes: extracting hexadecimal text instead of decoding byte values; reading a virtual address as a file offset; forgetting that the wrapper is encoded too; or changing the key in only the generator or validator.

### 5. Configure hints and completion

Free hint: “Applying the same XOR operation twice restores the original byte.” Paid hint, 10 points: identify the stored array and the constant used before comparison, then XOR every byte with that constant.

Completion means the recovered flag succeeds on the unmodified ELF and exact scoreboard matcher. It does not mean forcing the success message with a patched branch.

## Recover and verify with the worked script

This complete example uses the offset established in the walkthrough. It checks the exact release SHA-256 before reading that location, so it will refuse a different binary rather than silently read stale offsets. It reads only the player ELF; no source, generated header, instance configuration, or flag file is used.

```python
#!/usr/bin/env python3
"""Worked solution for the frozen R1 release; no organizer secrets are read."""
import hashlib
from pathlib import Path
import sys

if len(sys.argv) != 2:
    raise SystemExit('Pass the path to the player ELF as the only argument.')
data = Path(sys.argv[1]).read_bytes()
if hashlib.sha256(data).hexdigest() != '3960b55f4567bfd88acea432589fc5616fa23be4020d67381fdaae293f132eea':
    raise SystemExit('Different ELF build: locate the data again before reusing these offsets.')

# The analysis locates a 22-byte XOR-obfuscated array at this file offset.
encoded = data[0x2150:0x2150 + 22]
recovered = bytes(value ^ 0x5A for value in encoded)
assert recovered.startswith(b'DOOM{') and recovered.endswith(b'}')
print(recovered.decode('ascii'))
```


The script is saved as [solve.py](solve.py). The following command pipes its answer into the **original ELF**. `pipefail` catches a failure on either side of the pipe.

```bash
set -o pipefail
python3 solve.py challenge/R1-mark-i-override.elf | ./challenge/R1-mark-i-override.elf
```


Expected program output:

```text
Maintenance drone override accepted.
```

The private answer for the frozen release is:

DOOM{0li88mvejkyd1z7o}

Submit the complete case-sensitive answer to the scoreboard. A patched executable printing the success sentence alone does not earn credit.

## Verify your build

1. Run the worked solver on the shipped ELF and check that the answer is accepted.
2. Change one payload byte and check that the modified input is rejected.
3. Compare the shipped file's SHA-256 with the value in the README.
4. Read the [release test notes](TESTING.md) for the original automated checks.
