# jring

`jring` is a standalone C++ shared library providing a zero allocation flight recorder frontend for Linux `systemd-journald`. It started inside [Target Layout Extended](https://github.com/JeffKarling/Target_Layout_Extended) and was extracted into a reusable shared library with a minimal public contract.

## Key properties

**Single process wide ring.** Linking against `libjring.so` guarantees every binary and plugin in a process shares one `constinit` 2048 slot ring buffer, one background consumer thread named `jring-consumer`, and one active runtime policy.

**Zero heap allocation on the producer path.** Callers claim a slot with a single atomic increment and copy a raw hardware timestamp, source location pointers from `std::source_location`, and raw text or binary bytes without formatting or heap allocation.

**Flight recorder defaults.** High volume `debug` records stay inside the ring buffer with zero `systemd-journald` traffic. When a record at or above `lookbehind_trigger` arrives, skipped recent history flushes ahead of the fault with `LOG_LOOKBEHIND=1`.

**Structured boundary handling.** `jring::catalog_exception` and `jring::catch_boundary_exception` provide a centralized Lippincott handler that freezes binary stack traces before unwinding and emits structured `MESSAGE_ID` records for `journalctl -x`.

**Test friendly sinks.** Public hooks `jring::set_record_sink`, `jring::reset_record_sink`, and `jring::drop_history` let unit tests capture records in memory without writing to `systemd-journald`.

## Guides

- [Developer guide](developer_guide.md) covers logging, structured journald fields, boundary exceptions, runtime policies, and unit testing.
- [Performance comparison](performance_comparison.md) explains the ring buffer architecture and latency tradeoffs across C++ logging generations.
