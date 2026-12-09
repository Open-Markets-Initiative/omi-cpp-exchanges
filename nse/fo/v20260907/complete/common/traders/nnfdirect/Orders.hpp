#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <map>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include "../../protocols/orderentry/nnfdirect/messages/OrderEntryRequestMessage.hpp"
#include "../../protocols/orderentry/nnfdirect/messages/OrderCancellationRequestMessage.hpp"
#include "../../protocols/orderentry/nnfdirect/messages/OrderConfirmationMessage.hpp"
#include "../../protocols/orderentry/nnfdirect/messages/OrderResponseMessage.hpp"
#include "../../protocols/orderentry/nnfdirect/messages/OrderCancellationConfirmationOrderEntryBody.hpp"
#include "../../protocols/orderentry/nnfdirect/messages/OrderModificationConfirmationMessage.hpp"
#include "../../protocols/orderentry/nnfdirect/messages/TradeConfirmationMessage.hpp"
#include "../../protocols/orderentry/nnfdirect/messages/OrderModificationRequestMessage.hpp"
#include "../../protocols/orderentry/nnfdirect/NnfDirectClient.hpp"
#include "../../protocols/ipc/IpcBus.hpp"

namespace sim::traders::nnfdirect {

namespace protocol = ::nse::nsefo::orderentry::nnfdirect::v9_50;
namespace nnfdirect = ::sim::orderentry::nnfdirect::nnfdirect;

// The value a field is set with, for a mapped value that must be cast to it.
template <typename Field>
using value_of = std::remove_cvref_t<decltype(std::declval<const Field&>().get().value())>;

// The bytes a message's fixed part takes: all of it, less the tail a variable-length one reserves.
template <typename Message>
constexpr std::size_t fixed_size() {
    if constexpr (requires { Message::tail_capacity; }) return sizeof(Message) - Message::tail_capacity;
    else return sizeof(Message);
}

// What the venue answered, counted by the message each response transform builds (NseFo.Complete.v20260907.Ipc.Transforms.xml).
struct Answers {
    std::uint64_t order_confirmation_message = 0;
    std::uint64_t order_response_message = 0;
    std::uint64_t order_cancellation_confirmation_order_entry_body = 0;
    std::uint64_t order_modification_confirmation_message = 0;
    std::uint64_t trade_confirmation_message = 0;
};

// A strategy's intent, in the venue's own order-entry messages, on a client session.
template <typename Session>
class Orders {
public:
    explicit Orders(Session& session) : session_(session) {}

    std::uint64_t buy (std::int64_t price, std::uint64_t quantity) { return submit('B', price, quantity); }
    std::uint64_t sell(std::int64_t price, std::uint64_t quantity) { return submit('S', price, quantity); }

    // Give up an order the trader entered, by the reference it entered it under (nnfdirect_order_cancel).
    void cancel(std::uint64_t reference) {
        protocol::order_cancellation_request_message out{};
        out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(reference));
        send(out);
        ++canceled_;
    }


