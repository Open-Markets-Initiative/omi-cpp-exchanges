#pragma once

#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace lseg::millennium::nativetradinggateway::ntgi::v21_3 {

// reject_code
struct reject_code {

    enum class enum_type : std::int32_t {
        accepted = 0,
        invalid_user_or_credentials = 1,
        user_already_logged_in = 2,
        concurrent_login_limit_reached = 9903
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 4> from_string_map = {{
        {"Accepted", enum_type::accepted},
        {"Concurrent Login Limit Reached", enum_type::concurrent_login_limit_reached},
        {"Invalid User Or Credentials", enum_type::invalid_user_or_credentials},
        {"User Already Logged In", enum_type::user_already_logged_in}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::accepted: return "Accepted";
            case enum_type::invalid_user_or_credentials: return "Invalid User Or Credentials";
            case enum_type::user_already_logged_in: return "User Already Logged In";
            case enum_type::concurrent_login_limit_reached: return "Concurrent Login Limit Reached";
            default: return "unknown";
        }
    }

    static constexpr std::optional<enum_type> from_string(std::string_view str) {
        auto it = std::lower_bound(
            from_string_map.begin(),
            from_string_map.end(),
            str,
            [](const auto& pair, std::string_view s) { return pair.first < s; }
        );
        if (it != from_string_map.end() && it->first == str) {
            return it->second;
        }
        return std::nullopt;
    }

    static constexpr const char* name = "reject_code";
    static constexpr std::size_t size = 4;
    static constexpr bool is_optional = false;

    using result_type = required<reject_code::enum_type>;
    using storage_type = result_type;

    constexpr reject_code()
     : value{ enum_type{} } {}

    constexpr reject_code(enum_type v)
     : value{ v } {}

    [[nodiscard]] constexpr result_type get() const {
        return result_type{value};
    }

    constexpr void set(enum_type v) {
        value = v;
    }

    constexpr void set(result_type value) {
        if (value.has_value())
            set(value.value());
        else
            set(enum_type::concurrent_login_limit_reached);
    }

  protected:
    enum_type value;
};
}
