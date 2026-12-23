#pragma once

#include <ostream>
#include <string_view>
#include <cstddef>
#include <string>

#include "../structs/MessageHeader.hpp"

namespace lseg::lse::basic::v20260727::inboundsequencermatchingengine::ipc::v2026 {

namespace ipc_basic_v20260727_inboundsequencermatchingengine = ::lseg::lse::basic::v20260727::inboundsequencermatchingengine::ipc::v2026;

// Text as UTF-8, from the encoding its field states. Ascii and UTF-8 text is UTF-8 already
// and is written as it is read; these read the encodings that are not.
namespace utf8 {

// A code point as UTF-8
inline void append_utf8(std::string& out, char32_t code) {
    if (code < 0x80) {
        out += static_cast<char>(code);
    } else if (code < 0x800) {
        out += static_cast<char>(0xC0 | (code >> 6));
        out += static_cast<char>(0x80 | (code & 0x3F));
    } else if (code < 0x10000) {
        out += static_cast<char>(0xE0 | (code >> 12));
        out += static_cast<char>(0x80 | ((code >> 6) & 0x3F));
        out += static_cast<char>(0x80 | (code & 0x3F));
    } else {
        out += static_cast<char>(0xF0 | (code >> 18));
        out += static_cast<char>(0x80 | ((code >> 12) & 0x3F));
        out += static_cast<char>(0x80 | ((code >> 6) & 0x3F));
        out += static_cast<char>(0x80 | (code & 0x3F));
    }
}

// ISO 8859-1 (Latin-1): every byte is the code point of the same value
inline char32_t latin1_code(unsigned char byte) {
    return byte;
}

// Windows-1252: Latin-1 but for 0x80 to 0x9F, which carry punctuation and letters; the five
// bytes the code page leaves unassigned keep their own value
inline char32_t windows1252_code(unsigned char byte) {
    static constexpr char32_t high[32] = {
        0x20AC, 0x0081, 0x201A, 0x0192, 0x201E, 0x2026, 0x2020, 0x2021,
        0x02C6, 0x2030, 0x0160, 0x2039, 0x0152, 0x008D, 0x017D, 0x008F,
        0x0090, 0x2018, 0x2019, 0x201C, 0x201D, 0x2022, 0x2013, 0x2014,
        0x02DC, 0x2122, 0x0161, 0x203A, 0x0153, 0x009D, 0x017E, 0x0178,
    };
    if (byte >= 0x80 && byte < 0xA0) { return high[byte - 0x80]; }
    return byte;
}

// ISO 8859-9 (Latin-5): Latin-1 with six Turkish letters in place of Icelandic ones
inline char32_t latin5_code(unsigned char byte) {
    switch (byte) {
        case 0xD0: return 0x011E;
        case 0xDD: return 0x0130;
        case 0xDE: return 0x015E;
        case 0xF0: return 0x011F;
        case 0xFD: return 0x0131;
        case 0xFE: return 0x015F;
        default: return byte;
    }
}

// Text of one byte to the character, as UTF-8
template <typename Code>
std::string bytes_to_utf8(std::string_view bytes, Code code) {
    std::string out;
    out.reserve(bytes.size());
    for (const auto byte : bytes) { append_utf8(out, code(static_cast<unsigned char>(byte))); }
    return out;
}

inline std::string latin1_to_utf8(std::string_view bytes) { return bytes_to_utf8(bytes, latin1_code); }
inline std::string latin1_to_utf8(char character) { return latin1_to_utf8(std::string_view(&character, 1)); }
inline std::string windows1252_to_utf8(std::string_view bytes) { return bytes_to_utf8(bytes, windows1252_code); }
inline std::string windows1252_to_utf8(char character) { return windows1252_to_utf8(std::string_view(&character, 1)); }
inline std::string latin5_to_utf8(std::string_view bytes) { return bytes_to_utf8(bytes, latin5_code); }
inline std::string latin5_to_utf8(char character) { return latin5_to_utf8(std::string_view(&character, 1)); }

// UTF-16, two bytes to the code unit in the order the field states: a surrogate pair is one
// code point, a surrogate left unpaired is the replacement character, and an odd last byte is
// not a code unit
inline std::string utf16_to_utf8(std::string_view bytes, bool little) {
    const auto unit = [&](std::size_t at) -> char32_t {
        const auto first = static_cast<unsigned char>(bytes[at]);
        const auto second = static_cast<unsigned char>(bytes[at + 1]);
        if (little) { return static_cast<char32_t>(second << 8 | first); }
        return static_cast<char32_t>(first << 8 | second);
    };
    std::string out;
    out.reserve(bytes.size());
    for (std::size_t at = 0; at + 1 < bytes.size(); at += 2) {
        auto code = unit(at);
        if (code >= 0xD800 && code < 0xDC00 && at + 3 < bytes.size()) {
            const auto low = unit(at + 2);
            if (low >= 0xDC00 && low < 0xE000) {
                code = 0x10000 + ((code - 0xD800) << 10) + (low - 0xDC00);
                at += 2;
            }
        }
        if (code >= 0xD800 && code < 0xE000) { code = 0xFFFD; }
        append_utf8(out, code);
    }
    return out;
}

inline std::string utf16le_to_utf8(std::string_view bytes) { return utf16_to_utf8(bytes, true); }
inline std::string utf16be_to_utf8(std::string_view bytes) { return utf16_to_utf8(bytes, false); }

} // namespace utf8

inline std::ostream& operator<<(std::ostream& os, const message_header& value) {
    os << "message_length=" << value.message_length.get().value()
       << ",message_type=\"" << value.message_type.get().value() << '"'
       ;
    return os;
}

}
