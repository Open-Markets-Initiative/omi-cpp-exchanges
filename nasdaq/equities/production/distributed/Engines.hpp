#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>

namespace sim {

// The engines this deployment composes over the venue's symbols, each trading its own, and what routes to them: the
// engine each instrument is traded by, as the instrument store says it in the Instrument Message of each - its place
// among the engines, counted from 1 - heard as the gateway hears every instrument; and the engine an order, a cancel, a
// replace or a reduce goes to by the instrument it names. 0 for an instrument none was heard of, or a frame that names
// none.
inline constexpr std::size_t engines = 2;

// The instruments each engine trades, in the order the venue declares them: what an engine of the venue's, running as
// one of them, is built over.
inline constexpr std::array<std::string_view, 1> boarda_instruments{ "ZVZZT" };
inline constexpr std::array<std::string_view, 2> boardb_instruments{ "ZWZZT", "ZXZZT" };

// The engine each symbol the venue lists is traded by, as its Instrument Message says it: its place among the engines
// this deployment composes, counted from 1, or 0 where it composes none. Every engine hears every instrument, and says
// on only its own; a gateway routes each order by it.
inline constexpr std::uint8_t place_of(std::string_view symbol) {
    if (symbol == "ZVZZT") return 1;
    if (symbol == "ZWZZT") return 2;
    if (symbol == "ZXZZT") return 2;
    return 0;
}

}  // namespace sim
