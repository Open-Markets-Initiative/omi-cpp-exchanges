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
#include "external/totalview-itch/v5.0.2026/messages/application/OrderDeleteMessage.hpp"
#include "external/totalview-itch/v5.0.2026/messages/application/RegShoShortSalePriceTestRestrictedIndicatorMessage.hpp"
#include "external/totalview-itch/v5.0.2026/messages/application/BrokenTradeMessage.hpp"

namespace totalview_ns = ::nasdaq::nsmequities::totalview::itch::v5_0_2026;

// What the part said, in the order it said it, each message whole: each Ipc message it framed, and each message a feed's
// transforms published.
struct Heard {
    std::vector<std::string> ipc;
    std::vector<std::string> totalview;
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

// How a test sends a message on the Ipc: framed as the venue's components frame it, and handed to the part.
struct Sender {
    const std::function<void(const char*, std::size_t)>& to_engine;
    template <typename Message>
    void operator()(char kind, const Message& message) const { sim::detail_ipc::emit_framed(to_engine, kind, message); }
};

// Each part a test may run on, alone and built afresh for each by the fixture (Fixture.cpp), the one file compiling it: the
// test is handed what the part said and how to send it a message.
void on_engine(const std::function<void(Heard&, const Sender&)>& test);
void on_inbound(const std::function<void(Heard&, const Sender&)>& test);
void on_outbound(const std::function<void(Heard&, const Sender&)>& test);
void on_totalview(const std::function<void(Heard&, const Sender&)>& test);
