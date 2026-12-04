# R4 test notes

Automated release-artifact validation passed. Solo-tested; independent difficulty validation pending.

```json
{
  "status": "passed",
  "sha256": "8d300d73f7858d778e1d0d8d5cce3954397321ebdf34c5e3d5f4259af198e3c7",
  "single_byte_substitutions": 5610,
  "random_release_processes": 10000,
  "input_edge_cases": 19,
  "artifact_only_solver": true,
  "plaintext_leak_check": "passed",
  "sanitizers": "ASan + UBSan passed",
  "patched_success": {
    "patch": "verify_candidate returns 1",
    "exit": 0,
    "output": "CONSENT safe-recovery command accepted."
  },
  "runtime_effects": "no network activity or persistent writes observed on successful solve",
  "elapsed_seconds": 12.72,
  "unique_solution_z3": true
}
```
