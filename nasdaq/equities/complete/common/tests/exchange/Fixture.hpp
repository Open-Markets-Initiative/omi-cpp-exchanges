#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <functional>
#include <memory>
#include <string>
#include <string_view>
#include <system_error>
#include <unistd.h>
#include <utility>
#include <vector>
#include "protocols/ipc/IpcBus.hpp"
#include "protocols/orderentry/Gateway.hpp"
#include "protocols/ipc/IpcTransforms.hpp"
#include "run/Clock.hpp"
#include "protocols/orderentry/fix/Gateway.hpp"
#include "protocols/orderentry/fix/FixInitiator.hpp"
#include "external/orderentry-fix/v4.2/FixText.hpp"
#include "protocols/orderentry/Gateway.hpp"
#include "run/Wire.hpp"
#include "external/orders-ouch/v5.0/messages/application/EnterOrderMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/RejectedOrderMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/OrderAcceptedMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/ReplaceOrderMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/OrderExecutedMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/CanceledMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/ReplacedMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/CancelOrderMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/ModifyOrderMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/OrderModifiedMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/DisableOrderEntryRequestMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/DisableOrderEntryResponseMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/EnableOrderEntryRequestMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/EnableOrderEntryResponseMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/AiqCanceledMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/MassCancelRequestMessage.hpp"
#include "external/orders-ouch/v5.0/messages/application/MassCancelResponseMessage.hpp"
#include "external/orders-ouch/v5.0/messages/session/UnsequencedDataPacket.hpp"
#include "external/orders-ouch/v5.0/messages/session/SequencedDataPacket.hpp"
#include "external/totalview-itch/v5.0.2026/messages/application/AddOrderNoMpidAttributionMessage.hpp"
#include "external/totalview-itch/v5.0.2026/messages/application/NonCrossTradeMessage.hpp"
#include "external/totalview-itch/v5.0.2026/messages/application/CrossTradeMessage.hpp"
#include "external/totalview-itch/v5.0.2026/messages/application/SystemEventMessage.hpp"
#include "external/totalview-itch/v5.0.2026/messages/application/OrderExecutedWithPriceMessage.hpp"
#include "external/totalview-itch/v5.0.2026/messages/application/AddOrderWithMpidAttributionMessage.hpp"
#include "external/totalview-itch/v5.0.2026/messages/application/OperationalHaltMessage.hpp"

namespace entry = ::nasdaq::nsmequities::orders::ouch::v5_0;
namespace totalview_ns = ::nasdaq::nsmequities::totalview::itch::v5_0_2026;
namespace fix_wire = ::nsmequities::order_entry;

// What the venue said on each channel a test listens to, in the order it said it, each message whole: each Ipc
// event the engine framed, and each message a feed's transforms published. An account's session keeps its own.
struct Heard {
    std::vector<std::string> ipc;
    std::vector<std::string> totalview;
    std::size_t backlog = 0;   // what the venue's gateways hold unread, as a test says it (<Backlog>): their backlog rule measures it
};

// The messages said on a channel from a place on, of the kind a test looks at, in the order they were said.
template <typename Kind>
std::vector<std::string> said(const std::vector<std::string>& channel, std::size_t from, Kind is) {
    std::vector<std::string> kept;
    for (std::size_t at = from; at < channel.size(); ++at) {
        if (is(channel[at])) { kept.push_back(channel[at]); }
    }
    return kept;
}

// How a test sends a message on the Ipc: framed as the venue's components frame it, and handed to the engine.
struct Sender {
    const std::function<void(const char*, std::size_t)>& to_engine;
    template <typename Message>
    void operator()(char kind, const Message& message) const { sim::detail_ipc::emit_framed(to_engine, kind, message); }
};

// A FIX client's handler: every message the venue sent it after its logon, whole, in the order sent.
struct FixTold {
    std::vector<std::string>& kept;
    void login_accepted() {}
    void login_refused() {}
    void logout() {}
    void message(std::string_view, std::string_view text) { kept.emplace_back(text); }
};

// One field of a FIX message's body, tag=value closed by SOH.
inline void fix_put(std::string& body, std::uint32_t tag, std::string_view value) {
    body += std::to_string(tag);
    body += '=';
    body += value;
    body += '\x01';
}

