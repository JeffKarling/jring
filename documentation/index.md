# jring

`jring` is a standalone C++ shared library that gives Linux applications full access to [systemd-journald](https://www.freedesktop.org/software/systemd/man/latest/systemd-journald.service.html) without paying synchronous logging costs on the hot path. It started inside [Target Layout Extended](https://github.com/JeffKarling/Target_Layout_Extended) and was extracted into a small, reusable shared library with an explicit public contract.

## Why jring exists

Modern Linux systems already include a structured binary logging daemon and indexed queries through `journalctl`. They also provide kernel verified identity metadata and self documenting message catalogs. Yet many C++ teams still hesitate to call native `journald` APIs directly.

Calling [sd_journal_sendv](https://www.freedesktop.org/software/systemd/man/latest/sd_journal_print.html) on a producer thread forces synchronous socket IPC into latency sensitive code. Falling back to a plain text pipe such as [sd_journal_stream_fd](https://www.freedesktop.org/software/systemd/man/latest/sd_journal_stream_fd.html) gives up structured fields, binary payloads, and catalog integration. Emitting verbose `debug` logs directly to the daemon also floods the socket and risks rate limiting right when you need diagnostics most.

`jring` resolves that tension by strictly separating log production from log consumption. Producers copy raw timestamps and payload bytes into a static ring buffer in tens of nanoseconds. A background consumer thread handles all formatting, policy filtering, and `sd_journal_sendv` calls outside your application's critical path.

## Why teams choose jring

**Full native journald fidelity at ring buffer speed.** Keep structured fields, binary payloads, and [message catalog](https://systemd.io/CATALOGS/) entries without stalling calling threads on synchronous socket IPC. Source locations from `std::source_location` travel alongside every event.

**Zero heap allocation on the producer path.** Callers claim a slot with a single atomic increment and copy a raw hardware timestamp, source location pointers from `std::source_location`, and raw text or binary bytes without formatting or heap allocation.

**Flight recorder defaults.** High volume `debug` records stay inside the ring buffer with zero `systemd-journald` traffic during normal operation. When a fault at or above `lookbehind_trigger` arrives, skipped recent history flushes ahead of the fault with `LOG_LOOKBEHIND=1`.

**One consistent view across the entire process.** Linking against `libjring.so` guarantees every binary and plugin in a process shares one `constinit` 2048 slot ring buffer, one background consumer thread named `jring-consumer`, and one active runtime policy.

**Structured boundary handling.** `jring::catalog_exception` and `jring::catch_boundary_exception` provide a centralized Lippincott handler that freezes binary stack traces before unwinding and emits structured `MESSAGE_ID` records for `journalctl -x`.

**Test friendly sinks.** Public hooks such as `jring::set_record_sink`, `jring::reset_record_sink`, and `jring::drop_history` let unit tests capture emitted records in memory without writing to `systemd-journald`.

## Where to go next

If you are new to the `systemd-journald` ecosystem or want to understand the producer and consumer design in full, read [Understanding journald](journald.md).

When you are ready to integrate `jring` into C++20 or C++23 code, read the [Developer guide](developer_guide.md).

For benchmark numbers and architectural tradeoffs across C++ logging libraries, see the [Performance comparison](performance_comparison.md).
