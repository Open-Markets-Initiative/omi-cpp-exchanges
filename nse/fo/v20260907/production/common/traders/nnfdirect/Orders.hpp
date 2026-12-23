#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <map>
#include <string>
#include <string_view>
#include <type_traits>
#include <set>
#include <vector>
#include <utility>
#include "external/orderentry-nnfdirect/v9.50/messages/application/OrderEntryRequestMessage.hpp"
#include "external/orderentry-nnfdirect/v9.50/messages/application/OrderCancellationRequestMessage.hpp"
#include "external/orderentry-nnfdirect/v9.50/messages/application/OrderConfirmationMessage.hpp"
#include "external/orderentry-nnfdirect/v9.50/messages/application/OrderResponseMessage.hpp"
#include "external/orderentry-nnfdirect/v9.50/messages/application/OrderCancellationConfirmationOrderEntryBody.hpp"
#include "external/orderentry-nnfdirect/v9.50/messages/application/InvalidMessageLengthResponseMessage.hpp"
#include "external/orderentry-nnfdirect/v9.50/messages/application/OrderModificationConfirmationMessage.hpp"
#include "external/orderentry-nnfdirect/v9.50/messages/application/TradeConfirmationMessage.hpp"
#include "external/orderentry-nnfdirect/v9.50/messages/application/OrderModificationRequestMessage.hpp"
#include "external/orderentry-nnfdirect/v9.50/messages/application/PriceModificationMessage.hpp"
#include "external/orderentry-nnfdirect/v9.50/messages/application/KillSwitchRequestMessage.hpp"
#include "../../protocols/orderentry/nnfdirect/NnfDirectClient.hpp"
#include "../../protocols/ipc/IpcBus.hpp"

namespace sim::traders::nnfdirect {

namespace protocol = ::nseindia::nsefo::orderentry::nnfdirect::v9_50;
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

// What the venue answered, counted by the message each response transform builds (../Complete/Ipc/NseFo.Complete.v20260907.Ipc.Transforms.xml).
struct Answers {
    std::uint64_t order_confirmation_message = 0;
    std::uint64_t order_response_message = 0;
    std::uint64_t order_cancellation_confirmation_order_entry_body = 0;
    std::uint64_t invalid_message_length_response_message = 0;
    std::uint64_t order_modification_confirmation_message = 0;
    std::uint64_t trade_confirmation_message = 0;
};

// A strategy's intent, in the venue's own order-entry messages, on a client session.
template <typename Session>
class Orders {
public:
    explicit Orders(Session& session) : session_(session) {}

    // The instrument this trader trades, of the several the venue does: its first until told.
    void trade(std::int32_t instrument) { instrument_ = instrument; }

    std::uint64_t buy (std::int64_t price, std::uint64_t quantity) { return submit('B', price, quantity); }
    std::uint64_t sell(std::int64_t price, std::uint64_t quantity) { return submit('S', price, quantity); }

    // Give up an order the trader entered, by the number the venue gave it (nnf_order_cancel): one not confirmed yet is
    // given up once it is, and one the venue refused is no order to give up.
    void cancel(std::uint64_t reference) {
        if (const auto numbered = numbers_.find(reference); numbered != numbers_.end()) {
            withdraw(numbered->second);
            return;
        }
        for (auto& entry : waiting_) {
            if (entry.reference == reference) { entry.leaving = true; }
        }
    }

    // The venue took an order and numbered it (nnf_order_confirmation).
    template <typename Answer>
    void numbered(const Answer& said) {
        const auto entry = answered(said);
        if (entry == waiting_.end()) return;   // an order another session of its account entered
        const std::uint64_t number = static_cast<std::uint64_t>(said.fields.order_entry_body.order_number.get().value());
        const bool leaving = entry->leaving;
        numbers_[entry->reference] = number;
        waiting_.erase(entry);
        if (leaving) { withdraw(number); }
    }

    // The venue refused an order: it has no number, and is none of the trader's.
    template <typename Answer>
    void turned_away(const Answer& said) {
        if (const auto entry = answered(said); entry != waiting_.end()) { waiting_.erase(entry); }
    }

    // The venue confirmed a cancel: counted where it names an order the trader asked it to cancel, by the number its confirmation gave.
    template <typename Answer>
    void withdrawn(const Answer& said) {
        const auto asked = asked_.find(static_cast<std::uint64_t>(said.fields.order_entry_body.order_number.get().value()));
        if (asked == asked_.end()) return;   // not one it asked for
        asked_.erase(asked);
        ++confirmed_;
    }

