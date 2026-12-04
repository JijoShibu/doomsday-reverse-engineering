# R2 — The Doombot's Broken Memory

**Creation guide and solve walkthrough • Contains spoilers · Easy · 100 points**

Start with [shared setup](../../docs/setup.md). Artifact: `R2-broken-memory.elf`; SHA-256 `e07bda2ec5d5c4d3963ed5d90b543840d2d7a12383f4385c6e067fa7919f3eed`.

Story: a damaged Doombot remembers a route into BLACKSPIRE, but its diagnostic tool assembles the route key in the wrong-looking order. Recover the original key.

Learning objective: distinguish storage order from reconstruction order, follow indexed data references, and optionally recover a runtime buffer with GDB. Target solve time: 10–20 minutes, not independently calibrated.

## A. Create the challenge

### 1. Choose a payload with distinct chunks

Generate a 24-character lowercase-letter/digit payload. Split it into eight three-character chunks. Regenerate the payload if any two chunks are identical; distinct fragments make the indexing easy to verify. Adding the wrapper produces a 30-byte flag.

### 2. Shuffle the stored chunks reproducibly

Use the saved private seed with `random.Random(seed)`. Shuffle logical indices 0–7 and reject an unchanged list. Place the chunks in that shuffled order.

Construct the inverse mapping that tells the executable where to find each logical chunk:

```python
stored_fragments = [chunks[index] for index in permutation]
order = [permutation.index(logical_index) for logical_index in range(8)]
```

The storage permutation and reconstruction order are not generally the same list.

### 3. Generate a compact data structure

Write a struct containing `char fragments[8][4]` followed by `uint8_t order[8]` into `src/R2_data.h`. Each three-character string has a NUL terminator, hence four bytes per stored entry. The struct contains 32 fragment bytes plus eight order bytes.

Keep the complete flag out of static data. The separate wrapper and readable fragments are deliberate clues, not accidental leaks.

### 4. Reconstruct only when validating input

Check the candidate format and length. Create a 30-byte buffer, copy `DOOM{`, then copy three bytes from `fragments[order[i]]` for every logical position. Place the closing brace at index 29 and compare all 30 bytes with `memcmp`.

This expected-value buffer is not NUL-terminated. Use a length-based comparison, not `strcmp`. A runtime debugger can recover it; that is a supported alternate solve path.

```c
#include "common.h"
#include "R2_data.h"

static int verify_candidate(const uint8_t *s, size_t n) {
    if (!valid_format(s, n, 24)) return 0;
    uint8_t expected[30];
    memcpy(expected, "DOOM{", 5);
    for (size_t i = 0; i < 8; ++i)
        memcpy(expected + 5 + i * 3, memory.fragments[memory.order[i]], 3);
    expected[29] = '}';
    return memcmp(s, expected, sizeof(expected)) == 0;
}

int main(int argc, char **argv) {
    int option = options(argc, argv, "The Doombot's Broken Memory", 0);
    if (option != -1) return option;
    return run_challenge(verify_candidate, "BLACKSPIRE service route authenticated.");
}
```


### 5. Compile at the easy optimization level

```bash
make
sha256sum build/R2-broken-memory.elf challenge/R2-broken-memory.elf
```


Compare the two hashes after building. A different toolchain may produce different bytes. The worked solver targets the shipped ELF in `challenge/`.

## B. Static solve walkthrough

### 1. Inspect strings and the file layout

```bash
file challenge/R2-broken-memory.elf
strings -a -n 3 challenge/R2-broken-memory.elf
readelf -SW challenge/R2-broken-memory.elf
objdump -s -j .rodata challenge/R2-broken-memory.elf
objdump -d -Mintel challenge/R2-broken-memory.elf
```

Use `-n 3`: the default `strings` minimum length can hide the three-character fragments. A fragment list alone is not enough to know the intended order. Find its cross-references and the loop that copies bytes into a candidate-sized buffer.

### 2. Interpret the indexing arithmetic

In this release, code at `0x4015be` references the order table at `0x402180`. The value read there is multiplied by four (`shl rax,0x2`), and code at `0x4015d0` uses `0x402160` as the fragment-array base. Four is the stored slot width; only three bytes from each slot are copied into the result.

The whole struct begins at virtual address `0x402160`, file offset `0x2160`. The order table begins 32 bytes later.

### 3. Record the two arrays

| Stored index | Fragment |
|---:|---|
| 0 | `78u` |
| 1 | `16p` |
| 2 | `81w` |
| 3 | `tvq` |
| 4 | `1mu` |
| 5 | `eom` |
| 6 | `9sd` |
| 7 | `d9x` |

