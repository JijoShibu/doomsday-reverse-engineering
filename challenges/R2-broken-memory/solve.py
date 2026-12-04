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
