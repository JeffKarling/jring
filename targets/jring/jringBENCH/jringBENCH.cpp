#include <benchmark/benchmark.h>
#include <jring/jring.hpp>
#include <array>
#include <chrono>
#include <cstddef>
#include <ranges>

namespace {
    namespace jrn = jring;

    constexpr jrn::catalog_entry k_bench_entry{
        .message_id = "8f1c2e3a4b5d6e7f8091a2b3c4d5e6f7",
        .summary = "Benchmark boundary exception"
    };

    void null_sink(void* /*context*/, const jrn::emitted_record& /*record*/) noexcept {}

    void BM_ProducerDebugTextOnly(benchmark::State& state) {
        jrn::reset_default_policy();
        constexpr std::size_t k_batch = 1024U;
        for (auto _ : state) {
            for ([[maybe_unused]] std::size_t const idx : std::views::iota(std::size_t{0U}, k_batch)) {
                jrn::log(jrn::severity::debug, jrn::message{"benchmark event"});
            }
            state.PauseTiming();
            (void)jrn::flush(std::chrono::milliseconds{5000});
            state.ResumeTiming();
        }
        state.SetItemsProcessed(static_cast<std::int64_t>(state.iterations()) * static_cast<std::int64_t>(k_batch));
    }

    void BM_ProducerDebugTextAndBinary(benchmark::State& state) {
        jrn::reset_default_policy();
        std::array<std::byte, 64U> const payload{};
        constexpr std::size_t k_batch = 1024U;
        for (auto _ : state) {
            for ([[maybe_unused]] std::size_t const idx : std::views::iota(std::size_t{0U}, k_batch)) {
                jrn::log(jrn::severity::debug, jrn::message{"benchmark event"}, jrn::binary_payload{payload});
            }
            state.PauseTiming();
            (void)jrn::flush(std::chrono::milliseconds{5000});
            state.ResumeTiming();
        }
        state.SetItemsProcessed(static_cast<std::int64_t>(state.iterations()) * static_cast<std::int64_t>(k_batch));
    }

    void BM_ProducerInfoEmitted(benchmark::State& state) {
        jrn::reset_default_policy();
        constexpr std::size_t k_batch = 512U;
        for (auto _ : state) {
            for ([[maybe_unused]] std::size_t const idx : std::views::iota(std::size_t{0U}, k_batch)) {
                jrn::log(jrn::severity::info, jrn::message{"benchmark info event"});
            }
            state.PauseTiming();
            (void)jrn::flush(std::chrono::milliseconds{5000});
            state.ResumeTiming();
        }
        state.SetItemsProcessed(static_cast<std::int64_t>(state.iterations()) * static_cast<std::int64_t>(k_batch));
    }

    void BM_ProducerCatalogExceptionBoundary(benchmark::State& state) {
        jrn::reset_default_policy();
        jrn::drop_history();
        for (auto _ : state) {
            bool ok = true;
            try {
                throw jrn::catalog_exception(k_bench_entry, "bench reason");
            } catch (...) {
                ok = jrn::catch_boundary_exception(k_bench_entry);
            }
            benchmark::DoNotOptimize(ok);
            state.PauseTiming();
            (void)jrn::flush(std::chrono::milliseconds{5000});
            state.ResumeTiming();
        }
        state.SetItemsProcessed(static_cast<std::int64_t>(state.iterations()));
    }

    BENCHMARK(BM_ProducerDebugTextOnly);
    BENCHMARK(BM_ProducerDebugTextAndBinary);
    BENCHMARK(BM_ProducerInfoEmitted);
    BENCHMARK(BM_ProducerCatalogExceptionBoundary);
} // namespace

int main(int argc, char** argv) {
    jrn::set_record_sink({&null_sink, nullptr});
    jrn::log(jrn::severity::info, jrn::message{"warm up"});
    (void)jrn::flush(std::chrono::milliseconds{5000});

    benchmark::Initialize(&argc, argv);
    if (benchmark::ReportUnrecognizedArguments(argc, argv)) {
        jrn::reset_record_sink();
        return 1;
    }
    benchmark::RunSpecifiedBenchmarks();
    benchmark::Shutdown();

    (void)jrn::flush(std::chrono::milliseconds{5000});
    jrn::reset_record_sink();
    return 0;
}
