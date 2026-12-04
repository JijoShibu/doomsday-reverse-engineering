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
