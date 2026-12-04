# R3 — The Engine's Heartbeat

**Creation guide and solve walkthrough • Contains spoilers · Medium · 250 points**

Start with [shared setup](../../docs/setup.md). Artifact: `R3-engine-heartbeat.elf`; SHA-256 `a6c229692d6e537111b81abd609d4c5320f95b606057330bcd03d851b7889040`.

Story: a sensor program labels living realities as ordinary power loads. Recover its captured telemetry and decode the real diagnostic message.

Learning objective: reconstruct the order and byte semantics of an encoder, then invert a permutation, rotation and position-dependent addition. Target solve time: 30–45 minutes, not independently calibrated.

## A. Create the challenge

### 1. Specify the plaintext record exactly

Use a 16-character payload and a 22-byte complete flag. Construct the record from ASCII bytes:

```python
record = ('STATUS=INHABITED\nFLAG=' + flag + '\n').encode('ascii').ljust(64, b' ')
assert len(record) == 64
```

The fixed prefix contains 22 bytes. The flag adds 22, its final newline adds one, and nineteen spaces complete the 64-byte record. Do not insert a Windows CRLF into the encoded record; its internal newlines are LF bytes even though the CLI accepts CRLF when reading a candidate.

### 2. Write the reversible encoder

For each original message index i, perform these stages in order:

```python
added = (record[i] + 17*i + 43) & 0xFF
count = (i % 7) + 1
rotated = ((added << count) | (added >> (8-count))) & 0xFF
output[(13*i + 7) % 64] = rotated
```

The first stage is addition modulo 256. The second is an eight-bit rotate-left, not an ordinary left shift: outgoing high bits return at the low end. The third changes where each byte is stored.

Since 13 and 64 are coprime, `(13*i+7) % 64` visits every output location exactly once. Rotation counts run from 1 to 7. The mapping is fully invertible and loses no information.

### 3. Generate only the captured encoded bytes

The private generator applies that encoder to the actual record and writes `static const uint8_t capture[64]` to `src/R3_data.h`. The full expected plaintext record and the flag must not appear as constants in the executable.

### 4. Implement the two runtime modes

`--capture` prints the embedded capture as 128 lowercase hexadecimal digits followed by one newline. It does not decrypt it.

Normal execution checks a candidate flag's format, constructs a record containing that candidate, runs the encoder, and compares all 64 resulting bytes with the stored capture. Thus the encoding routine is present for analysis without shipping the secret plaintext.

```c
#include "common.h"
#include "R3_data.h"

static void encode_record(const uint8_t message[64], uint8_t output[64]) {
    for (size_t i = 0; i < 64; ++i) {
        uint8_t added = (uint8_t)(message[i] + 17u * i + 43u);
        uint8_t rotated = rol8(added, (unsigned int)(i % 7) + 1u);
        output[(13 * i + 7) % 64] = rotated;
    }
}

static int verify_candidate(const uint8_t *s, size_t n) {
    if (!valid_format(s, n, 16)) return 0;
    const char prefix[] = "STATUS=INHABITED\nFLAG=";
    uint8_t record[64], output[64];
    memset(record, ' ', sizeof(record));
    memcpy(record, prefix, sizeof(prefix) - 1);
    memcpy(record + sizeof(prefix) - 1, s, n);
    record[sizeof(prefix) - 1 + n] = '\n';
    encode_record(record, output);
    uint8_t mismatch = 0;
    for (size_t i = 0; i < 64; ++i) mismatch |= (uint8_t)(output[i] ^ capture[i]);
    return mismatch == 0;
}

int main(int argc, char **argv) {
    if (argc == 2 && !strcmp(argv[1], "--capture")) {
        for (size_t i = 0; i < sizeof(capture); ++i) printf("%02x", (unsigned int)capture[i]);
        putchar('\n');
        return 0;
    }
    int option = options(argc, argv, "The Engine's Heartbeat", 1);
    if (option != -1) return option;
    return run_challenge(verify_candidate, "Telemetry verified: the contained realities are inhabited.");
}
```


### 5. Compile and inspect a private copy

```bash
make
sha256sum build/R3-engine-heartbeat.elf challenge/R3-engine-heartbeat.elf
```


Compile at `-O1`. Inspect the candidate-validation path to ensure the encoder remains understandable. The capture, transformation and usage information must all fit within this one ELF; do not introduce a required companion file.

## B. Solve the released ELF

### 1. Obtain the capture

From this challenge folder:

```bash
file challenge/R3-engine-heartbeat.elf
./challenge/R3-engine-heartbeat.elf --help
./challenge/R3-engine-heartbeat.elf --capture
readelf -SW challenge/R3-engine-heartbeat.elf
objdump -d -Mintel challenge/R3-engine-heartbeat.elf
```

The captured hex is:

```text
32d02609197863fcf461b96324acdbcf847679e84267052a9b18fac38c2b75061674d7102997b638b8d69afb50b42b042e3508d2f26e0ebd1a29f49860bceb21
```

Decode hex pairs into 64 bytes before applying arithmetic. Treating the 128 printable hex characters as the encoded bytes doubles the length and produces nonsense.

### 2. Find and describe the encoder

