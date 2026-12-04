# R3 test notes

Automated release-artifact validation passed. Solo-tested; independent difficulty validation pending.

```json
{
  "status": "passed",
  "sha256": "a6c229692d6e537111b81abd609d4c5320f95b606057330bcd03d851b7889040",
  "single_byte_substitutions": 5610,
  "random_release_processes": 10000,
  "input_edge_cases": 19,
  "artifact_only_solver": true,
  "plaintext_leak_check": "passed",
  "sanitizers": "ASan + UBSan passed",
  "patched_success": {
    "patch": "verify_candidate returns 1",
    "exit": 0,
    "output": "Telemetry verified: the contained realities are inhabited."
  },
  "runtime_effects": "no network activity or persistent writes observed on successful solve",
  "elapsed_seconds": 12.27,
  "rotation_cases": 1792,
  "c_encoder_roundtrips": 10000,
  "permutation_unique": true
}
```
