#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <functional>
#include <string>
#include <string_view>
#include <vector>
#include "protocols/ipc/IpcBus.hpp"
#include "protocols/ipc/IpcTransforms.hpp"
#include "run/Clock.hpp"
#include "protocols/orderentry/Gateway.hpp"
#include "protocols/orderentry/FixInitiator.hpp"
#include "external/orderentry-fix/v3.12/FixText.hpp"
#include "external/deep-iextp/v1.08/messages/application/TradeReportMessage.hpp"
#include "external/deep-iextp/v1.08/messages/application/AuctionInformationMessage.hpp"
#include "external/tops-iextp/v1.66/messages/application/QuoteUpdateMessage.hpp"
#include "external/tops-iextp/v1.66/messages/application/TradeReportMessage.hpp"
#include "external/deepplus-iextp/v1.05/messages/application/OrderExecutedMessage.hpp"

namespace deep_ns = ::iex::iexequities::deep::iextp::v1_08;
namespace tops_ns = ::iex::iexequities::tops::iextp::v1_66;
namespace deepplus_ns = ::iex::iexequities::deepplus::iextp::v1_05;
namespace fix_wire = ::iexequities::order_entry;

// What the venue said on each channel a test listens to, in the order it said it, each message whole: each Ipc
// event the engine framed, and each message a feed's transforms published. An account's session keeps its own.
struct Heard {
    std::vector<std::string> ipc;
    std::vector<std::string> deep;
    std::vector<std::string> tops;
    std::vector<std::string> deepplus;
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

// The venue a test runs on, built afresh for each by the fixture (Fixture.cpp), the one file compiling it: the test is
// handed what it heard, how to send on the Ipc, and each gateway.
void on_venue(const std::function<void(Heard&, const Sender&, sim::orderentry::Gateway<std::function<void(const char*, std::size_t)>>&, sim::orderentry::Gateway<std::function<void(const char*, std::size_t)>>&)>& test);
