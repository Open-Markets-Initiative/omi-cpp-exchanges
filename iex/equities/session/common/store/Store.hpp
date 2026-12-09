#pragma once

#include "protocols/ipc/IpcBus.hpp"

#include <boost/program_options.hpp>

#include <algorithm>
#include <array>
#include <charconv>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <functional>
#include <limits>
#include <map>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>
#include <type_traits>
#include <utility>
#include <vector>

namespace sim::components {

// One instrument as the venue's instruments file states it: the board of the instrument model it is on - none for
// the model's unnamed board - its symbol, and each other fact the file states of it, as text: a number as its digits,
// whether it is suspended as True or False.
struct Stated {
    std::string board;
    std::string symbol;
    std::map<std::string, std::string, std::less<>> facts;
};

// An instrument as a refusal names it.
inline std::string named(const Stated& instrument) {
    return instrument.board.empty() ? "instrument " + instrument.symbol : "instrument " + instrument.symbol + " on board " + instrument.board;
}

// A refusal of an instrument, by name: the venue does not start.
[[noreturn]] inline void refuse(const Stated& instrument, const std::string& why) { throw std::runtime_error(named(instrument) + ": " + why); }

// Every instrument the file at `path` states, in its order: each section, read by Boost.Program_options, its keys
// as written - its board and symbol, and each fact. A file that is not there, a key outside any section, and an
// instrument stating no symbol are refused.
inline std::vector<Stated> read_instruments(const std::string& path) {
    std::ifstream in(path);
    if (!in) {
        throw std::runtime_error("[instruments] file names " + path + ", and there is no such file: it is written from the venue's instrument model");
    }
    const boost::program_options::options_description none;
    const auto parsed = boost::program_options::parse_config_file(in, none, /*allow_unregistered*/true);
    std::vector<Stated> file;
    std::string section;
    for (const auto& option : parsed.options) {
        const std::string& key = option.string_key;
        const auto dot = key.rfind('.');
        if (dot == std::string::npos) throw std::runtime_error(path + ": " + key + " is in no instrument's section");
        const std::string value = option.value.empty() ? std::string() : option.value.front();
        if (file.empty() || key.compare(0, dot, section) != 0 || section.size() != dot) {
            section = key.substr(0, dot);
            file.emplace_back();
        }
        Stated& instrument = file.back();
        const std::string name = key.substr(dot + 1);
        if (name == "Board") {
            instrument.board = value;
        } else if (name == "Symbol") {
            instrument.symbol = value;
        } else if (name == "Suspended") {
            if (value != "true" && value != "false") throw std::runtime_error(path + ": [" + section + "] Suspended is true or false, not " + value);
            instrument.facts[name] = value == "true" ? "True" : "False";
        } else {
            instrument.facts[name] = value;
        }
    }
    for (const auto& instrument : file) {
        if (instrument.symbol.empty()) throw std::runtime_error(path + ": an instrument states no Symbol");
    }
    return file;
}

// A fact the file states of an instrument, its board and symbol among them; none where it states none.
inline const std::string* stated(const Stated& instrument, std::string_view fact) {
    if (fact == "Symbol") return &instrument.symbol;
    if (fact == "Board") return instrument.board.empty() ? nullptr : &instrument.board;
    const auto at = instrument.facts.find(fact);
    return at == instrument.facts.end() ? nullptr : &at->second;
}

// A fact as a whole number a field of type Held holds, refused where it is not one or does not fit.
template <typename Held>
Held whole(const Stated& instrument, std::string_view fact, const std::string& text) {
    long long number = 0;
    const char* end = text.data() + text.size();
    const auto parsed = std::from_chars(text.data(), end, number);
    if (parsed.ec != std::errc{} || parsed.ptr != end) refuse(instrument, "its " + std::string(fact) + " is '" + text + "', and the Instrument Message holds a whole number");
    if (std::cmp_less(number, std::numeric_limits<Held>::min()) || std::cmp_greater(number, std::numeric_limits<Held>::max())) {
        refuse(instrument, "its " + std::string(fact) + " is " + text + ", which the Instrument Message's field for it cannot hold");
    }
    return static_cast<Held>(number);
}

// A fact as text a field of `size` characters holds, refused where it is longer or is not plain text.
inline std::string_view text_of(const Stated& instrument, std::string_view fact, const std::string& text, std::size_t size) {
    if (text.size() > size || std::any_of(text.begin(), text.end(), [](char c) { return static_cast<unsigned char>(c) > 0x7F; })) {
        refuse(instrument, "its " + std::string(fact) + " is '" + text + "', which is not text the Instrument Message's field of " + std::to_string(size) + " character(s) holds");
    }
    return text;
}

// A fact as the one character a field holds.
inline char character_of(const Stated& instrument, std::string_view fact, const std::string& text) {
    if (text.size() != 1) refuse(instrument, "its " + std::string(fact) + " is '" + text + "', and the Instrument Message holds one character of it");
    return text[0];
}

// The Instrument Message saying an instrument: its symbol, and each fact the message holds, set from what the file states - a fact
// the message cannot leave unstated, or states as nothing it can hold, refused by name.
inline ipc_ns::instrument_message message_of(const Stated& s) {
    ipc_ns::instrument_message m{};
    m.symbol.set(std::string_view{s.symbol});
    {   // Reference: Instrument = Reference
        using held = std::remove_cvref_t<decltype(m.reference.get().value())>;
        if (const std::string* text = stated(s, "Reference")) {
            m.reference.set(whole<held>(s, "Reference", *text));
        } else {
            refuse(s, "it states no Reference, which its Instrument Message holds in Reference (a field marked Instrument = Reference) and cannot leave unstated");
        }
    }
    {   // Flags: Instrument = Flags
        using held = std::remove_cvref_t<decltype(m.flags.get().value())>;
        if (const std::string* text = stated(s, "Flags")) {
            m.flags.set(whole<held>(s, "Flags", *text));
        } else {
            refuse(s, "it states no Flags, which its Instrument Message holds in Flags (a field marked Instrument = Flags) and cannot leave unstated");
        }
    }
    {   // Round Lot: Instrument = Rules/RoundLot
        using held = std::remove_cvref_t<decltype(m.round_lot.get().value())>;
        if (const std::string* text = stated(s, "Rules/RoundLot")) {
            m.round_lot.set(whole<held>(s, "Rules/RoundLot", *text));
        } else {
            refuse(s, "it states no Rules/RoundLot, which its Instrument Message holds in Round Lot (a field marked Instrument = Rules/RoundLot) and cannot leave unstated");
        }
    }
    {   // Luld Tier: Instrument = LuldTier
        using held = std::remove_cvref_t<decltype(m.luld_tier.get().value())>;
        if (const std::string* text = stated(s, "LuldTier")) {
            if (*text == "0") {
                m.luld_tier.set(static_cast<held>(0));
            } else if (*text == "1") {
                m.luld_tier.set(static_cast<held>(1));
            } else if (*text == "2") {
                m.luld_tier.set(static_cast<held>(2));
            } else if (*text == "Not Applicable") {
                m.luld_tier.set(static_cast<held>(0));
            } else if (*text == "Tier 1 Nms Stock") {
                m.luld_tier.set(static_cast<held>(1));
            } else if (*text == "Tier 2 Nms Stock") {
                m.luld_tier.set(static_cast<held>(2));
            } else {
                refuse(s, "its LuldTier is '" + *text + "', and the Instrument Message's Luld Tier codes no such value (it codes '0', '1', '2')");
            }
        } else {
            refuse(s, "it states no LuldTier, which its Instrument Message holds in Luld Tier (a field marked Instrument = LuldTier) and cannot leave unstated");
        }
    }
    {   // Short Sale Test: Instrument = State/ShortSaleTest
        using held = std::remove_cvref_t<decltype(m.short_sale_test.get().value())>;
        if (const std::string* text = stated(s, "State/ShortSaleTest")) {
            if (*text == "False") {
                m.short_sale_test.set(ipc_ns::short_sale_test::enum_type::not_in_effect);
            } else if (*text == "True") {
                m.short_sale_test.set(ipc_ns::short_sale_test::enum_type::in_effect);
            } else {
                refuse(s, "its State/ShortSaleTest is '" + *text + "', and no value of the Instrument Message's Short Sale Test is marked State/ShortSaleTest = it (they are marked False, True)");
            }
        } else {
            refuse(s, "it states no State/ShortSaleTest, which its Instrument Message holds in Short Sale Test (a field marked Instrument = State/ShortSaleTest) and cannot leave unstated");
        }
    }
    {   // Halted: Instrument = State/Halted
        using held = std::remove_cvref_t<decltype(m.halted.get().value())>;
        if (const std::string* text = stated(s, "State/Halted")) {
            if (*text == "False") {
                m.halted.set(ipc_ns::halted::enum_type::trading_on_iex);
            } else if (*text == "True") {
                m.halted.set(ipc_ns::halted::enum_type::trading_halted_across_all_us_equity_markets);
            } else {
                refuse(s, "its State/Halted is '" + *text + "', and no value of the Instrument Message's Halted is marked State/Halted = it (they are marked False, True)");
            }
        } else {
            refuse(s, "it states no State/Halted, which its Instrument Message holds in Halted (a field marked Instrument = State/Halted) and cannot leave unstated");
        }
    }
    {   // Operational Halt: Instrument = State/OperationalHalt
        using held = std::remove_cvref_t<decltype(m.operational_halt.get().value())>;
        if (const std::string* text = stated(s, "State/OperationalHalt")) {
            if (*text == "False") {
                m.operational_halt.set(ipc_ns::operational_halt::enum_type::not_operationally_halted_on_iex);
            } else if (*text == "True") {
                m.operational_halt.set(ipc_ns::operational_halt::enum_type::iex_specific_operational_trading_halt);
            } else {
                refuse(s, "its State/OperationalHalt is '" + *text + "', and no value of the Instrument Message's Operational Halt is marked State/OperationalHalt = it (they are marked False, True)");
            }
        } else {
            refuse(s, "it states no State/OperationalHalt, which its Instrument Message holds in Operational Halt (a field marked Instrument = State/OperationalHalt) and cannot leave unstated");
        }
    }
    {   // Retail Liquidity: Instrument = State/RetailLiquidity
        using held = std::remove_cvref_t<decltype(m.retail_liquidity.get().value())>;
        if (const std::string* text = stated(s, "State/RetailLiquidity")) {
            if (*text == "False") {
                m.retail_liquidity.set(ipc_ns::retail_liquidity::enum_type::not_applicable);
            } else {
                refuse(s, "its State/RetailLiquidity is '" + *text + "', and no value of the Instrument Message's Retail Liquidity is marked State/RetailLiquidity = it (they are marked False)");
            }
        } else {
            refuse(s, "it states no State/RetailLiquidity, which its Instrument Message holds in Retail Liquidity (a field marked Instrument = State/RetailLiquidity) and cannot leave unstated");
        }
    }
    {   // Number Prefix: Instrument = NumberPrefix
        using held = std::remove_cvref_t<decltype(m.number_prefix.get().value())>;
        if (const std::string* text = stated(s, "NumberPrefix")) {
            m.number_prefix.set(whole<held>(s, "NumberPrefix", *text));
        } else {
            refuse(s, "it states no NumberPrefix, which its Instrument Message holds in Number Prefix (a field marked Instrument = NumberPrefix) and cannot leave unstated");
        }
    }
    return m;
}

// The venue's boards as its settings select instruments on them, in the order they are selected: the key each is
// selected by in [instruments], the board of the instrument model it takes them from - none for the model's
// unnamed board - and the engine that trades them, by its place in the venue's order of them.
struct Selecting {
    std::string_view key;
    std::string_view board;
    std::size_t engine;
};
inline constexpr std::array<Selecting, 1> selecting{ {
    { "symbols", "", 0 }
} };

// One instrument the store lists: the engine it is said to, and the message saying it.
struct Listed {
    std::size_t engine;
    ipc_ns::instrument_message message;
};

// What the store lists: each instrument the file at `given` states that `selected` selects - board by board, its
// symbols in the order given, separated by blanks - in that order, which is the order the store says them in. Each
// message also says how many it lists for its engine, which is how long each component hearing them waits. A symbol
// the file does not list, one selected twice, none selected at all, and one the engine keeps no book of are refused.
// A relative path is relative to the exchange's directory, wherever the venue is run from.
inline std::vector<Listed> listed(const std::string& given, const std::array<std::string, 1>& selected) {
    const std::string path = std::filesystem::path(given).is_relative() ? (std::filesystem::path(SIM_EXCHANGE_DIRECTORY) / given).lexically_normal().string() : given;
    const std::vector<Stated> file = read_instruments(path);
    std::vector<Listed> listing;
    std::vector<std::pair<std::string_view, std::string>> taken;
    for (std::size_t at = 0; at < selecting.size(); ++at) {
        std::istringstream symbols(selected[at]);
        for (std::string symbol; symbols >> symbol;) {
            const auto found = std::find_if(file.begin(), file.end(), [&](const Stated& each) { return each.board == selecting[at].board && each.symbol == symbol; });
            if (found == file.end()) {
                throw std::runtime_error("[instruments] " + std::string(selecting[at].key) + " selects " + symbol + ", which " + path + " does not list" + (selecting[at].board.empty() ? std::string() : " on board " + std::string(selecting[at].board)));
            }
            if (std::find(taken.begin(), taken.end(), std::pair{ selecting[at].board, symbol }) != taken.end()) refuse(*found, "[instruments] selects it twice");
            taken.emplace_back(selecting[at].board, symbol);
            if (std::find(sim::instruments.begin(), sim::instruments.end(), std::string_view{(*found).symbol}) == sim::instruments.end()) {
                refuse(*found, "it is selected, and the engine keeps no book of it: its books are the instruments its declaration lists, and the store lists none other");
            }
            listing.push_back(Listed{ selecting[at].engine, message_of(*found) });
        }
    }
    if (listing.empty()) throw std::runtime_error("[instruments] selects no instrument of " + path + ", and a venue lists at least one");
    for (auto& each : listing) {
        const auto count = std::count_if(listing.begin(), listing.end(), [&](const Listed& other) { return other.engine == each.engine; });
        each.message.listed.set(static_cast<std::remove_cvref_t<decltype(each.message.listed.get().value())>>(count));
    }
    return listing;
}

// The same, as a venue starting calls it: a refusal is said, and the process stops before anything else starts.
inline std::vector<Listed> listed_or_stop(const std::string& path, const std::array<std::string, 1>& selected) {
    try {
        return listed(path, selected);
    } catch (const std::runtime_error& refused) {
        std::fprintf(stderr, "instrument store: %s\n", refused.what());
        std::exit(1);
    }
}

// The venue's instrument store: every instrument it lists, said once as the venue starts in an Instrument Message of
// its own, in the order listed, to the sequencer of the engine that trades it, which puts every one in its engine's
// order before anything else. The engine says each on to the gateways and the feeds.
template <typename Emit>
class Store {
public:
    // Where each instrument goes: emit(engine, bytes, length), the engine its place in the venue's order of them.
    Store(Emit emit, std::vector<Listed> listing) : emit_(std::move(emit)), listing_(std::move(listing)) {}

    Store(const Store&)            = delete;
    Store& operator=(const Store&) = delete;

    // How many instruments it lists.
    std::size_t listed() const { return listing_.size(); }

    // One pass: every instrument said, the first time; nothing after. False once they have been, which is
    // what tells a component thread to back off.
    bool step() {
        if (told_) return false;
        told_ = true;
        for (auto& each : listing_) say(each);
        return true;
    }

    // How many instruments it has said.
    std::size_t said() const { return said_; }

private:
    // One instrument, framed and said to the engine that trades it.
    void say(Listed& each) {
        each.message.timestamp.set(send_time_nanos());
        auto to = [this, engine = each.engine](const char* bytes, std::size_t length) { emit_(engine, bytes, length); };
        detail_ipc::emit_framed(to, IpcType::Instrument, each.message);
        ++said_;
    }

    Emit                emit_;
    std::vector<Listed> listing_;
    bool                told_ = false;   // every instrument said
    std::size_t         said_ = 0;       // how many
};

}