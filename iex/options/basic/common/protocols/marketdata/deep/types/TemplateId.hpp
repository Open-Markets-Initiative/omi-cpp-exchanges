#pragma once

#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace iex::iexoptions::marketdata::sbe::v1_04 {

// template_id
struct template_id {

    enum class enum_type : std::uint16_t {
        symbol_mapping_message = 2,
        trading_status_message = 4,
        add_order_non_customer_message = 100,
        delete_order_message = 103,
        order_execution_message = 104,
        heartbeat_message = 300,
        sequenced_packet_message = 301,
        session_shutdown_message = 302,
        sequence_number_reset_message = 303
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 9> from_string_map = {{
        {"Add Order Non Customer Message", enum_type::add_order_non_customer_message},
        {"Delete Order Message", enum_type::delete_order_message},
        {"Heartbeat Message", enum_type::heartbeat_message},
        {"Order Execution Message", enum_type::order_execution_message},
        {"Sequence Number Reset Message", enum_type::sequence_number_reset_message},
        {"Sequenced Packet Message", enum_type::sequenced_packet_message},
        {"Session Shutdown Message", enum_type::session_shutdown_message},
        {"Symbol Mapping Message", enum_type::symbol_mapping_message},
        {"Trading Status Message", enum_type::trading_status_message}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::symbol_mapping_message: return "Symbol Mapping Message";
            case enum_type::trading_status_message: return "Trading Status Message";
            case enum_type::add_order_non_customer_message: return "Add Order Non Customer Message";
            case enum_type::delete_order_message: return "Delete Order Message";
            case enum_type::order_execution_message: return "Order Execution Message";
            case enum_type::heartbeat_message: return "Heartbeat Message";
            case enum_type::sequenced_packet_message: return "Sequenced Packet Message";
            case enum_type::session_shutdown_message: return "Session Shutdown Message";
            case enum_type::sequence_number_reset_message: return "Sequence Number Reset Message";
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

    static constexpr const char* name = "template_id";
    static constexpr std::size_t size = 2;
    static constexpr bool is_optional = false;

    using result_type = required<template_id::enum_type>;
    using storage_type = result_type;

    constexpr template_id()
     : value{ enum_type{} } {}

    constexpr template_id(enum_type v)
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
            set(enum_type::sequence_number_reset_message);
    }

  protected:
    enum_type value;
};
}
