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
