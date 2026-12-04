# R2 test notes

Automated release-artifact validation passed. Solo-tested; independent difficulty validation pending.

```json
{
  "status": "passed",
  "sha256": "e07bda2ec5d5c4d3963ed5d90b543840d2d7a12383f4385c6e067fa7919f3eed",
  "single_byte_substitutions": 7650,
  "random_release_processes": 10000,
  "input_edge_cases": 19,
  "artifact_only_solver": true,
  "plaintext_leak_check": "passed",
  "sanitizers": "ASan + UBSan passed",
  "patched_success": {
    "patch": "verify_candidate returns 1",
    "exit": 0,
    "output": "BLACKSPIRE service route authenticated."
  },
  "runtime_effects": "no network activity or persistent writes observed on successful solve",
  "elapsed_seconds": 13.18,
  "gdb_recovery": true
}
```
