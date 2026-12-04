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
