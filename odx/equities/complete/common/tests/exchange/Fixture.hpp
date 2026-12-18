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
#include "protocols/orderentry/Gateway.hpp"
#include "protocols/ipc/IpcTransforms.hpp"
#include "external/pts-ouch/v2.0/messages/application/EnterOrderMessage.hpp"
#include "external/pts-ouch/v2.0/messages/application/OrderAcceptedMessage.hpp"
#include "external/pts-ouch/v2.0/messages/application/OrderRejectedMessage.hpp"
#include "external/pts-ouch/v2.0/messages/application/OrderExecutedMessage.hpp"
#include "external/pts-ouch/v2.0/messages/application/SystemEventMessage.hpp"
#include "external/pts-ouch/v2.0/messages/application/OrderCanceledMessage.hpp"
#include "external/pts-ouch/v2.0/messages/application/ReplaceOrderMessage.hpp"
#include "external/pts-ouch/v2.0/messages/application/OrderReplacedMessage.hpp"
#include "external/pts-ouch/v2.0/messages/application/CancelOrderMessage.hpp"
#include "external/pts-ouch/v2.0/messages/session/UnsequencedDataPacket.hpp"
#include "external/pts-ouch/v2.0/messages/session/SequencedDataPacket.hpp"
#include "external/pts-itch/v2.2/messages/application/SystemEventMessage.hpp"
#include "external/pts-itch/v2.2/messages/application/TradingStateMessage.hpp"
#include "external/pts-itch/v2.2/messages/application/PriceTickSizeMessage.hpp"
#include "external/pts-itch/v2.2/messages/application/OrderbookDirectoryMessage.hpp"
#include "external/pts-itch/v2.2/messages/application/OrderAddedMessage.hpp"
#include "external/pts-itch/v2.2/messages/application/OrderExecutedMessage.hpp"
#include "external/pts-itch/v2.2/messages/application/OrderDeletedMessage.hpp"
#include "external/pts-itch/v2.2/messages/application/OrderReplacedMessage.hpp"

namespace entry = ::odx::odxequities::pts::ouch::v2_0;
namespace itch_ns = ::odx::odxequities::pts::itch::v2_2;

// What the venue said on each channel a test listens to, in the order it said it, each message whole: each Ipc
// event the engine framed, and each message a feed's transforms published. An account's session keeps its own.
struct Heard {
    std::vector<std::string> ipc;
    std::vector<std::string> itch;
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

// The venue a test runs on, built afresh for each by the fixture (Fixture.cpp), the one file compiling it: the test is
// handed what it heard, how to send on the Ipc, and each gateway.
void on_venue(const std::function<void(Heard&, const Sender&, sim::orderentry::Gateway<std::function<void(const char*, std::size_t)>>&, sim::orderentry::Gateway<std::function<void(const char*, std::size_t)>>&)>& test);