// Is a FIX field's text the value a test states: the same text, or the same number where both are numbers (1 and 1.00).
inline bool fix_said(std::string_view got, std::string_view want) {
    if (got == want) { return true; }
    const auto number = [](std::string_view text, long double& value) {
        if (text.empty()) { return false; }
        std::string held(text);
        char* end = nullptr;
        value = std::strtold(held.c_str(), &end);
        return end == held.c_str() + held.size();
    };
    long double a = 0, b = 0;
    return number(got, a) && number(want, b) && a == b;
}

// An order router the tests' clients log on at, and the gateway it enters their orders at, joined as one process joins
// them: what either writes the other is read before a test goes on, and never inside the call that wrote it. The router
// may be stopped part way through a test, and made again as it was first made; until it is stopped, its line may lose what
// it writes its gateway, or what it is answered.
template <typename Router, typename Gateway>
struct Joined {
    std::unique_ptr<Router>                  router;
    sim::Wire&                               line;
    Gateway&                                 gateway;
    std::function<std::unique_ptr<Router>()> made;
    bool loses_requests = false;
    bool loses_answers  = false;

    template <typename Reply>
    std::size_t connect(Reply&& reply) { return router->connect(std::forward<Reply>(reply)); }
    void on_bytes(const std::size_t client, const char* bytes, const std::size_t length) { router->on_bytes(client, bytes, length); settle(); }
    void disconnect(const std::size_t client) { router->disconnect(client); settle(); }
    bool ended(const std::size_t client) const { return router->ended(client); }

    // Stopped as a process killed is: what it held is gone, and so are its connections.
    void stop() {
        router.reset();
        line.hang();
        loses_requests = loses_answers = false;
        settle();
    }

    void start() { router = made(); settle(); }

    void settle() {
        const auto lost = [](std::string_view) {};
        for (bool worked = true; worked; ) {
            worked = loses_answers ? line.answered.read(lost) : router && line.poll(*router);
            worked = (loses_requests ? line.asked.read(lost) : line.serve(gateway)) || worked;
        }
    }
};

// The journal a gateway keeps in a test, taken away before it and after it.
struct Kept {
    std::string path;

    explicit Kept(std::string at) : path(std::move(at)) { std::filesystem::remove(path); }
    ~Kept() { std::error_code failed; std::filesystem::remove(path, failed); }
    Kept(const Kept&)            = delete;
    Kept& operator=(const Kept&) = delete;
};

// What a FIX message states, its number included, without what its being sent again changes: when it was sent, that it may
// be a duplicate, and so its length and checksum (52, 122, 43, 9, 10).
inline std::string fix_stated(std::string_view text) {
    std::string stated;
    while (!text.empty()) {
        const auto field = text.substr(0, text.find('\x01') + 1);
        if (field.empty()) { break; }
        text.remove_prefix(field.size());
        const auto tag = std::strtoul(std::string(field).c_str(), nullptr, 10);
        if (tag == 9 || tag == 10 || tag == 43 || tag == 52 || tag == 122) { continue; }
        stated.append(field.substr(0, field.size() - 1)).push_back('|');
    }
    return stated;
}

// The venue a test runs on, built afresh for each by the fixture (Fixture.cpp), the one file compiling it: the test is
// handed what it heard, how to send on the Ipc, and each gateway.
void on_venue(const std::function<void(Heard&, const Sender&, sim::orderentry::Gateway<std::function<void(const char*, std::size_t)>>&, sim::orderentry::Gateway<std::function<void(const char*, std::size_t)>>&, sim::orderentry::Gateway<std::function<void(const char*, std::size_t)>>&, sim::orderentry::Gateway<std::function<void(const char*, std::size_t)>>&, sim::orderentry::Gateway<std::function<void(const char*, std::size_t)>>&, Joined<sim::orderentry::fix::Gateway<>, sim::orderentry::Gateway<std::function<void(const char*, std::size_t)>>>&, Joined<sim::orderentry::fix::Gateway<>, sim::orderentry::Gateway<std::function<void(const char*, std::size_t)>>>&)>& test);
