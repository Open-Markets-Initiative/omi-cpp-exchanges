#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <map>
#include <string>
#include <string_view>
#include <type_traits>
#include <optional>
#include "protocols/orderentry/messages/application/NewOrderMessage.hpp"
#include "protocols/orderentry/messages/application/OrderCancelRequestMessage.hpp"
#include "protocols/orderentry/messages/session/RejectMessage.hpp"
#include "protocols/orderentry/messages/application/ExecutionReportMessage.hpp"
#include "protocols/orderentry/messages/application/OrderCancelRejectMessage.hpp"
#include "protocols/orderentry/messages/application/OrderCancelReplaceRequestMessage.hpp"
#include "../protocols/orderentry/NativeClient.hpp"
#include "../protocols/ipc/IpcBus.hpp"
#include "../restart/Restart.hpp"

namespace sim::traders {

namespace protocol = ::lseg::millennium::nativetradinggateway::ntgi::v21_3;
namespace native = ::sim::orderentry::native;

// The value a field is set with, for a mapped value that must be cast to it.
template <typename Field>
using value_of = std::remove_cvref_t<decltype(std::declval<const Field&>().get().value())>;

// The bytes a message's fixed part takes: all of it, less the tail a variable-length one reserves.
template <typename Message>
constexpr std::size_t fixed_size() {
    if constexpr (requires { Message::tail_capacity; }) return sizeof(Message) - Message::tail_capacity;
    else return sizeof(Message);
}

// What the venue answered, counted by the message each response transform builds (Lse.Open.v20260727.Ipc.Transforms.xml).
struct Answers {
    std::uint64_t reject_message = 0;
    std::uint64_t execution_report_message = 0;
    std::uint64_t order_cancel_reject_message = 0;
};

// A strategy's intent, in the venue's own order-entry messages, on a client session.
template <typename Session>
class Orders {
public:
    explicit Orders(Session& session) : session_(session) {}

    // The references it gives its orders, taken from those kept at `path`: one started again gives none twice.
    void keep(const std::string& path) { kept_.emplace(path); }

    // The instrument this trader trades, of the several the venue does: its first until told.
    void trade(std::int32_t instrument) { instrument_ = instrument; }

    std::uint64_t buy (std::int64_t price, std::uint64_t quantity) { return submit('B', price, quantity); }
    std::uint64_t sell(std::int64_t price, std::uint64_t quantity) { return submit('S', price, quantity); }

    // Give up an order the trader entered, by the reference it entered it under (native_cancel).
    void cancel(std::uint64_t reference) {
        protocol::order_cancel_request_message out{};
        out.fields.original_client_order_id.set(std::to_string(reference));
        send(out);
        ++canceled_;
    }


    std::uint64_t entered()  const { return entered_; }
    std::uint64_t canceled() const { return canceled_; }

private:
    // An order the trader enters, numbered by its own reference (native_new_order).
    std::uint64_t submit(char side, std::int64_t price, std::uint64_t quantity) {
        (void)side; (void)price; (void)quantity;
        const std::uint64_t reference = kept_ ? kept_->next() : ++next_;
        protocol::new_order_message out{};
        out.fields.client_order_id.set(std::to_string(reference));
        out.fields.instrument_id.set(instrument_);
        out.fields.side.set(static_cast<value_of<decltype(out.fields.side)>>([](auto value) { switch (static_cast<long long>(value)) { case 'B': return 1; case 'S': return 2; default: return 1; } }(side)));
        out.fields.limit_price.set(price);
        out.fields.order_qty.set(static_cast<value_of<decltype(out.fields.order_qty)>>(quantity));
        out.fields.order_type.set(static_cast<value_of<decltype(out.fields.order_type)>>([](auto value) { switch (static_cast<long long>(value)) { case 'M': return 1; case 'L': return 2; case 'S': return 3; case 'T': return 4; default: return 1; } }('L')));
        out.fields.display_qty.set(static_cast<value_of<decltype(out.fields.display_qty)>>(quantity));
        out.fields.tif.set(static_cast<value_of<decltype(out.fields.tif)>>(0));
        out.fields.expire_date_time.set(static_cast<value_of<decltype(out.fields.expire_date_time)>>(((0) / 1000000000ULL)));
        send(out);
        ++entered_;
        return reference;
    }

    // One request onto the session, whole: the session sends it as it stands, and the
    // message's own header is what tells the venue which message it is.
    template <typename Message>
    void send(const Message& message) {
        const auto* bytes = reinterpret_cast<const char*>(&message);
        const std::size_t length = message.header.message_length.get().value() + 3;
        session_.unsequenced(bytes, length);
    }

    Session& session_;
    std::int32_t instrument_ = instrument_id;
    std::uint64_t next_ = 0;
    std::optional<sim::restart::Numbers> kept_;   // where a served trader keeps the references it gives
    std::uint64_t entered_ = 0;
    std::uint64_t canceled_ = 0;
};

// A trader: a client session of this venue, the orders it speaks through, and what came
// back. Its `Send` writes to the venue; the trader is its own session handler. The strategy
// stays outside it, driving `orders()`, so any strategy runs any venue.
template <typename Send>
class Trader {
public:
    using Session = native::Client<Send, Trader, sim::clock::Nanos>;

    Trader(std::string name, std::string username, std::string password, Send send)
        : name_(std::move(name)), username_(std::move(username)), password_(std::move(password)),
          session_(send, *this), orders_(session_) {}

    Trader(const Trader&)            = delete;
    Trader& operator=(const Trader&) = delete;

    // Join the venue's session. Nothing else is sent until the login is accepted.
    void login() { session_.login(username_, password_); }

    // A served trader: the references it gives its orders are kept at `path`.
    void keep(const std::string& path) { orders_.keep(path); }

    Orders<Session>& orders() { return orders_; }

    void on_bytes(const char* data, std::size_t length) { session_.on_bytes(data, length); }

    // The time: the session fires what is due - its keep alive.
    void tick() { session_.tick(); }

    // The session's handler: what the venue said back.
    void accepted(auto) {}
    void rejected(native::status reason) { refused_ = static_cast<char>(reason); }
    void ended() {}

    void message(std::string_view packet) {
        if (packet.size() <= sizeof(protocol::message_header)) return;
        auto selector = protocol::message_header::parse(reinterpret_cast<const std::byte*>(packet.data()))->message_type.get().value();
        switch (selector) {
            case static_cast<decltype(selector)>('3'): ++answers_.reject_message; return;
            case static_cast<decltype(selector)>('8'): ++answers_.execution_report_message; return;
            case static_cast<decltype(selector)>('9'): ++answers_.order_cancel_reject_message; return;
            default: return;   // a message this trader's venue does not answer orders with
        }
    }

    const std::string& name() const { return name_; }
    const std::string& session_name() const { return session_name_; }
    const Answers& answers() const { return answers_; }
    bool logged_in() const { return session_.logged_in(); }
    char refused() const { return refused_; }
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
};

}
