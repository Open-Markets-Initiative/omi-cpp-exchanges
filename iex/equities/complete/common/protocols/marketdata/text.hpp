#pragma once

#include <array>
#include <cstddef>
#include <functional>
#include <string_view>

namespace book {

// A text of a stated width: its bytes, the text first and its padding after it
template <std::size_t N>
struct text {
    std::array<char, N> bytes{};

    // equal where every byte is: written out, so it reads as C++17 does (a defaulted comparison is C++20's)
    constexpr bool operator==(const text& other) const {
        for (std::size_t at = 0; at < N; ++at) {
            if (bytes[at] != other.bytes[at]) {
                return false;
            }
        }
        return true;
    }
    constexpr bool operator!=(const text& other) const { return !(*this == other); }

    // a text as one: its bytes, the rest left as padding (NULs)
    static constexpr text of(std::string_view stated) {
        text held{};
        const std::size_t length = stated.size() < N ? stated.size() : N;
        for (std::size_t at = 0; at < length; ++at) {
            held.bytes[at] = stated[at];
        }
        return held;
    }

    // the text it holds: its bytes before the padding after them (spaces or NULs)
    constexpr std::string_view trimmed() const {
        std::size_t length = N;
        while (length > 0 && (bytes[length - 1] == ' ' || bytes[length - 1] == '\0')) {
            --length;
        }
        return std::string_view(bytes.data(), length);
    }

    // whether it holds no text: nothing before its padding, as a text holds before a rule sets it
    constexpr bool empty() const { return trimmed().empty(); }

    // whether the field reads as this text, the padding after it (spaces or NULs) aside
    constexpr bool is(std::string_view stated) const {
        if (stated.size() > N) {
            return false;
        }

        for (std::size_t at = 0; at < N; ++at) {
            const char held = bytes[at];

            if (at < stated.size() ? held != stated[at] : held != ' ' && held != '\0') {
                return false;
            }
        }

        return true;
    }
};

}

// a text is hashed as the bytes before its padding, as std::hash hashes that text
namespace std {
template <std::size_t N>
struct hash<book::text<N>> {
    std::size_t operator()(const book::text<N>& value) const noexcept {
        return std::hash<std::string_view>{}(value.trimmed());
    }
};
}