    // The venue refused a cancel, counted by the same number.
    template <typename Answer>
    void kept(const Answer& said) {
        const auto asked = asked_.find(static_cast<std::uint64_t>(said.fields.order_entry_body.order_number.get().value()));
        if (asked == asked_.end()) return;   // not one it asked for
        const auto number = asked->first;
        const bool since = asked->second != acted_[number];   // has it been acted on since the cancel was sent?
        asked_.erase(asked);
        ++refused_;
        // Refused for an activity it had not heard of (nnf_cancel_stale), and has now: asked again, with the one it was told.
        if (since && static_cast<long long>(said.header.transaction_code.get().value()) == 2072 && static_cast<long long>(said.header.error_code.get().value_or(decltype(said.header.error_code)::null_value)) == 16343) { withdraw(number); }
    }

private:
    void withdraw(std::uint64_t number) {
        protocol::order_cancellation_request_message out{};
        out.fields.order_entry_body.order_number.set(static_cast<value_of<decltype(out.fields.order_entry_body.order_number)>>(number));
        out.fields.order_entry_body.last_activity_reference.set(static_cast<value_of<decltype(out.fields.order_entry_body.last_activity_reference)>>(acted_[number]));   // what the venue last said was done to it
        asked_.emplace(number, acted_[number]);
        send(out);
        ++canceled_;
    }

public:
    // The last activity the venue said of an order, which a request on the order states. An answer saying none, as a
    // refusal does, leaves it as it was.
    void acted(std::uint64_t number, std::uint64_t activity) {
        if (activity != 0) { acted_[number] = activity; }
    }

private:
    // The earliest order still unanswered that was entered as an answer restates it.
    template <typename Answer>
    auto answered(const Answer& said) {
        return std::find_if(waiting_.begin(), waiting_.end(), [&](const auto& entry) {
            return entry.sent.fields.order_entry_body.token_no.get().value() == said.fields.order_entry_body.token_no.get().value() && entry.sent.fields.order_entry_body.buy_sell_indicator.get().value() == said.fields.order_entry_body.buy_sell_indicator.get().value() && entry.sent.fields.order_entry_body.volume.get().value() == said.fields.order_entry_body.volume.get().value() && entry.sent.fields.order_entry_body.price.get().value() == said.fields.order_entry_body.price.get().value();
        });
    }

public:


