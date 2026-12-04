# R5 test notes

Automated release-artifact validation passed. Solo-tested; independent difficulty validation pending.

```json
{
  "status": "passed",
  "sha256": "0a517d7de2fb006c805873e7a4410ddf4733031b935f7d54e4cbc23caa7497df",
  "single_byte_substitutions": 7650,
  "random_release_processes": 10000,
  "input_edge_cases": 19,
  "artifact_only_solver": true,
  "plaintext_leak_check": "passed",
  "sanitizers": "ASan + UBSan passed",
  "patched_success": {
    "patch": "verify_candidate returns 1",
    "exit": 0,
    "output": "Release authorization accepted. The future is yours to choose."
  },
  "runtime_effects": "no network activity or persistent writes observed on successful solve",
  "elapsed_seconds": 16.94,
  "differential_cases": 13018,
  "malformed_fixtures": 17,
  "instruction_count": 292,
  "instruction_limit_tested": true
}
```
