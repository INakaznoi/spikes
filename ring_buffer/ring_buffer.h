#include <algorithm>
#include <span>
#include <array>
#include <ranges>

template<typename T, size_t Size>
struct RingBuffer {
    std::array<T, Size> _buf{};
    std::size_t head = 0;
    std::size_t count = 0;
    void push_back(auto&& el) {
        _buf[(head + count) % Size] = std::forward<decltype(el)>(el);
        ++count;
    }
    void pop_back() {
        --count;
    }
    void pop_front() {
        --count;
        head = (head + 1) % Size;
    }
    auto view() {
        const auto first_len = std::min(count, Size - head);
        const auto second_len = count - first_len;
        return std::views::concat(
            std::span<T>{_buf.data() + head, first_len},
            std::span<T>{_buf.data(), second_len}
        );
    }
};