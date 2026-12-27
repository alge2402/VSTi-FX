#pragma once

#include <array>
#include <atomic>
#include <cstddef>
#include <type_traits>

namespace vstifx {

// Exactly one producer and one consumer. A full queue drops the proposed item.
template <class T, std::size_t Capacity>
class SpscQueue {
    static_assert(Capacity > 0 && std::is_trivially_copyable_v<T>);
    static_assert(std::atomic<std::size_t>::is_always_lock_free);

public:
    [[nodiscard]] bool push(const T& value) noexcept
    {
        const auto current = write.load(std::memory_order_relaxed);
        const auto next = advance(current);
        if (next == read.load(std::memory_order_acquire))
            return false;
        data[current] = value;
        write.store(next, std::memory_order_release);
        return true;
    }

    [[nodiscard]] bool pop(T& value) noexcept
    {
        const auto current = read.load(std::memory_order_relaxed);
        if (current == write.load(std::memory_order_acquire))
            return false;
        value = data[current];
        read.store(advance(current), std::memory_order_release);
        return true;
    }

private:
    static constexpr std::size_t advance(std::size_t position) noexcept
    {
        return position == Capacity ? 0 : position + 1;
    }

    alignas(64) std::atomic<std::size_t> write{};
    alignas(64) std::atomic<std::size_t> read{};
    std::array<T, Capacity + 1> data{};
};

} // namespace vstifx
