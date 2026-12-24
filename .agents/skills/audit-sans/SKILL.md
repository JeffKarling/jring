---
name: audit-sans
description: >-
  Runs unit test suites across dual compilers Clang and GCC, standard library deep hardening and runtime sanitizers.
  Use this skill when the user asks to run sanitizers, check for memory leaks, data races or cross-compiler parity.
---

# Runtime sanitizers and dual compiler audit workflow

Use this runbook to catch memory corruption, data races, undefined behavior and toolchain incompatibilities in `jring`.

## Step 1. AddressSanitizer and leak detection

```bash
cmake --workflow --preset Clang_ASan_Verify
cmake --workflow --preset GNU_ASan_Verify
cmake --workflow --preset Clang_LSan_Verify
```

## Step 2. UndefinedBehaviorSanitizer pass

```bash
cmake --workflow --preset Clang_UBSan_Verify
cmake --workflow --preset GNU_UBSan_Verify
```

## Step 3. ThreadSanitizer pass

```bash
cmake --workflow --preset Clang_TSan_Verify
```

ThreadSanitizer validates concurrent producer claims, atomic release and acquire slot stamps, policy updates, and lookbehind replay inside `jring`.

## Step 4. Deep debug and release parity

```bash
cmake --workflow --preset GNU_Custom_Debug_Deep_Verify
cmake --workflow --preset Clang_Custom_Debug_Deep_Verify
cmake --workflow --preset GNU_Default_Release_Verify
cmake --workflow --preset Clang_Default_Release_Verify
```