The index list is `0, 6, 5, 4, 1, 3, 2, 7`. The first two logical chunks are therefore storage entry 0 followed by storage entry 6. Continue the same lookup for all eight entries, concatenate three bytes per entry, and add the wrapper.

Do not concatenate the table's NUL terminators. Do not sort the fragments alphabetically or assume the order in `strings` is meaningful.

## C. Alternative debugger walkthrough

### 1. Supply a well-formed but incorrect candidate

Run in this challenge folder:

```bash
mkdir -p build
python3 -c "print('DOOM{' + 'a'*24 + '}')" > build/R2-input.txt
gdb -q challenge/R2-broken-memory.elf
```

### 2. Break at the length-based comparison

At the GDB prompt:

```gdb
set pagination off
set breakpoint pending on
break memcmp if $rdx == 30
run < build/R2-input.txt
x/30cb $rsi
dump binary memory build/R2-expected.bin $rsi $rsi+30
quit
```

The Linux x86-64 System V calling convention puts `memcmp`'s first pointer in RDI, second pointer in RSI, and byte count in RDX. This program supplies the candidate first and reconstructed expected buffer second, so RSI is the buffer to inspect. Confirm that ordering in the call site rather than assuming it for unrelated programs.

The `RDX == 30` condition skips the five-byte prefix comparison. GDB may stop inside an optimized libc implementation rather than at a function labelled `memcmp`; the arguments at entry still identify the desired buffer.

Use `x/30cb`, not `x/s`: the buffer is exactly thirty bytes and has no guaranteed NUL terminator.

### 3. Read and verify the recovered bytes

```bash
python3 -c "from pathlib import Path; print(Path('build/R2-expected.bin').read_bytes().decode('ascii'))"
./challenge/R2-broken-memory.elf < build/R2-expected.bin
```

If GDB is restricted in your environment, use the static solution below.

This debugger path was exercised in the existing release tests. The static worked solver below provides a second route.

## D. Builder checks and hints

Verify eight distinct fragments, a complete 0–7 index permutation, incorrect raw storage order, no full flag in file bytes, successful static recovery, and successful runtime-buffer recovery. Both analysis methods are valid competition solves.

Free hint: “The fragments are readable. The program tells you their order.” Paid hint, 10 points: follow the index array used by the reconstruction loop; storage order is not necessarily output order.

## Recover and verify with the worked script

This complete example uses the offset established in the walkthrough. It checks the exact release SHA-256 before reading that location, so it will refuse a different binary rather than silently read stale offsets. It reads only the player ELF; no source, generated header, instance configuration, or flag file is used.

```python
#!/usr/bin/env python3
"""Worked solution for the frozen R2 release; no organizer secrets are read."""
import hashlib
from pathlib import Path
import sys

if len(sys.argv) != 2:
    raise SystemExit('Pass the path to the player ELF as the only argument.')
data = Path(sys.argv[1]).read_bytes()
if hashlib.sha256(data).hexdigest() != 'e07bda2ec5d5c4d3963ed5d90b543840d2d7a12383f4385c6e067fa7919f3eed':
    raise SystemExit('Different ELF build: locate the data again before reusing these offsets.')

base = 0x2160
# Three characters plus one NUL per stored fragment: four bytes per slot.
fragments = [data[base + 4*i:base + 4*i + 3] for i in range(8)]
order = data[base + 32:base + 40]
assert sorted(order) == list(range(8))
recovered = b'DOOM{' + b''.join(fragments[index] for index in order) + b'}'
print(recovered.decode('ascii'))
```


The script is saved as [solve.py](solve.py). The following command pipes its answer into the **original ELF**. `pipefail` catches a failure on either side of the pipe.

```bash
set -o pipefail
python3 solve.py challenge/R2-broken-memory.elf | ./challenge/R2-broken-memory.elf
```


Expected program output:

```text
BLACKSPIRE service route authenticated.
```

The private answer for the frozen release is:

DOOM{78u9sdeom1mu16ptvq81wd9x}

Submit the complete case-sensitive answer to the scoreboard. A patched executable printing the success sentence alone does not earn credit.

## Verify your build

1. Run the worked solver on the shipped ELF and check that the answer is accepted.
2. Change one payload byte and check that the modified input is rejected.
3. Compare the shipped file's SHA-256 with the value in the README.
4. Read the [release test notes](TESTING.md) for the original automated checks.