    std::uint64_t entered()  const { return entered_; }
    std::uint64_t canceled() const { return canceled_; }
    std::uint64_t confirmed() const { return confirmed_; }   // the cancels the venue confirmed, under the number it gave the order
    std::uint64_t refused()  const { return refused_; }    // and those it refused, under that number
    bool settled() const { return waiting_.empty() && asked_.empty(); }   // is nothing it sent still unanswered?

private:
    // An order the trader enters, its number left blank for the venue to give (nnf_order_entry).
    // What the trader states of itself on each order, as the venue declares its client.
    void state(protocol::order_entry_request_message& out) const {
        if (username_ == "10001") {
            out.fields.order_entry_body.pan.set("TESTU0001Z");
            out.fields.order_entry_body.nnf_field.set(static_cast<value_of<decltype(out.fields.order_entry_body.nnf_field)>>(111111111111100LL));
        }
        if (username_ == "10002") {
            out.fields.order_entry_body.pan.set("TESTU0002Z");
            out.fields.order_entry_body.nnf_field.set(static_cast<value_of<decltype(out.fields.order_entry_body.nnf_field)>>(111111111111100LL));
        }
        if (username_ == "10003") {
            out.fields.order_entry_body.pan.set("TESTU0003Z");
            out.fields.order_entry_body.nnf_field.set(static_cast<value_of<decltype(out.fields.order_entry_body.nnf_field)>>(111111111111100LL));
        }
    }
    std::string username_;   // the user it enters orders as

public:
    void entered_by(std::string username) { username_ = std::move(username); }

private:
    std::uint64_t submit(char side, std::int64_t price, std::uint64_t quantity) {
        (void)side; (void)price; (void)quantity;
        const std::uint64_t reference = ++next_;
        protocol::order_entry_request_message out{};
        state(out);
        out.fields.order_entry_body.buy_sell_indicator.set(static_cast<value_of<decltype(out.fields.order_entry_body.buy_sell_indicator)>>([](auto value) { switch (static_cast<long long>(value)) { case 'B': return 1; case 'S': return 2; default: return 1; } }(side)));
        out.fields.order_entry_body.volume.set(static_cast<value_of<decltype(out.fields.order_entry_body.volume)>>(quantity));
        out.fields.order_entry_body.price.set(static_cast<value_of<decltype(out.fields.order_entry_body.price)>>(price));
        out.fields.order_entry_body.token_no.set(instrument_);
        out.fields.order_entry_body.st_order_flags.set_ioc(static_cast<long long>(0) == static_cast<long long>(1));
        out.fields.order_entry_body.disclosed_volume.set(static_cast<value_of<decltype(out.fields.order_entry_body.disclosed_volume)>>(0));
        out.fields.order_entry_body.trigger_price.set(static_cast<value_of<decltype(out.fields.order_entry_body.trigger_price)>>(0));
        waiting_.push_back({ reference, out, false });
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
    std::int32_t instrument_ = instrument_id;
    std::uint64_t next_ = 0;
    std::uint64_t entered_ = 0;
    std::uint64_t canceled_ = 0;

    // An order entered that the venue has not answered yet, and whether the trader gave it up meanwhile.
    struct Waiting {
        std::uint64_t reference;
        protocol::order_entry_request_message sent;
        bool leaving;
    };
    std::vector<Waiting> waiting_;
    std::map<std::uint64_t, std::uint64_t> numbers_;   // the number the venue gave each order, by the trader's own reference
    std::multimap<std::uint64_t, std::uint64_t> asked_;   // the orders it asked to cancel and is not answered of, by the venue's number, and the activity each cancel stated
    std::map<std::uint64_t, std::uint64_t> acted_;   // the last activity the venue said of each order, by its number
    std::uint64_t confirmed_ = 0;
    std::uint64_t refused_ = 0;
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
          session_(send, *this), orders_(session_) { orders_.entered_by(username_); }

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
            case static_cast<decltype(selector)>(2073): {
                ++answers_.order_confirmation_message;
                if (packet.size() < fixed_size<protocol::order_confirmation_message>()) return;
                const auto& heard = *protocol::order_confirmation_message::parse(reinterpret_cast<const std::byte*>(packet.data()));
                orders_.acted(static_cast<std::uint64_t>(heard.fields.order_entry_body.order_number.get().value()), static_cast<std::uint64_t>(heard.fields.order_entry_body.last_activity_reference.get().value()));
                orders_.numbered(heard);
                return;
            }
            case static_cast<decltype(selector)>(2231): ++answers_.order_response_message; if (packet.size() >= fixed_size<protocol::order_response_message>()) orders_.turned_away(*protocol::order_response_message::parse(reinterpret_cast<const std::byte*>(packet.data()))); return;
            case static_cast<decltype(selector)>(2042): {
                ++answers_.order_response_message;
                if (packet.size() < fixed_size<protocol::order_response_message>()) return;
                const auto& heard = *protocol::order_response_message::parse(reinterpret_cast<const std::byte*>(packet.data()));
                orders_.acted(static_cast<std::uint64_t>(heard.fields.order_entry_body.order_number.get().value()), static_cast<std::uint64_t>(heard.fields.order_entry_body.last_activity_reference.get().value()));
                return;
            }
            case static_cast<decltype(selector)>(2072): {
                ++answers_.order_response_message;
                if (packet.size() < fixed_size<protocol::order_response_message>()) return;
                const auto& heard = *protocol::order_response_message::parse(reinterpret_cast<const std::byte*>(packet.data()));
                orders_.acted(static_cast<std::uint64_t>(heard.fields.order_entry_body.order_number.get().value()), static_cast<std::uint64_t>(heard.fields.order_entry_body.last_activity_reference.get().value()));
                orders_.kept(heard);
                return;
            }
            case static_cast<decltype(selector)>(9002): ++answers_.order_response_message; return;
            case static_cast<decltype(selector)>(2075): ++answers_.order_cancellation_confirmation_order_entry_body; if (packet.size() >= fixed_size<protocol::order_cancellation_confirmation_order_entry_body>()) orders_.withdrawn(*protocol::order_cancellation_confirmation_order_entry_body::parse(reinterpret_cast<const std::byte*>(packet.data()))); return;
            case static_cast<decltype(selector)>(2322): ++answers_.invalid_message_length_response_message; return;
            case static_cast<decltype(selector)>(2074): {
                ++answers_.order_modification_confirmation_message;
                if (packet.size() < fixed_size<protocol::order_modification_confirmation_message>()) return;
                const auto& heard = *protocol::order_modification_confirmation_message::parse(reinterpret_cast<const std::byte*>(packet.data()));
                orders_.acted(static_cast<std::uint64_t>(heard.fields.order_entry_body.order_number.get().value()), static_cast<std::uint64_t>(heard.fields.order_entry_body.last_activity_reference.get().value()));
                return;
            }
            case static_cast<decltype(selector)>(2212): case static_cast<decltype(selector)>(2222): {
                ++answers_.trade_confirmation_message;
                if (packet.size() < fixed_size<protocol::trade_confirmation_message>()) return;
                const auto& heard = *protocol::trade_confirmation_message::parse(reinterpret_cast<const std::byte*>(packet.data()));
                orders_.acted(static_cast<std::uint64_t>(heard.fields.response_order_number.get().value()), static_cast<std::uint64_t>(heard.fields.last_activity_reference.get().value()));
                return;
            }
            case static_cast<decltype(selector)>(2282): ++answers_.trade_confirmation_message; return;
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
    std::uint64_t cancels_confirmed() const { return orders_.confirmed(); }
    std::uint64_t cancels_refused() const { return orders_.refused(); }
    bool settled() const { return orders_.settled(); }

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
