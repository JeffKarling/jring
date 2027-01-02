# jring

[![CI](https://github.com/JeffKarling/jring/actions/workflows/ci.yml/badge.svg)](https://github.com/JeffKarling/jring/actions/workflows/ci.yml)
[![Documentation](https://github.com/JeffKarling/jring/actions/workflows/docs.yml/badge.svg)](https://github.com/JeffKarling/jring/actions/workflows/docs.yml)
[![CodeQL](https://github.com/JeffKarling/jring/actions/workflows/codeql.yml/badge.svg)](https://github.com/JeffKarling/jring/actions/workflows/codeql.yml)
[![OpenSSF Scorecard](https://api.securityscorecards.dev/projects/github.com/JeffKarling/jring/badge)](https://securityscorecards.dev/viewer/?uri=github.com/JeffKarling/jring)
[![C++20](https://img.shields.io/badge/C%2B%2B-20-blue.svg)](https://en.cppreference.com/w/cpp/20)
[![C++23](https://img.shields.io/badge/C%2B%2B-23-blue.svg)](https://en.cppreference.com/w/cpp/23)
[![License](https://img.shields.io/badge/License-MIT--0-green.svg)](LICENSE)

`jring` is a standalone shared library that provides a zero allocation flight recorder frontend for Linux `systemd-journald`. It started as the internal `journal` component inside [Target Layout Extended](https://github.com/JeffKarling/Target_Layout_Extended) and was extracted into a focused reusable library with a smaller public API.

## Design principles

**Shared process state.** `jring` builds and installs as `libjring.so` with hidden default symbol visibility and an explicit `JRING_API` export macro. Linking against a shared library ensures every binary and plugin in a process shares one `constinit` ring buffer, one background consumer thread named `jring-consumer`, and one active runtime policy.

**Zero heap allocation on the producer path.** Producer calls claim a slot in the preallocated 2048 record ring buffer using a single atomic increment. They write a raw hardware timestamp, source location pointers from `std::source_location`, and raw text or binary bytes into preallocated slot words without formatting or heap allocation.

**Flight recorder defaults.** By default, `debug` records stay inside the ring buffer with zero `systemd-journald` I/O traffic. When a record at or above `lookbehind_trigger` arrives, the consumer flushes skipped recent history ahead of the fault with `LOG_LOOKBEHIND=1`.

**Structured catalog boundary handling.** `jring::catalog_exception` and `jring::catch_boundary_exception` implement a centralized Lippincott handler that freezes binary stack traces at the throw point and emits structured `MESSAGE_ID` records compatible with `journalctl -x`.

**Replaceable sinks for testing.** `jring::set_record_sink`, `jring::reset_record_sink`, and `jring::drop_history` are exported directly in namespace `jring` so downstream unit tests can capture emitted records without touching `systemd-journald`.

## Building and installing

Requirements are Linux, CMake 4.3 or newer, Ninja, GCC or Clang with C++23 support, and `libsystemd` development headers. Building tests and benchmarks also requires `gtest` and Google Benchmark.

```bash
cmake --preset GNU_Default_Release
cmake --build --preset GNU_Default_Release
ctest --preset GNU_Default_Release_Test
sudo cmake --install build/GNU_Default_Release --prefix /usr/local
printf '/usr/local/lib64\n/usr/local/lib\n' | sudo tee /etc/ld.so.conf.d/jring.conf >/dev/null
sudo ldconfig
```

Writing `/etc/ld.so.conf.d/jring.conf` ensures `ldconfig` indexes `/usr/local/lib64` on distributions such as Fedora that do not search `/usr/local` by default.

Use `Clang_Default_Release` or `GNU_Custom_Release` for Clang or hardware tuned builds. Debug builds attach the `_debug` postfix so both `libjring.so` and `libjring_debug.so` can coexist in the same prefix, with `jring.pc` generated to match the active configuration.

## Consuming jring from CMake

```cmake
find_package(jring CONFIG REQUIRED)
target_link_libraries(my_target PRIVATE jring::jring)
```

Include the single public header using angle brackets.

```cpp
#include <jring/jring.hpp>

int main() {
    jring::log(jring::severity::info, jring::message{"service started"});
    return jring::flush() ? 0 : 1;
}
```

## Installed artifacts

The install tree contains `<jring/jring.hpp>`, `libjring.so` with `SONAME libjring.so.1`, CMake config package files under `cmake/jring/`, `pkgconfig/jring.pc`, `lib/systemd/catalog/jring.catalog`, and `LICENSE`.

## Documentation

Visit the [documentation site](https://jeffkarling.github.io/jring/) or browse the files directly.

- [Overview](documentation/index.md)
- [Understanding journald](documentation/journald.md)
- [Developer guide](documentation/developer_guide.md)
- [Performance and architecture comparison](documentation/performance_comparison.md)
- [Security policy](SECURITY.md)

## License

Licensed under [MIT-0](LICENSE).