    // A request read from a capture of this venue's own order entry, sent as this trader's own:
    // the reference it is entered under is the trader's, so the venue answers the trader. Returns 0
    // for a message this venue's requests do not map.
    std::uint64_t replay(const char* message, std::size_t length) {
        if (length == 0) return 0;
        auto selector = protocol::message_header::parse(reinterpret_cast<const std::byte*>(message))->transaction_code.get().value();
        switch (selector) {
            case static_cast<decltype(selector)>(2000): {
                if (length < fixed_size<protocol::order_entry_request_message>() - sizeof(protocol::message_header)) return 0;
                protocol::order_entry_request_message out{};
                // the captured message, then the reference this trader knows its own order by
                std::memcpy(reinterpret_cast<char*>(&out) + sizeof(protocol::message_header), message,
                            std::min(length, sizeof out - sizeof(protocol::message_header)));
                // the capture's own reference, so a request acting on an earlier order still names it
                const std::uint64_t captured = static_cast<std::uint64_t>(out.fields.order_entry_body.order_number.get().value());
                const std::uint64_t reference = ++next_;
                replayed_[captured] = reference;
                out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(reference));
                send(out);
                ++entered_;
                return reference;
            }
            case static_cast<decltype(selector)>(2040): {
                if (length < fixed_size<protocol::order_modification_request_message>() - sizeof(protocol::message_header)) return 0;
                protocol::order_modification_request_message out{};
                // the captured message, then the reference this trader knows its own order by
                std::memcpy(reinterpret_cast<char*>(&out) + sizeof(protocol::message_header), message,
                            std::min(length, sizeof out - sizeof(protocol::message_header)));
                // the capture's own reference, so a request acting on an earlier order still names it
                const std::uint64_t captured = static_cast<std::uint64_t>(out.fields.order_entry_body.order_number.get().value());
                const auto entered = replayed_.find(static_cast<std::uint64_t>(out.fields.order_entry_body.order_number.get().value()));
                if (entered == replayed_.end()) return 0;   // an order this trader never entered
                out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(entered->second));
                const std::uint64_t reference = ++next_;
                replayed_[captured] = reference;
                out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(reference));
                send(out);
                return reference;
            }
            case static_cast<decltype(selector)>(2070): {
                if (length < fixed_size<protocol::order_cancellation_request_message>() - sizeof(protocol::message_header)) return 0;
                protocol::order_cancellation_request_message out{};
                // the captured message, then the reference this trader knows its own order by
                std::memcpy(reinterpret_cast<char*>(&out) + sizeof(protocol::message_header), message,
                            std::min(length, sizeof out - sizeof(protocol::message_header)));
                // the capture's own reference, so a request acting on an earlier order still names it
                const std::uint64_t captured = static_cast<std::uint64_t>(out.fields.order_entry_body.order_number.get().value());
                const auto entered = replayed_.find(captured);
                if (entered == replayed_.end()) return 0;   // an order this trader never entered
                const std::uint64_t reference = entered->second;
                out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(reference));
                send(out);
                ++canceled_;
                return reference;
            }
            default: return 0;   // a message this venue's order entry does not map
        }
    }

    std::uint64_t entered()  const { return entered_; }
    std::uint64_t canceled() const { return canceled_; }

