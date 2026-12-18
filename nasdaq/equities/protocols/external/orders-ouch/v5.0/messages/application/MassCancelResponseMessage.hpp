#pragma once

#include <cstddef>
#include "../../structs/ServerPacketHeader.hpp"
#include "../../structs/SbeGroupSupport.hpp"
#include "../../types/Timestamp.hpp"
#include "../../types/UserRefNum.hpp"
#include "../../types/Firm.hpp"
#include "../../types/Symbol.hpp"
#include "../../types/AppendageLength.hpp"
#include "../../types/OptionalFieldLength.hpp"
#include "../../types/MassCancelResponseOptionalField.hpp"
#include "../../types/SequencedMessageType.hpp"

namespace nasdaq::nsmequities::orders::ouch::v5_0 {

namespace ouch_orders = ::nasdaq::nsmequities::orders::ouch::v5_0;

#pragma pack(push, 1)
struct mass_cancel_response_message_mass_cancel_response_appendage_entry {
    ouch_orders::optional_field_length optional_field_length;
    ouch_orders::mass_cancel_response_optional_field mass_cancel_response_optional_field;
};
#pragma pack(pop)


#pragma pack(push, 1)

// Mass Cancel Response Message
struct mass_cancel_response_message {

    struct fields_type {
        ouch_orders::timestamp timestamp;
        ouch_orders::user_ref_num user_ref_num;
        ouch_orders::firm firm;
        ouch_orders::symbol symbol;
        ouch_orders::appendage_length appendage_length;
    };

    ouch_orders::server_packet_header header = {std::uint16_t(sizeof(ouch_orders::server_packet_header) + sizeof(fields_type) + sizeof(ouch_orders::sequenced_message_type) - 2), server_packet_type::enum_type::sequenced_data_packet};
    ouch_orders::sequenced_message_type sequenced_message_type = ouch_orders::sequenced_message_type::enum_type::mass_cancel_response_message;

    static constexpr std::size_t max_message_size = 1280;
    static constexpr std::size_t tail_capacity = max_message_size - sizeof(ouch_orders::server_packet_header) - sizeof(fields_type) - sizeof(ouch_orders::sequenced_message_type);

    fields_type fields;
    std::byte tail[tail_capacity];

    // tail buffer accessors
    const std::byte* tail_begin() const { return tail; }
    const std::byte* tail_end() const {
        auto sz = header.packet_length.get().value();
        return (sz + 2) == sizeof(ouch_orders::server_packet_header) + sizeof(fields_type) + sizeof(ouch_orders::sequenced_message_type)
            ? tail + tail_capacity
            : tail + ((sz + 2) - sizeof(ouch_orders::server_packet_header) - sizeof(fields_type) - sizeof(ouch_orders::sequenced_message_type));
    }

    // sequential access to variable-length regions
    external_count_iterator<mass_cancel_response_message_mass_cancel_response_appendage_entry> mass_cancel_response_appendage() const {
        return { tail_begin(), fields.appendage_length.get().value(), tail_end() };
    }


    // parse method
    static mass_cancel_response_message* parse(std::byte* buffer) {
        return reinterpret_cast<mass_cancel_response_message*>(buffer);
    }

    // parse method const
    static const mass_cancel_response_message* parse(const std::byte* buffer) {
        return reinterpret_cast<const mass_cancel_response_message*>(buffer);
    }

};

// layout verification
static_assert(offsetof(mass_cancel_response_message::fields_type, timestamp) == 0, "unexpected offset of mass_cancel_response_message::fields_type::timestamp");
static_assert(offsetof(mass_cancel_response_message::fields_type, user_ref_num) == 8, "unexpected offset of mass_cancel_response_message::fields_type::user_ref_num");
static_assert(offsetof(mass_cancel_response_message::fields_type, firm) == 12, "unexpected offset of mass_cancel_response_message::fields_type::firm");
static_assert(offsetof(mass_cancel_response_message::fields_type, symbol) == 16, "unexpected offset of mass_cancel_response_message::fields_type::symbol");
static_assert(offsetof(mass_cancel_response_message::fields_type, appendage_length) == 24, "unexpected offset of mass_cancel_response_message::fields_type::appendage_length");
static_assert(sizeof(mass_cancel_response_message::fields_type) == 26, "unexpected sizeof mass_cancel_response_message::fields_type");

#pragma pack(pop)
}

#include "details/MassCancelResponseMessageWriter.hpp"
#include "details/MassCancelResponseMessageReader.hpp"
