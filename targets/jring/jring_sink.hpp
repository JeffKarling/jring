#pragma once

#include <jring/jring.hpp>

namespace jring::detail {

    // Private helper that formats an emitted record into stack buffers and sends it to systemd-journald.
    void send_to_journald(const emitted_record& record) noexcept;

} // namespace jring::detail