private:
    // An order the trader enters, numbered by its own reference (nnfdirect_order_entry).
    std::uint64_t submit(char side, std::int64_t price, std::uint64_t quantity) {
        (void)side; (void)price; (void)quantity;
        const std::uint64_t reference = ++next_;
        protocol::order_entry_request_message out{};
        out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(reference));
        out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>([](auto value) { switch (static_cast<long long>(value)) { case 'B': return 1; case 'S': return 2; default: return 1; } }(side)));
        out.fields.order_entry_body.volume.set(static_cast<value_of<decltype(out.fields.order_entry_body.volume)>>(quantity));
        out.fields.order_entry_body.price.set(static_cast<value_of<decltype(out.fields.order_entry_body.price)>>(price));
        out.fields.order_entry_body.token_no.set(instrument_id);
        out.fields.order_entry_body.st_order_flags.set_ioc(static_cast<long long>(0) == static_cast<long long>(1));
        out.fields.order_entry_body.disclosed_volume.set(static_cast<value_of<decltype(out.fields.order_entry_body.disclosed_volume)>>(0));
        out.fields.order_entry_body.trigger_price.set(static_cast<value_of<decltype(out.fields.order_entry_body.trigger_price)>>(0));
        send(out);
        ++entered_;
        return reference;
    }

    // One request onto the session, whole: the session sends it as it stands, and the
    // message's own header is what tells the venue which message it is.
    template <typename Message>
    void send(const Message& message) {
        const auto* bytes = reinterpret_cast<const char*>(&message);
        const std::size_t length = message.header.message_length.get().value();
        session_.unsequenced(bytes, length);
    }

    Session& session_;
    // The reference this trader entered each captured order under, for a replayed request that names it.
    std::map<std::uint64_t, std::uint64_t> replayed_;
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
    using Session = nnfdirect::Client<Send, Trader>;

    Trader(std::string name, std::string username, std::string password, Send send)
        : name_(std::move(name)), username_(std::move(username)), password_(std::move(password)),
          session_(send, *this), orders_(session_) {}

    Trader(const Trader&)            = delete;
    Trader& operator=(const Trader&) = delete;

    // The box it signs on through, as the venue declares it: what the box signs on with, and the keys its
    // connection is sealed with - the key, the fixed part of each message's vector and what each message
    // authenticates without encrypting, in hexadecimal, and the counter each direction steps from.
    void through(std::uint64_t box, std::string broker, std::string session_key, std::string_view key, std::string_view vector, std::int64_t counter, std::string_view additional) {
        box_ = box;
        broker_ = std::move(broker);
        session_key_ = std::move(session_key);
        session_.key(bytes(key), bytes(vector), counter, bytes(additional));
    }

    // Join the venue's session: its box registers, in the clear, then signs on, sealed, and the trader signs on
    // once its box has. Nothing else is sent until the login is accepted.
    void login() { session_.registration(box_); }

    Orders<Session>& orders() { return orders_; }

    // Bytes from the venue; then the next step of signing on, where what they held answered the one before it.
    void on_bytes(const char* data, std::size_t length) {
        session_.on_bytes(data, length);
        const Step step = std::exchange(next_, Step::none);
        if (step == Step::box) session_.box(box_, broker_, session_key_);
        if (step == Step::login) session_.login(std::stoull(username_), password_);
    }

    // The session's handler: what the venue said back.
    void accepted(auto) {}
    void rejected(nnfdirect::status reason) { refused_ = static_cast<char>(reason); }
    void ended() {}
    void registered() { next_ = Step::box; }   // its box is registered: it signs the box on next
    void box_signed_on(auto) { next_ = Step::login; }   // its box is signed on: it signs on itself next
    void box_signed_off(auto reason) { signed_off_ = static_cast<std::int64_t>(reason); }   // the venue signed its box off, for the reason it gives

    void message(std::string_view packet) {
        if (packet.size() <= sizeof(protocol::message_header)) return;
        auto selector = protocol::message_header::parse(reinterpret_cast<const std::byte*>(packet.data()))->transaction_code.get().value();
        switch (selector) {
            case static_cast<decltype(selector)>(2073): ++answers_.order_confirmation_message; return;
            case static_cast<decltype(selector)>(2231): case static_cast<decltype(selector)>(2042): case static_cast<decltype(selector)>(2072): ++answers_.order_response_message; return;
            case static_cast<decltype(selector)>(2075): ++answers_.order_cancellation_confirmation_order_entry_body; return;
            case static_cast<decltype(selector)>(2074): ++answers_.order_modification_confirmation_message; return;
            case static_cast<decltype(selector)>(2212): case static_cast<decltype(selector)>(2222): ++answers_.trade_confirmation_message; return;
            default: return;   // a message this trader's venue does not answer orders with
        }
    }

    const std::string& name() const { return name_; }
    const std::string& session_name() const { return session_name_; }
    const Answers& answers() const { return answers_; }
    bool logged_in() const { return session_.logged_in(); }
    char refused() const { return refused_; }
    std::int64_t signed_off() const { return signed_off_; }   // why the venue signed its box off: 0 while it has not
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
    enum class Step { none, box, login };   // the step of signing on its last answer leaves it to take
    Step          next_ = Step::none;
    std::uint64_t box_ = 0;                                  // the box it signs on through
    std::string   broker_;
    std::string   session_key_;
    std::int64_t  signed_off_ = 0;

    // Hexadecimal as the bytes it spells: its box's keys as the venue declares them.
    static std::string bytes(std::string_view hex) {
        const auto nibble = [](char c) { return c <= '9' ? c - '0' : (c | 0x20) - 'a' + 10; };
        std::string spelled;
        spelled.reserve(hex.size() / 2);
        for (std::size_t at = 0; at + 1 < hex.size(); at += 2) spelled.push_back(static_cast<char>(nibble(hex[at]) << 4 | nibble(hex[at + 1])));
        return spelled;
    }
};

}
