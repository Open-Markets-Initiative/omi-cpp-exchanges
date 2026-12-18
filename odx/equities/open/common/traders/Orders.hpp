#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <map>
#include <string>
#include <string_view>
#include <type_traits>
#include <chrono>
#include "external/pts-ouch/v2.0/messages/application/EnterOrderMessage.hpp"
#include "external/pts-ouch/v2.0/messages/application/CancelOrderMessage.hpp"
#include "external/pts-ouch/v2.0/messages/application/SystemEventMessage.hpp"
#include "external/pts-ouch/v2.0/messages/application/OrderAcceptedMessage.hpp"
#include "external/pts-ouch/v2.0/messages/application/OrderReplacedMessage.hpp"
#include "external/pts-ouch/v2.0/messages/application/OrderExecutedMessage.hpp"
#include "external/pts-ouch/v2.0/messages/application/OrderCanceledMessage.hpp"
#include "external/pts-ouch/v2.0/messages/application/OrderRejectedMessage.hpp"
#include "external/pts-ouch/v2.0/messages/application/ReplaceOrderMessage.hpp"
#include "external/pts-ouch/v2.0/messages/session/UnsequencedDataPacket.hpp"
#include "external/pts-ouch/v2.0/messages/session/SequencedDataPacket.hpp"
#include "../protocols/orderentry/SoupBinClient.hpp"
#include "../protocols/ipc/IpcBus.hpp"

namespace sim::traders {

namespace protocol = ::odx::odxequities::pts::ouch::v2_0;
namespace soupbin = ::sim::orderentry::soupbin;

// The value a field is set with, for a mapped value that must be cast to it.
template <typename Field>
using value_of = std::remove_cvref_t<decltype(std::declval<const Field&>().get().value())>;

// The bytes a message's fixed part takes: all of it, less the tail a variable-length one reserves.
template <typename Message>
constexpr std::size_t fixed_size() {
    if constexpr (requires { Message::tail_capacity; }) return sizeof(Message) - Message::tail_capacity;
    else return sizeof(Message);
}

// What the venue answered, counted by the message each response transform builds (OdxEquities.Ipc.Transforms.xml).
struct Answers {
    std::uint64_t system_event_message = 0;
    std::uint64_t order_accepted_message = 0;
    std::uint64_t order_replaced_message = 0;
    std::uint64_t order_executed_message = 0;
    std::uint64_t order_canceled_message = 0;
    std::uint64_t order_rejected_message = 0;
};

// A strategy's intent, in the venue's own order-entry messages, on a client session.
template <typename Session>
class Orders {
public:
    explicit Orders(Session& session) : session_(session) {}

    std::uint64_t buy (std::int64_t price, std::uint64_t quantity) { return submit('B', price, quantity); }
    std::uint64_t sell(std::int64_t price, std::uint64_t quantity) { return submit('S', price, quantity); }

    // Give up an order the trader entered, by the reference it entered it under (ouch_cancel_order).
    void cancel(std::uint64_t reference) {
        protocol::cancel_order_message out{};
        out.fields.order_token.set(static_cast<value_of<decltype(out.fields.order_token)>>(reference));
        send(out);
        ++canceled_;
    }


    std::uint64_t entered()  const { return entered_; }
    std::uint64_t canceled() const { return canceled_; }

private:
    // An order the trader enters, numbered by its own reference (ouch_enter_order).
    std::uint64_t submit(char side, std::int64_t price, std::uint64_t quantity) {
        (void)side; (void)price; (void)quantity;
        const std::uint64_t reference = ++next_;
        protocol::enter_order_message out{};
        out.fields.order_token.set(static_cast<value_of<decltype(out.fields.order_token)>>(reference));
        out.fields.orderbook_id.set(instrument_symbol);
        out.fields.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.buy_sell_indicator)>>(static_cast<char>(side)));
        out.fields.price.set(static_cast<value_of<decltype(out.fields.price)>>(price));
        out.fields.quantity.set(quantity);
        out.fields.time_in_force.set(static_cast<value_of<decltype(out.fields.time_in_force)>>(99999));
        out.fields.minimum_quantity.set(0);
        send(out);
        ++entered_;
        return reference;
    }

    // One request onto the session: the message the model lays out, less the packet header
    // the session frames itself.
    template <typename Message>
    void send(const Message& message) {
        const auto* bytes = reinterpret_cast<const char*>(&message) + sizeof(protocol::client_packet_header);
        const std::size_t length = message.header.packet_length.get().value() + 2 - sizeof(protocol::client_packet_header);
        session_.unsequenced(bytes, length);
    }

    Session& session_;
    std::uint64_t next_ = 0;
    std::uint64_t entered_ = 0;
    std::uint64_t canceled_ = 0;
};

