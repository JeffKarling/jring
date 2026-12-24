---
name: performance
description: >-
  Benchmarks hot paths in jring using Google Benchmark.
  Use this skill when the user asks to optimize, speed up, or benchmark jring.
---

# Performance benchmarking workflow

## Step 1. Measure baseline

```bash
cmake --preset GNU_Custom_Release
cmake --build --preset GNU_Custom_Release --target jringBENCH_run
```

Record items per second and latency for `BM_ProducerDebugTextOnly`, `BM_ProducerDebugTextAndBinary`, `BM_ProducerInfoEmitted`, and `BM_ProducerCatalogExceptionBoundary`.

## Step 2. Verify correctness after edits

Run `audit-sans` or at minimum the custom debug tests across both GCC and Clang before trusting new benchmark numbers.

## Step 3. Compare after metrics

Re-run `jringBENCH_run` under the same release preset and verify there are no regressions.
