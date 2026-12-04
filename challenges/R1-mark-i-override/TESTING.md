# R1 test notes

Automated release-artifact validation passed. Solo-tested; independent difficulty validation pending.

```json
{
  "status": "passed",
  "sha256": "3960b55f4567bfd88acea432589fc5616fa23be4020d67381fdaae293f132eea",
  "single_byte_substitutions": 5610,
  "random_release_processes": 10000,
  "input_edge_cases": 19,
  "artifact_only_solver": true,
  "plaintext_leak_check": "passed",
  "sanitizers": "ASan + UBSan passed",
  "patched_success": {
    "patch": "verify_candidate returns 1",
    "exit": 0,
    "output": "Maintenance drone override accepted."
  },
  "runtime_effects": "no network activity or persistent writes observed on successful solve",
  "elapsed_seconds": 12.45
}
```
