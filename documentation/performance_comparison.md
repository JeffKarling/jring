# Performance and architecture comparison

In the C++ logging landscape, libraries fall into four generations based on how much work the calling thread performs before returning. `jring` belongs to the third generation of deferred binary ring loggers. For an architectural overview of why `jring` separates producers from consumers around [sd_journal_sendv](https://www.freedesktop.org/software/systemd/man/latest/sd_journal_print.html) and [sd_journal_stream_fd](https://www.freedesktop.org/software/systemd/man/latest/sd_journal_stream_fd.html), see [Understanding journald](journald.md).

## Latency comparison across generations

| Logging tier and examples | Producer latency per call | Heap allocations on hot path | Clock source on producer | Total ordering across threads |
| :--- | :--- | :--- | :--- | :--- |
| Synchronous `sd_journal_sendv` and `syslog` | 15,000 to 25,000 ns | None or internal socket buffers | Kernel socket timestamp | Kernel socket serialization |
| Synchronous `std::cout`, `std::cerr`, `spdlog`, and `glog` | 1,500 to 4,000 ns | Often one per call | `clock_gettime` vDSO | Mutex lock order |
| Async text `spdlog` async and `g3log` | 150 to 600 ns | One per call or pooled buffer | `clock_gettime` vDSO | MPMC queue order |
| Deferred MPSC `jring` | 28 to 48 ns | Zero via `constinit` static ring | Hardware `rdtsc` | Exact atomic `LOG_SEQ` |
| Deferred SPSC Quill and fmtlog | 12 to 30 ns | Dynamic per thread SPSC queues | Hardware `rdtsc` | Timestamp sort |
| Offline dictionary NanoLog | 7 to 18 ns | Dynamic per thread staging | Hardware `rdtsc` | Offline decompressor sort |

## Architectural tradeoffs

**Single static ring over per thread queues.** Allocating a separate SPSC queue per thread avoids contention on one head counter but requires dynamic allocation and timestamp reconstruction across threads. `jring` uses one `static constinit` MPSC ring inside `libjring.so` so memory usage stays fixed and `LOG_SEQ` defines a total order across every thread in the process.

**Split header and payload reads.** The consumer inspects only the 40 byte base header in `read_slot_header` before deciding whether to copy message or binary payload bytes. Suppressed `debug` records stay in the ring with minimal cache traffic and zero `sd_journal_sendv` calls until a fault triggers `flush_lookbehind`.

**`SCHED_BATCH` consumer scheduling.** The background thread names itself `jring-consumer` and requests `SCHED_BATCH` scheduling. It drains up to 64 records per batch with a two stage `50 µs` to `1 ms` idle backoff to avoid preempting latency sensitive producer threads.

**Benchmarking with Google Benchmark.** Run `cmake --build --preset GNU_Custom_Release --target jringBENCH_run` to measure text only, text plus binary, emitted info, and catalog boundary exception paths on local hardware.