Follow the normal candidate-validation path from the success/failure branch. It builds a space-padded record, transforms each byte, and compares the result to a fixed 64-byte array. Ghidra may express rotations using shifts and OR, and multiplication by small constants using additions or address arithmetic.

Write a table before writing a solver:

| Stage | Forward operation | Inverse |
|---|---|---|
| Addition | `(byte + 17*i + 43) mod 256` | subtract `17*i+43` modulo 256 |
| Rotation | rotate left by `(i%7)+1` within 8 bits | rotate right by the same count |
| Position | write at `(13*i+7)%64` | read from that location for original index i |

Data is recovered in reverse stage order. In particular, subtraction occurs after undoing the rotation; the addition constant itself must not be rotated.

### 3. Invert the placement

For every original index i, read `capture[(13*i+7)%64]`. This directly undoes placement without a separate inverse-permutation table.

Alternatively, when iterating over output index j, original index `i = 5*(j-7) mod 64`, because `13*5 = 65 = 1 mod 64`. Either formulation is valid, but do not mix their index conventions.

The embedded capture begins at virtual address `0x4021a0`, file offset `0x21a0`. The worked script extracts from the ELF directly; using `--capture` and `bytes.fromhex(...)` is an equivalent source of bytes.

### 4. Undo rotation and addition

For a byte value v and count r:

```python
unrotated = ((v >> r) | (v << (8-r))) & 0xFF
original = (unrotated - 17*i - 43) & 0xFF
```

The mask is essential in Python because integers have arbitrary precision and negative subtraction does not wrap to eight bits automatically.

Work the first character by hand: i=0 maps to output position 7, where the capture contains `0xFC`. Rotating right by one gives `0x7E`. Subtracting 43 gives `0x53`, ASCII `S`, the first character of `STATUS`. This checks the operation order with a concrete byte.

### 5. Parse the reconstructed record

You should recover the `STATUS=INHABITED` line, a `FLAG=` line and trailing spaces. The status supplies the narrative discovery; the flag value on the second line is the submission. Do not submit the whole record, the `FLAG=` label or padding.

The final worked solver below prints only the flag so its output can be piped into normal validation.

## C. Builder checks, common errors and hints

- Test that all 64 positions are used once and that all 256 byte values round-trip through each used rotation.
- Compare the C encoder with an independently written Python inverse across random 64-byte records.
- Confirm that `--capture` returns exactly 128 lowercase hex digits plus a newline and normal mode accepts the actual flag.
- The saved release tests cover 1,792 byte/rotation combinations and 10,000 C-encoder/Python-decoder round trips.
- Common errors include inverting arithmetic before rotation, using a 32-bit rotate, confusing encoded record length with flag length, or mixing file offsets and virtual addresses.

Free hint: “Record the order of operations before trying to undo them.” Paid hint, 25 points: locate where each original position lands, rotate that byte right, then subtract the position-dependent addition modulo 256.

## Recover and verify with the worked script

This complete example uses the offset established in the walkthrough. It checks the exact release SHA-256 before reading that location, so it will refuse a different binary rather than silently read stale offsets. It reads only the player ELF; no source, generated header, instance configuration, or flag file is used.

```python
#!/usr/bin/env python3
"""Worked solution for the frozen R3 release; no organizer secrets are read."""
import hashlib
from pathlib import Path
import sys

if len(sys.argv) != 2:
    raise SystemExit('Pass the path to the player ELF as the only argument.')
data = Path(sys.argv[1]).read_bytes()
if hashlib.sha256(data).hexdigest() != 'a6c229692d6e537111b81abd609d4c5320f95b606057330bcd03d851b7889040':
    raise SystemExit('Different ELF build: locate the data again before reusing these offsets.')

captured = data[0x21a0:0x21a0 + 64]

def ror8(value, count):
    return ((value >> count) | (value << (8-count))) & 0xFF

message = bytearray(64)
for i in range(64):
    destination = (13*i + 7) % 64
    rotated = captured[destination]
    added = ror8(rotated, (i % 7) + 1)
    message[i] = (added - 17*i - 43) & 0xFF
assert message.startswith(b'STATUS=INHABITED\nFLAG=')
recovered = bytes(message).splitlines()[1].removeprefix(b'FLAG=')
assert len(recovered) == 22 and recovered.endswith(b'}')
print(recovered.decode('ascii'))
```


The script is saved as [solve.py](solve.py). The following command pipes its answer into the **original ELF**. `pipefail` catches a failure on either side of the pipe.

```bash
set -o pipefail
python3 solve.py challenge/R3-engine-heartbeat.elf | ./challenge/R3-engine-heartbeat.elf
```


Expected program output:

```text
Telemetry verified: the contained realities are inhabited.
```

The private answer for the frozen release is:

DOOM{wbtluvo4oaw5ol5v}

Submit the complete case-sensitive answer to the scoreboard. A patched executable printing the success sentence alone does not earn credit.

## Verify your build

1. Run the worked solver on the shipped ELF and check that the answer is accepted.
2. Change one payload byte and check that the modified input is rejected.
3. Compare the shipped file's SHA-256 with the value in the README.
4. Read the [release test notes](TESTING.md) for the original automated checks.
