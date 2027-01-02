# Developer guide

This guide explains how to integrate `jring` into C++20 and C++23 applications on Linux.

## Mental model

Traditional loggers such as `spdlog` format runtime integers and strings into text buffers on the calling thread. `jring` deliberately omits format strings on producer calls. It separates a static description wrapped in `jring::message` from raw runtime bytes wrapped in `jring::as_binary_payload` or `jring::binary_payload`.

```cpp
#include <jring/jring.hpp>
#include <cstdint>

struct item_context {
    std::uint64_t item_id;
    std::uint32_t flags;
};

void record_item(std::uint64_t item_id, std::uint32_t flags) noexcept {
    jring::log(
        jring::severity::info,
        jring::message{"processing item"},
        jring::as_binary_payload(item_context{.item_id = item_id, .flags = flags})
    );
}
```

Attributes passed to `jring::log` are order independent. Every call must include exactly one `jring::severity` and at least one `jring::message` or `jring::binary_payload`.

## Structured journald fields

The background consumer thread named `jring-consumer` runs under `SCHED_BATCH` and formats records using stack buffers before calling [sd_journal_sendv](https://www.freedesktop.org/software/systemd/man/latest/sd_journal_print.html). Standard field names follow [systemd.journal-fields](https://www.freedesktop.org/software/systemd/man/latest/systemd.journal-fields.html).

- `MESSAGE` holds the raw text for regular logs, or `binary diagnostic event` when only a binary payload is supplied. For catalog records it holds the catalog summary, followed by the exception label and detail inside parentheses when present.
- `PRIORITY` carries the RFC 5424 severity digit from `0` for emergency through `7` for debug.
- `MESSAGE_ID` carries the 32 character lowercase hexadecimal UUID for catalog fault records.
- `CODE_FILE`, `CODE_LINE`, and `CODE_FUNC` come directly from `std::source_location`.
- `LOG_SEQ` stores the globally ordered ring slot index.
- `PRODUCER_MONOTONIC_NS` stores the converted monotonic timestamp.
- `TID` stores the calling Linux thread identifier.
- `LOG_LOOKBEHIND=1` marks records replayed ahead of a lookbehind trigger fault.
- `RAW_PAYLOAD` stores arbitrary binary payloads including raw exception stack frames.

## Boundary exception handling and catalogs

Define a `catalog_entry` with a 32 character lowercase hexadecimal `message_id` and a non empty `summary`. Pair it with a matching entry in your target's `.catalog` file following the [systemd message catalog](https://systemd.io/CATALOGS/) format.

```cpp
namespace my_lib {
    struct catalog {
        jring::catalog_entry k_boundary_fault{
            .message_id = "51a3b901c2d44f6e87a213098df24103",
            .summary = "Unhandled fault caught at boundary"
        };
    };
    inline constexpr catalog k_catalog{};
}
```

Wrap `noexcept` boundaries in a `try` block and delegate all catches to `jring::catch_boundary_exception`. Single entry catalogs are extracted automatically at compile time.

```cpp
auto run_operation() noexcept -> bool {
    try {
        return true;
    } catch (...) {
        return jring::catch_boundary_exception(my_lib::k_catalog);
    }
}
```

Inside internal functions, throw `jring::catalog_exception` to select a specific entry and freeze the stack trace before unwinding begins. Because `catalog_exception` is exported with `JRING_API`, its type information matches cleanly across shared library boundaries.

## Runtime policy control

`jring::policy` controls per severity emit strides, congestion backoff thresholds, and lookbehind replay depth. Use `jring::is_valid_policy`, `jring::activate_policy`, `jring::active_policy`, `jring::reset_default_policy`, and `jring::statistics_snapshot` from any external controller component.

## Unit testing with custom sinks

Redirect consumer output into memory using the public sink hooks and drain the consumer with `jring::flush`.

```cpp
#include <jring/jring.hpp>
#include <chrono>
#include <string>
#include <vector>

void example_test() {
    std::vector<std::string> messages;
    auto callback = [](void* context, const jring::emitted_record& record) noexcept {
        static_cast<std::vector<std::string>*>(context)->emplace_back(record.text);
    };

    jring::set_record_sink({callback, &messages});
    jring::log(jring::severity::info, jring::message{"hello"});
    (void)jring::flush(std::chrono::milliseconds{1000});
    jring::reset_record_sink();
}
```
