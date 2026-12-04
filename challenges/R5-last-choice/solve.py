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
