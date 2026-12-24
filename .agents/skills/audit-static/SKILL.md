---
name: audit-static
description: >-
  Runs compile-time static analysis, Clang-Tidy checks, Cppcheck scans and Include-What-You-Use header hygiene.
  Use this skill when the user asks to run static analysis, check code quality or audit header includes.
---

# Static analysis and header hygiene workflow

Use this runbook to audit `jring` before pushing changes.

## Step 1. Format and include hygiene checks

```bash
gersemi --check --diff CMakeLists.txt cmake/ targets/
grep -rn '#include "' targets/ && exit 1 || true
```

## Step 2. Run Clang-Tidy

```bash
cmake --preset Clang_Tidy
cmake --build --preset Clang_Tidy
```

## Step 3. Run GCC strict warnings and Cppcheck

```bash
cmake --preset GNU_Custom_Debug -DENABLE_WARNING_AS_ERROR=ON -DENABLE_CPPCHECK=ON
cmake --build --preset GNU_Custom_Debug
```

## Step 4. Run Clang strict warnings and Include-What-You-Use

```bash
cmake --preset Clang_Custom_Debug -DENABLE_WARNING_AS_ERROR=ON -DENABLE_IWYU=ON
cmake --build --preset Clang_Custom_Debug
```