// A trader: a client session of this venue, the orders it speaks through, and what came
// back. Its `Send` writes to the venue; the trader is its own session handler. The strategy
// stays outside it, driving `orders()`, so any strategy runs any venue.
template <typename Send>
class Trader {
public:
    using Session = soupbin::Client<Send, Trader, sim::clock::Nanos>;

    Trader(std::string name, std::string username, std::string password, Send send)
        : name_(std::move(name)), username_(std::move(username)), password_(std::move(password)),
          session_(send, *this), orders_(session_) {}

    Trader(const Trader&)            = delete;
    Trader& operator=(const Trader&) = delete;

    // Join the venue's session. Nothing else is sent until the login is accepted.
    void login() { session_.login(username_, password_); }

    Orders<Session>& orders() { return orders_; }

    void on_bytes(const char* data, std::size_t length) { session_.on_bytes(data, length); }

    // The time: the session fires what is due - its heartbeats, and the end of a venue gone
    // silent. A trader the venue has gone silent on logs in again, asking to resume at the next
    // number it is owed, once a second until it is let in, and is sent again what the venue told its
    // port in between, where the venue's order entry keeps that stream (SoupBinTCP 4.1, 1).
    void tick() {
        session_.tick();
        if (!lost_ || logged_in()) return;
        const auto now = std::chrono::steady_clock::now();
        if (now < retry_) return;
        session_.login(username_, password_, {}, session_.next_sequence());
        retry_ = now + std::chrono::seconds(1);
    }

    // The session's handler: what the venue said back.
    void accepted(auto session, auto) { lost_ = false; session_name_ = session; }
    void rejected(soupbin::status reason) { refused_ = static_cast<char>(reason); }
    void ended() {}
    void silent() { lost_ = true; retry_ = {}; ++silences_; }   // the venue has said nothing for longer than the session allows

    void message(std::string_view packet) {
        if (packet.size() <= sizeof(protocol::server_packet_header)) return;
        auto selector = protocol::sequenced_data_packet::parse(reinterpret_cast<const std::byte*>(packet.data()))->fields.sequenced_message_type.get().value();
        switch (selector) {
            case static_cast<decltype(selector)>('S'): ++answers_.system_event_message; return;
            case static_cast<decltype(selector)>('A'): ++answers_.order_accepted_message; return;
            case static_cast<decltype(selector)>('U'): ++answers_.order_replaced_message; return;
            case static_cast<decltype(selector)>('E'): ++answers_.order_executed_message; return;
            case static_cast<decltype(selector)>('C'): ++answers_.order_canceled_message; return;
            case static_cast<decltype(selector)>('J'): ++answers_.order_rejected_message; return;
            default: return;   // a message this trader's venue does not answer orders with
        }
    }

    const std::string& name() const { return name_; }
    const std::string& session_name() const { return session_name_; }
    const Answers& answers() const { return answers_; }
    bool logged_in() const { return session_.logged_in(); }
    char refused() const { return refused_; }
    std::uint64_t silences() const { return silences_; }   // how many times the venue went silent on it
    std::uint64_t entered() const { return orders_.entered(); }
    std::uint64_t canceled() const { return orders_.canceled(); }

private:
    std::string name_;
    std::string username_;
    std::string password_;
    std::string session_name_;
    Session     session_;
    Orders<Session> orders_;
    Answers     answers_{};
    char        refused_ = 0;
    bool        lost_ = false;                              // the venue went silent, and it has not been let in since
    std::chrono::steady_clock::time_point retry_{};          // when it next asks to be let in again
    std::uint64_t silences_ = 0;
};

}
