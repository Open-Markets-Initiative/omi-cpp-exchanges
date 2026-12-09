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
    {   // Locate: Instrument = Locate
        using held = std::remove_cvref_t<decltype(m.locate.get().value())>;
        if (const std::string* text = stated(s, "Locate")) {
            m.locate.set(whole<held>(s, "Locate", *text));
        } else {
            refuse(s, "it states no Locate, which its Instrument Message holds in Locate (a field marked Instrument = Locate) and cannot leave unstated");
        }
    }
    {   // Reference: Instrument = Reference
        using held = std::remove_cvref_t<decltype(m.reference.get().value())>;
        if (const std::string* text = stated(s, "Reference")) {
            m.reference.set(whole<held>(s, "Reference", *text));
        } else {
            refuse(s, "it states no Reference, which its Instrument Message holds in Reference (a field marked Instrument = Reference) and cannot leave unstated");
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
    {   // Round Lots Only: Instrument = RoundLotsOnly
        using held = std::remove_cvref_t<decltype(m.round_lots_only.get().value())>;
        if (const std::string* text = stated(s, "RoundLotsOnly")) {
            if (*text == "Y") {
                m.round_lots_only.set(static_cast<held>('Y'));
            } else if (*text == "N") {
                m.round_lots_only.set(static_cast<held>('N'));
            } else if (*text == "Yes") {
                m.round_lots_only.set(static_cast<held>('Y'));
            } else if (*text == "No") {
                m.round_lots_only.set(static_cast<held>('N'));
            } else {
                refuse(s, "its RoundLotsOnly is '" + *text + "', and the Instrument Message's Round Lots Only codes no such value (it codes 'Y', 'N')");
            }
        } else {
            refuse(s, "it states no RoundLotsOnly, which its Instrument Message holds in Round Lots Only (a field marked Instrument = RoundLotsOnly) and cannot leave unstated");
        }
    }
    {   // Market Category: Instrument = MarketCategory
        using held = std::remove_cvref_t<decltype(m.market_category.get().value())>;
        if (const std::string* text = stated(s, "MarketCategory")) {
            if (*text == "Q") {
                m.market_category.set(static_cast<held>('Q'));
            } else if (*text == "G") {
                m.market_category.set(static_cast<held>('G'));
            } else if (*text == "S") {
                m.market_category.set(static_cast<held>('S'));
            } else if (*text == "N") {
                m.market_category.set(static_cast<held>('N'));
            } else if (*text == "A") {
                m.market_category.set(static_cast<held>('A'));
            } else if (*text == "P") {
                m.market_category.set(static_cast<held>('P'));
            } else if (*text == "M") {
                m.market_category.set(static_cast<held>('M'));
            } else if (*text == "Z") {
                m.market_category.set(static_cast<held>('Z'));
            } else if (*text == "V") {
                m.market_category.set(static_cast<held>('V'));
            } else if (*text == "F") {
                m.market_category.set(static_cast<held>('F'));
            } else if (*text == " ") {
                m.market_category.set(static_cast<held>(' '));
            } else if (*text == "Nasdaq Global Select Market") {
                m.market_category.set(static_cast<held>('Q'));
            } else if (*text == "Nasdaq Global Market") {
                m.market_category.set(static_cast<held>('G'));
            } else if (*text == "Nasdaq Capital Market") {
                m.market_category.set(static_cast<held>('S'));
            } else if (*text == "Nyse") {
                m.market_category.set(static_cast<held>('N'));
            } else if (*text == "Nyse American") {
                m.market_category.set(static_cast<held>('A'));
            } else if (*text == "Nyse Arca") {
                m.market_category.set(static_cast<held>('P'));
            } else if (*text == "Nyse Texas") {
                m.market_category.set(static_cast<held>('M'));
            } else if (*text == "Bats Z") {
                m.market_category.set(static_cast<held>('Z'));
            } else if (*text == "Investors Exchange") {
                m.market_category.set(static_cast<held>('V'));
            } else if (*text == "Texas Exchange") {
                m.market_category.set(static_cast<held>('F'));
            } else if (*text == "Not Available") {
                m.market_category.set(static_cast<held>(' '));
            } else {
                refuse(s, "its MarketCategory is '" + *text + "', and the Instrument Message's Market Category codes no such value (it codes 'Q', 'G', 'S', 'N', 'A', 'P', 'M', 'Z', 'V', 'F', ' ')");
            }
        } else {
            refuse(s, "it states no MarketCategory, which its Instrument Message holds in Market Category (a field marked Instrument = MarketCategory) and cannot leave unstated");
        }
    }
    {   // Financial Status: Instrument = FinancialStatus
        using held = std::remove_cvref_t<decltype(m.financial_status.get().value())>;
        if (const std::string* text = stated(s, "FinancialStatus")) {
            if (*text == "D") {
                m.financial_status.set(static_cast<held>('D'));
            } else if (*text == "E") {
                m.financial_status.set(static_cast<held>('E'));
            } else if (*text == "Q") {
                m.financial_status.set(static_cast<held>('Q'));
            } else if (*text == "S") {
                m.financial_status.set(static_cast<held>('S'));
            } else if (*text == "G") {
                m.financial_status.set(static_cast<held>('G'));
            } else if (*text == "H") {
                m.financial_status.set(static_cast<held>('H'));
            } else if (*text == "J") {
                m.financial_status.set(static_cast<held>('J'));
            } else if (*text == "K") {
                m.financial_status.set(static_cast<held>('K'));
            } else if (*text == "C") {
                m.financial_status.set(static_cast<held>('C'));
            } else if (*text == "N") {
                m.financial_status.set(static_cast<held>('N'));
            } else if (*text == " ") {
                m.financial_status.set(static_cast<held>(' '));
            } else if (*text == "Deficient") {
                m.financial_status.set(static_cast<held>('D'));
            } else if (*text == "Delinquent") {
                m.financial_status.set(static_cast<held>('E'));
            } else if (*text == "Bankrupt") {
                m.financial_status.set(static_cast<held>('Q'));
            } else if (*text == "Suspended") {
                m.financial_status.set(static_cast<held>('S'));
            } else if (*text == "Deficient And Bankrupt") {
                m.financial_status.set(static_cast<held>('G'));
            } else if (*text == "Deficient And Delinquent") {
                m.financial_status.set(static_cast<held>('H'));
            } else if (*text == "Delinquent And Bankrupt") {
                m.financial_status.set(static_cast<held>('J'));
            } else if (*text == "Deficient Delinquent And Bankrupt") {
                m.financial_status.set(static_cast<held>('K'));
            } else if (*text == "Creations And Redemptions Suspended") {
                m.financial_status.set(static_cast<held>('C'));
            } else if (*text == "Normal") {
                m.financial_status.set(static_cast<held>('N'));
            } else if (*text == "Not Available") {
                m.financial_status.set(static_cast<held>(' '));
            } else {
                refuse(s, "its FinancialStatus is '" + *text + "', and the Instrument Message's Financial Status codes no such value (it codes 'D', 'E', 'Q', 'S', 'G', 'H', 'J', 'K', 'C', 'N', ' ')");
            }
        } else {
            refuse(s, "it states no FinancialStatus, which its Instrument Message holds in Financial Status (a field marked Instrument = FinancialStatus) and cannot leave unstated");
        }
    }
    {   // Issue Classification: Instrument = IssueClassification
        using held = std::remove_cvref_t<decltype(m.issue_classification.get().value())>;
        if (const std::string* text = stated(s, "IssueClassification")) {
            if (*text == "A") {
                m.issue_classification.set(static_cast<held>('A'));
            } else if (*text == "B") {
                m.issue_classification.set(static_cast<held>('B'));
            } else if (*text == "C") {
                m.issue_classification.set(static_cast<held>('C'));
            } else if (*text == "F") {
                m.issue_classification.set(static_cast<held>('F'));
            } else if (*text == "I") {
                m.issue_classification.set(static_cast<held>('I'));
            } else if (*text == "L") {
                m.issue_classification.set(static_cast<held>('L'));
            } else if (*text == "N") {
                m.issue_classification.set(static_cast<held>('N'));
            } else if (*text == "O") {
                m.issue_classification.set(static_cast<held>('O'));
            } else if (*text == "P") {
                m.issue_classification.set(static_cast<held>('P'));
            } else if (*text == "Q") {
                m.issue_classification.set(static_cast<held>('Q'));
            } else if (*text == "R") {
                m.issue_classification.set(static_cast<held>('R'));
            } else if (*text == "S") {
                m.issue_classification.set(static_cast<held>('S'));
            } else if (*text == "T") {
                m.issue_classification.set(static_cast<held>('T'));
            } else if (*text == "U") {
                m.issue_classification.set(static_cast<held>('U'));
            } else if (*text == "V") {
                m.issue_classification.set(static_cast<held>('V'));
            } else if (*text == "W") {
                m.issue_classification.set(static_cast<held>('W'));
            } else if (*text == "American Depositary Share") {
                m.issue_classification.set(static_cast<held>('A'));
            } else if (*text == "Bond") {
                m.issue_classification.set(static_cast<held>('B'));
            } else if (*text == "Common Stock") {
                m.issue_classification.set(static_cast<held>('C'));
            } else if (*text == "Depository Receipt") {
                m.issue_classification.set(static_cast<held>('F'));
            } else if (*text == "Sec 144 A") {
                m.issue_classification.set(static_cast<held>('I'));
            } else if (*text == "Limited Partnership") {
                m.issue_classification.set(static_cast<held>('L'));
            } else if (*text == "Notes") {
                m.issue_classification.set(static_cast<held>('N'));
            } else if (*text == "Ordinary Share") {
                m.issue_classification.set(static_cast<held>('O'));
            } else if (*text == "Preferred Stock") {
                m.issue_classification.set(static_cast<held>('P'));
            } else if (*text == "Other Securities") {
                m.issue_classification.set(static_cast<held>('Q'));
            } else if (*text == "Right") {
                m.issue_classification.set(static_cast<held>('R'));
            } else if (*text == "Shares Of Beneficial Interest") {
                m.issue_classification.set(static_cast<held>('S'));
            } else if (*text == "Convertible Debenture") {
                m.issue_classification.set(static_cast<held>('T'));
            } else if (*text == "Unit") {
                m.issue_classification.set(static_cast<held>('U'));
            } else if (*text == "Units Of Beneficial Interest") {
                m.issue_classification.set(static_cast<held>('V'));
            } else if (*text == "Warrant") {
                m.issue_classification.set(static_cast<held>('W'));
            } else {
                refuse(s, "its IssueClassification is '" + *text + "', and the Instrument Message's Issue Classification codes no such value (it codes 'A', 'B', 'C', 'F', 'I', 'L', 'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W')");
            }
        } else {
            refuse(s, "it states no IssueClassification, which its Instrument Message holds in Issue Classification (a field marked Instrument = IssueClassification) and cannot leave unstated");
        }
    }
    {   // Issue Sub Type: Instrument = IssueSubType
        using held = std::remove_cvref_t<decltype(m.issue_sub_type.get().value())>;
        if (const std::string* text = stated(s, "IssueSubType")) {
            if (*text == "A") {
                m.issue_sub_type.set(static_cast<held>("A"));
            } else if (*text == "AI") {
                m.issue_sub_type.set(static_cast<held>("AI"));
            } else if (*text == "B") {
                m.issue_sub_type.set(static_cast<held>("B"));
            } else if (*text == "C") {
                m.issue_sub_type.set(static_cast<held>("C"));
            } else if (*text == "CB") {
                m.issue_sub_type.set(static_cast<held>("CB"));
            } else if (*text == "CF") {
                m.issue_sub_type.set(static_cast<held>("CF"));
            } else if (*text == "CL") {
                m.issue_sub_type.set(static_cast<held>("CL"));
            } else if (*text == "CM") {
                m.issue_sub_type.set(static_cast<held>("CM"));
            } else if (*text == "CO") {
                m.issue_sub_type.set(static_cast<held>("CO"));
            } else if (*text == "CT") {
                m.issue_sub_type.set(static_cast<held>("CT"));
            } else if (*text == "CU") {
                m.issue_sub_type.set(static_cast<held>("CU"));
            } else if (*text == "CW") {
                m.issue_sub_type.set(static_cast<held>("CW"));
            } else if (*text == "D") {
                m.issue_sub_type.set(static_cast<held>("D"));
            } else if (*text == "E") {
                m.issue_sub_type.set(static_cast<held>("E"));
            } else if (*text == "EG") {
                m.issue_sub_type.set(static_cast<held>("EG"));
            } else if (*text == "EI") {
                m.issue_sub_type.set(static_cast<held>("EI"));
            } else if (*text == "EM") {
                m.issue_sub_type.set(static_cast<held>("EM"));
            } else if (*text == "EN") {
                m.issue_sub_type.set(static_cast<held>("EN"));
            } else if (*text == "EU") {
                m.issue_sub_type.set(static_cast<held>("EU"));
            } else if (*text == "F") {
                m.issue_sub_type.set(static_cast<held>("F"));
            } else if (*text == "FI") {
                m.issue_sub_type.set(static_cast<held>("FI"));
            } else if (*text == "FL") {
                m.issue_sub_type.set(static_cast<held>("FL"));
            } else if (*text == "G") {
                m.issue_sub_type.set(static_cast<held>("G"));
            } else if (*text == "I") {
                m.issue_sub_type.set(static_cast<held>("I"));
            } else if (*text == "IR") {
                m.issue_sub_type.set(static_cast<held>("IR"));
            } else if (*text == "IW") {
                m.issue_sub_type.set(static_cast<held>("IW"));
            } else if (*text == "IX") {
                m.issue_sub_type.set(static_cast<held>("IX"));
            } else if (*text == "J") {
                m.issue_sub_type.set(static_cast<held>("J"));
            } else if (*text == "L") {
                m.issue_sub_type.set(static_cast<held>("L"));
            } else if (*text == "LL") {
                m.issue_sub_type.set(static_cast<held>("LL"));
            } else if (*text == "M") {
                m.issue_sub_type.set(static_cast<held>("M"));
            } else if (*text == "MF") {
                m.issue_sub_type.set(static_cast<held>("MF"));
            } else if (*text == "ML") {
                m.issue_sub_type.set(static_cast<held>("ML"));
            } else if (*text == "MT") {
                m.issue_sub_type.set(static_cast<held>("MT"));
            } else if (*text == "N") {
                m.issue_sub_type.set(static_cast<held>("N"));
            } else if (*text == "O") {
                m.issue_sub_type.set(static_cast<held>("O"));
            } else if (*text == "P") {
                m.issue_sub_type.set(static_cast<held>("P"));
            } else if (*text == "PP") {
                m.issue_sub_type.set(static_cast<held>("PP"));
            } else if (*text == "PU") {
                m.issue_sub_type.set(static_cast<held>("PU"));
            } else if (*text == "Q") {
                m.issue_sub_type.set(static_cast<held>("Q"));
            } else if (*text == "R") {
                m.issue_sub_type.set(static_cast<held>("R"));
            } else if (*text == "RC") {
                m.issue_sub_type.set(static_cast<held>("RC"));
            } else if (*text == "RF") {
                m.issue_sub_type.set(static_cast<held>("RF"));
            } else if (*text == "RT") {
                m.issue_sub_type.set(static_cast<held>("RT"));
            } else if (*text == "RU") {
                m.issue_sub_type.set(static_cast<held>("RU"));
            } else if (*text == "S") {
                m.issue_sub_type.set(static_cast<held>("S"));
            } else if (*text == "SC") {
                m.issue_sub_type.set(static_cast<held>("SC"));
            } else if (*text == "SI") {
                m.issue_sub_type.set(static_cast<held>("SI"));
            } else if (*text == "T") {
                m.issue_sub_type.set(static_cast<held>("T"));
            } else if (*text == "TC") {
                m.issue_sub_type.set(static_cast<held>("TC"));
            } else if (*text == "TU") {
                m.issue_sub_type.set(static_cast<held>("TU"));
            } else if (*text == "U") {
                m.issue_sub_type.set(static_cast<held>("U"));
            } else if (*text == "V") {
                m.issue_sub_type.set(static_cast<held>("V"));
            } else if (*text == "W") {
                m.issue_sub_type.set(static_cast<held>("W"));
            } else if (*text == "WC") {
                m.issue_sub_type.set(static_cast<held>("WC"));
            } else if (*text == "X") {
                m.issue_sub_type.set(static_cast<held>("X"));
            } else if (*text == "Y") {
                m.issue_sub_type.set(static_cast<held>("Y"));
            } else if (*text == "Z") {
                m.issue_sub_type.set(static_cast<held>("Z"));
            } else if (*text == "Preferred Trust Securities") {
                m.issue_sub_type.set(static_cast<held>("A"));
            } else if (*text == "Alpha Index Et Ns") {
                m.issue_sub_type.set(static_cast<held>("AI"));
            } else if (*text == "Index Based Derivative") {
                m.issue_sub_type.set(static_cast<held>("B"));
            } else if (*text == "Common Shares") {
                m.issue_sub_type.set(static_cast<held>("C"));
            } else if (*text == "Commodity Based Trust Shares") {
                m.issue_sub_type.set(static_cast<held>("CB"));
            } else if (*text == "Commodity Futures Trust Shares") {
                m.issue_sub_type.set(static_cast<held>("CF"));
            } else if (*text == "Commodity Linked Securities") {
                m.issue_sub_type.set(static_cast<held>("CL"));
            } else if (*text == "Commodity Index Trust Shares") {
                m.issue_sub_type.set(static_cast<held>("CM"));
            } else if (*text == "Collateralized Mortgage Obligation") {
                m.issue_sub_type.set(static_cast<held>("CO"));
            } else if (*text == "Currency Trust Shares") {
                m.issue_sub_type.set(static_cast<held>("CT"));
            } else if (*text == "Commodity Currency Linked Securities") {
                m.issue_sub_type.set(static_cast<held>("CU"));
            } else if (*text == "Currency Warrants") {
                m.issue_sub_type.set(static_cast<held>("CW"));
            } else if (*text == "Global Depositary Shares") {
                m.issue_sub_type.set(static_cast<held>("D"));
            } else if (*text == "Etf Portfolio Depositary Receipt") {
                m.issue_sub_type.set(static_cast<held>("E"));
            } else if (*text == "Equity Gold Shares") {
                m.issue_sub_type.set(static_cast<held>("EG"));
            } else if (*text == "Etn Equity Index Linked Securities") {
                m.issue_sub_type.set(static_cast<held>("EI"));
            } else if (*text == "Next Shares Exchange Traded Managed Fund") {
                m.issue_sub_type.set(static_cast<held>("EM"));
            } else if (*text == "Exchange Traded Notes") {
                m.issue_sub_type.set(static_cast<held>("EN"));
            } else if (*text == "Equity Units") {
                m.issue_sub_type.set(static_cast<held>("EU"));
            } else if (*text == "Holdrs") {
                m.issue_sub_type.set(static_cast<held>("F"));
            } else if (*text == "Etn Fixed Income Linked Securities") {
                m.issue_sub_type.set(static_cast<held>("FI"));
            } else if (*text == "Etn Futures Linked Securities") {
                m.issue_sub_type.set(static_cast<held>("FL"));
            } else if (*text == "Global Shares") {
                m.issue_sub_type.set(static_cast<held>("G"));
            } else if (*text == "Etf Index Fund Shares") {
                m.issue_sub_type.set(static_cast<held>("I"));
            } else if (*text == "Interest Rate") {
                m.issue_sub_type.set(static_cast<held>("IR"));
            } else if (*text == "Index Warrant") {
                m.issue_sub_type.set(static_cast<held>("IW"));
            } else if (*text == "Index Linked Exchangeable Notes") {
                m.issue_sub_type.set(static_cast<held>("IX"));
            } else if (*text == "Corporate Backed Trust Security") {
                m.issue_sub_type.set(static_cast<held>("J"));
            } else if (*text == "Contingent Litigation Right") {
                m.issue_sub_type.set(static_cast<held>("L"));
            } else if (*text == "Limited Liability Company") {
                m.issue_sub_type.set(static_cast<held>("LL"));
            } else if (*text == "Equity Based Derivative") {
                m.issue_sub_type.set(static_cast<held>("M"));
            } else if (*text == "Managed Fund Shares") {
                m.issue_sub_type.set(static_cast<held>("MF"));
            } else if (*text == "Etn Multi Factor Index Linked Securities") {
                m.issue_sub_type.set(static_cast<held>("ML"));
            } else if (*text == "Managed Trust Securities") {
                m.issue_sub_type.set(static_cast<held>("MT"));
            } else if (*text == "Ny Registry Shares") {
                m.issue_sub_type.set(static_cast<held>("N"));
            } else if (*text == "Open Ended Mutual Fund") {
                m.issue_sub_type.set(static_cast<held>("O"));
            } else if (*text == "Privately Held Security") {
                m.issue_sub_type.set(static_cast<held>("P"));
            } else if (*text == "Poison Pill") {
                m.issue_sub_type.set(static_cast<held>("PP"));
            } else if (*text == "Partnership Units") {
                m.issue_sub_type.set(static_cast<held>("PU"));
            } else if (*text == "Closed End Funds") {
                m.issue_sub_type.set(static_cast<held>("Q"));
            } else if (*text == "Reg S") {
                m.issue_sub_type.set(static_cast<held>("R"));
            } else if (*text == "Commodity Redeemable Commodity Linked Securities") {
                m.issue_sub_type.set(static_cast<held>("RC"));
            } else if (*text == "Etn Redeemable Futures Linked Securities") {
                m.issue_sub_type.set(static_cast<held>("RF"));
            } else if (*text == "Reit") {
                m.issue_sub_type.set(static_cast<held>("RT"));
            } else if (*text == "Commodity Redeemable Currency Linked Securities") {
                m.issue_sub_type.set(static_cast<held>("RU"));
            } else if (*text == "Seed") {
                m.issue_sub_type.set(static_cast<held>("S"));
            } else if (*text == "Spot Rate Closing") {
                m.issue_sub_type.set(static_cast<held>("SC"));
            } else if (*text == "Spot Rate Intraday") {
                m.issue_sub_type.set(static_cast<held>("SI"));
            } else if (*text == "Tracking Stock") {
                m.issue_sub_type.set(static_cast<held>("T"));
            } else if (*text == "Trust Certificates") {
                m.issue_sub_type.set(static_cast<held>("TC"));
            } else if (*text == "Trust Units") {
                m.issue_sub_type.set(static_cast<held>("TU"));
            } else if (*text == "Portal") {
                m.issue_sub_type.set(static_cast<held>("U"));
            } else if (*text == "Contingent Value Right") {
                m.issue_sub_type.set(static_cast<held>("V"));
            } else if (*text == "Trust Issued Receipts") {
                m.issue_sub_type.set(static_cast<held>("W"));
            } else if (*text == "World Currency Option") {
                m.issue_sub_type.set(static_cast<held>("WC"));
            } else if (*text == "Trust") {
                m.issue_sub_type.set(static_cast<held>("X"));
            } else if (*text == "Other") {
                m.issue_sub_type.set(static_cast<held>("Y"));
            } else if (*text == "Not Applicable") {
                m.issue_sub_type.set(static_cast<held>("Z"));
            } else {
                refuse(s, "its IssueSubType is '" + *text + "', and the Instrument Message's Issue Sub Type codes no such value (it codes 'A', 'AI', 'B', 'C', 'CB', 'CF', 'CL', 'CM', 'CO', 'CT', 'CU', 'CW', 'D', 'E', 'EG', 'EI', 'EM', 'EN', 'EU', 'F', 'FI', 'FL', 'G', 'I', 'IR', 'IW', 'IX', 'J', 'L', 'LL', 'M', 'MF', 'ML', 'MT', 'N', 'O', 'P', 'PP', 'PU', 'Q', 'R', 'RC', 'RF', 'RT', 'RU', 'S', 'SC', 'SI', 'T', 'TC', 'TU', 'U', 'V', 'W', 'WC', 'X', 'Y', 'Z')");
            }
        } else {
            refuse(s, "it states no IssueSubType, which its Instrument Message holds in Issue Sub Type (a field marked Instrument = IssueSubType) and cannot leave unstated");
        }
    }
    {   // Authenticity: Instrument = Authenticity
        using held = std::remove_cvref_t<decltype(m.authenticity.get().value())>;
        if (const std::string* text = stated(s, "Authenticity")) {
            if (*text == "P") {
                m.authenticity.set(static_cast<held>('P'));
            } else if (*text == "T") {
                m.authenticity.set(static_cast<held>('T'));
            } else if (*text == "Live Production") {
                m.authenticity.set(static_cast<held>('P'));
            } else if (*text == "Test") {
                m.authenticity.set(static_cast<held>('T'));
            } else {
                refuse(s, "its Authenticity is '" + *text + "', and the Instrument Message's Authenticity codes no such value (it codes 'P', 'T')");
            }
        } else {
            refuse(s, "it states no Authenticity, which its Instrument Message holds in Authenticity (a field marked Instrument = Authenticity) and cannot leave unstated");
        }
    }
    {   // Short Sale Threshold: Instrument = ShortSaleThreshold
        using held = std::remove_cvref_t<decltype(m.short_sale_threshold.get().value())>;
        if (const std::string* text = stated(s, "ShortSaleThreshold")) {
            if (*text == "Y") {
                m.short_sale_threshold.set(static_cast<held>('Y'));
            } else if (*text == "N") {
                m.short_sale_threshold.set(static_cast<held>('N'));
            } else if (*text == " ") {
                m.short_sale_threshold.set(static_cast<held>(' '));
            } else if (*text == "Restricted") {
                m.short_sale_threshold.set(static_cast<held>('Y'));
            } else if (*text == "Not Restricted") {
                m.short_sale_threshold.set(static_cast<held>('N'));
            } else if (*text == "Not Available") {
                m.short_sale_threshold.set(static_cast<held>(' '));
            } else {
                refuse(s, "its ShortSaleThreshold is '" + *text + "', and the Instrument Message's Short Sale Threshold codes no such value (it codes 'Y', 'N', ' ')");
            }
        } else {
            refuse(s, "it states no ShortSaleThreshold, which its Instrument Message holds in Short Sale Threshold (a field marked Instrument = ShortSaleThreshold) and cannot leave unstated");
        }
    }
    {   // Short Sale Restricted: Instrument = State/ShortSaleTest
        using held = std::remove_cvref_t<decltype(m.short_sale_restricted.get().value())>;
        if (const std::string* text = stated(s, "State/ShortSaleTest")) {
            if (*text == "True") {
                m.short_sale_restricted.set(ipc_ns::short_sale_restricted::enum_type::restricted);
            } else if (*text == "False") {
                m.short_sale_restricted.set(ipc_ns::short_sale_restricted::enum_type::not_restricted);
            } else {
                refuse(s, "its State/ShortSaleTest is '" + *text + "', and no value of the Instrument Message's Short Sale Restricted is marked State/ShortSaleTest = it (they are marked True, False)");
            }
        } else {
            refuse(s, "it states no State/ShortSaleTest, which its Instrument Message holds in Short Sale Restricted (a field marked Instrument = State/ShortSaleTest) and cannot leave unstated");
        }
    }
    {   // Reg Sho: Instrument = RegSho
        using held = std::remove_cvref_t<decltype(m.reg_sho.get().value())>;
        if (const std::string* text = stated(s, "RegSho")) {
            if (*text == "0") {
                m.reg_sho.set(static_cast<held>('0'));
            } else if (*text == "1") {
                m.reg_sho.set(static_cast<held>('1'));
            } else if (*text == "2") {
                m.reg_sho.set(static_cast<held>('2'));
            } else if (*text == "No Price Test") {
                m.reg_sho.set(static_cast<held>('0'));
            } else if (*text == "Reg Sho Short Sale Price Test Restriction") {
                m.reg_sho.set(static_cast<held>('1'));
            } else if (*text == "Test Restriction Remains") {
                m.reg_sho.set(static_cast<held>('2'));
            } else {
                refuse(s, "its RegSho is '" + *text + "', and the Instrument Message's Reg Sho codes no such value (it codes '0', '1', '2')");
            }
        } else {
            refuse(s, "it states no RegSho, which its Instrument Message holds in Reg Sho (a field marked Instrument = RegSho) and cannot leave unstated");
        }
    }
    {   // Ipo Flag: Instrument = IpoFlag
        using held = std::remove_cvref_t<decltype(m.ipo_flag.get().value())>;
        if (const std::string* text = stated(s, "IpoFlag")) {
            if (*text == "Y") {
                m.ipo_flag.set(static_cast<held>('Y'));
            } else if (*text == "N") {
                m.ipo_flag.set(static_cast<held>('N'));
            } else if (*text == "Z") {
                m.ipo_flag.set(static_cast<held>('Z'));
            } else if (*text == " ") {
                m.ipo_flag.set(static_cast<held>(' '));
            } else if (*text == "Set Up For Ipo Release") {
                m.ipo_flag.set(static_cast<held>('Y'));
            } else if (*text == "Not Set Up For Ipo Release") {
                m.ipo_flag.set(static_cast<held>('N'));
            } else if (*text == "Non Ipo New Listed Security") {
                m.ipo_flag.set(static_cast<held>('Z'));
            } else if (*text == "Not Available") {
                m.ipo_flag.set(static_cast<held>(' '));
            } else {
                refuse(s, "its IpoFlag is '" + *text + "', and the Instrument Message's Ipo Flag codes no such value (it codes 'Y', 'N', 'Z', ' ')");
            }
        } else {
            refuse(s, "it states no IpoFlag, which its Instrument Message holds in Ipo Flag (a field marked Instrument = IpoFlag) and cannot leave unstated");
        }
    }
    {   // Ipo Price: Instrument = IpoPrice
        using held = std::remove_cvref_t<decltype(m.ipo_price.get().value())>;
        if (const std::string* text = stated(s, "IpoPrice")) {
            m.ipo_price.set(whole<held>(s, "IpoPrice", *text));
        } else {
            refuse(s, "it states no IpoPrice, which its Instrument Message holds in Ipo Price (a field marked Instrument = IpoPrice) and cannot leave unstated");
        }
    }
    {   // Luld Tier: Instrument = LuldTier
        using held = std::remove_cvref_t<decltype(m.luld_tier.get().value())>;
        if (const std::string* text = stated(s, "LuldTier")) {
            if (*text == "1") {
                m.luld_tier.set(static_cast<held>('1'));
            } else if (*text == "2") {
                m.luld_tier.set(static_cast<held>('2'));
            } else if (*text == " ") {
                m.luld_tier.set(static_cast<held>(' '));
            } else if (*text == "Tier 1") {
                m.luld_tier.set(static_cast<held>('1'));
            } else if (*text == "Tier 2") {
                m.luld_tier.set(static_cast<held>('2'));
            } else if (*text == "Not Available") {
                m.luld_tier.set(static_cast<held>(' '));
            } else {
                refuse(s, "its LuldTier is '" + *text + "', and the Instrument Message's Luld Tier codes no such value (it codes '1', '2', ' ')");
            }
        } else {
            refuse(s, "it states no LuldTier, which its Instrument Message holds in Luld Tier (a field marked Instrument = LuldTier) and cannot leave unstated");
        }
    }
    {   // Luld Reference: Instrument = LuldReference
        using held = std::remove_cvref_t<decltype(m.luld_reference.get().value())>;
        if (const std::string* text = stated(s, "LuldReference")) {
            m.luld_reference.set(whole<held>(s, "LuldReference", *text));
        } else {
            refuse(s, "it states no LuldReference, which its Instrument Message holds in Luld Reference (a field marked Instrument = LuldReference) and cannot leave unstated");
        }
    }
    {   // Luld Upper: Instrument = LuldUpper
        using held = std::remove_cvref_t<decltype(m.luld_upper.get().value())>;
        if (const std::string* text = stated(s, "LuldUpper")) {
            m.luld_upper.set(whole<held>(s, "LuldUpper", *text));
        } else {
            refuse(s, "it states no LuldUpper, which its Instrument Message holds in Luld Upper (a field marked Instrument = LuldUpper) and cannot leave unstated");
        }
    }
    {   // Luld Lower: Instrument = LuldLower
        using held = std::remove_cvref_t<decltype(m.luld_lower.get().value())>;
        if (const std::string* text = stated(s, "LuldLower")) {
            m.luld_lower.set(whole<held>(s, "LuldLower", *text));
        } else {
            refuse(s, "it states no LuldLower, which its Instrument Message holds in Luld Lower (a field marked Instrument = LuldLower) and cannot leave unstated");
        }
    }
    {   // Etp Flag: Instrument = EtpFlag
        using held = std::remove_cvref_t<decltype(m.etp_flag.get().value())>;
        if (const std::string* text = stated(s, "EtpFlag")) {
            if (*text == "Y") {
                m.etp_flag.set(static_cast<held>('Y'));
            } else if (*text == "N") {
                m.etp_flag.set(static_cast<held>('N'));
            } else if (*text == " ") {
                m.etp_flag.set(static_cast<held>(' '));
            } else if (*text == "Etp") {
                m.etp_flag.set(static_cast<held>('Y'));
            } else if (*text == "Not Etp") {
                m.etp_flag.set(static_cast<held>('N'));
            } else if (*text == "Not Available") {
                m.etp_flag.set(static_cast<held>(' '));
            } else {
                refuse(s, "its EtpFlag is '" + *text + "', and the Instrument Message's Etp Flag codes no such value (it codes 'Y', 'N', ' ')");
            }
        } else {
            refuse(s, "it states no EtpFlag, which its Instrument Message holds in Etp Flag (a field marked Instrument = EtpFlag) and cannot leave unstated");
        }
    }
    {   // Etp Leverage: Instrument = EtpLeverage
        using held = std::remove_cvref_t<decltype(m.etp_leverage.get().value())>;
        if (const std::string* text = stated(s, "EtpLeverage")) {
            m.etp_leverage.set(whole<held>(s, "EtpLeverage", *text));
        } else {
            refuse(s, "it states no EtpLeverage, which its Instrument Message holds in Etp Leverage (a field marked Instrument = EtpLeverage) and cannot leave unstated");
        }
    }
    {   // Inverse: Instrument = Inverse
        using held = std::remove_cvref_t<decltype(m.inverse.get().value())>;
        if (const std::string* text = stated(s, "Inverse")) {
            if (*text == "Y") {
                m.inverse.set(static_cast<held>('Y'));
            } else if (*text == "N") {
                m.inverse.set(static_cast<held>('N'));
            } else if (*text == "Inverse Etp") {
                m.inverse.set(static_cast<held>('Y'));
            } else if (*text == "Not Inverse Etp") {
                m.inverse.set(static_cast<held>('N'));
            } else {
                refuse(s, "its Inverse is '" + *text + "', and the Instrument Message's Inverse codes no such value (it codes 'Y', 'N')");
            }
        } else {
            refuse(s, "it states no Inverse, which its Instrument Message holds in Inverse (a field marked Instrument = Inverse) and cannot leave unstated");
        }
    }
    {   // Market Maker: Instrument = Member/Role
        using held = std::remove_cvref_t<decltype(m.market_maker.get().value())>;
        if (const std::string* text = stated(s, "Member/Role")) {
            m.market_maker.set(text_of(s, "Member/Role", *text, 4));
        } else {
            refuse(s, "it states no Member/Role, which its Instrument Message holds in Market Maker (a field marked Instrument = Member/Role) and cannot leave unstated");
        }
    }
    {   // Primary Market Maker: Instrument = Member/Primary
        using held = std::remove_cvref_t<decltype(m.primary_market_maker.get().value())>;
        if (const std::string* text = stated(s, "Member/Primary")) {
            if (*text == "True") {
                m.primary_market_maker.set(ipc_ns::primary_market_maker::enum_type::primary);
            } else if (*text == "False") {
                m.primary_market_maker.set(ipc_ns::primary_market_maker::enum_type::non_primary);
            } else {
                refuse(s, "its Member/Primary is '" + *text + "', and no value of the Instrument Message's Primary Market Maker is marked Member/Primary = it (they are marked True, False)");
            }
        } else {
            refuse(s, "it states no Member/Primary, which its Instrument Message holds in Primary Market Maker (a field marked Instrument = Member/Primary) and cannot leave unstated");
        }
    }
    {   // Market Maker Mode: Instrument = Member/Mode
        using held = std::remove_cvref_t<decltype(m.market_maker_mode.get().value())>;
        if (const std::string* text = stated(s, "Member/Mode")) {
            if (*text == "N") {
                m.market_maker_mode.set(static_cast<held>('N'));
            } else if (*text == "P") {
                m.market_maker_mode.set(static_cast<held>('P'));
            } else if (*text == "S") {
                m.market_maker_mode.set(static_cast<held>('S'));
            } else if (*text == "R") {
                m.market_maker_mode.set(static_cast<held>('R'));
            } else if (*text == "L") {
                m.market_maker_mode.set(static_cast<held>('L'));
            } else if (*text == "Normal") {
                m.market_maker_mode.set(static_cast<held>('N'));
            } else if (*text == "Passive") {
                m.market_maker_mode.set(static_cast<held>('P'));
            } else if (*text == "Syndicate") {
                m.market_maker_mode.set(static_cast<held>('S'));
            } else if (*text == "Pre Syndicate") {
                m.market_maker_mode.set(static_cast<held>('R'));
            } else if (*text == "Penalty") {
                m.market_maker_mode.set(static_cast<held>('L'));
            } else {
                refuse(s, "its Member/Mode is '" + *text + "', and the Instrument Message's Market Maker Mode codes no such value (it codes 'N', 'P', 'S', 'R', 'L')");
            }
        } else {
            refuse(s, "it states no Member/Mode, which its Instrument Message holds in Market Maker Mode (a field marked Instrument = Member/Mode) and cannot leave unstated");
        }
    }
    {   // Market Participant State: Instrument = Member/State
        using held = std::remove_cvref_t<decltype(m.market_participant_state.get().value())>;
        if (const std::string* text = stated(s, "Member/State")) {
            if (*text == "A") {
                m.market_participant_state.set(static_cast<held>('A'));
            } else if (*text == "E") {
                m.market_participant_state.set(static_cast<held>('E'));
            } else if (*text == "W") {
                m.market_participant_state.set(static_cast<held>('W'));
            } else if (*text == "S") {
                m.market_participant_state.set(static_cast<held>('S'));
            } else if (*text == "D") {
                m.market_participant_state.set(static_cast<held>('D'));
            } else if (*text == "Active") {
                m.market_participant_state.set(static_cast<held>('A'));
            } else if (*text == "Excused") {
                m.market_participant_state.set(static_cast<held>('E'));
            } else if (*text == "Withdrawn") {
                m.market_participant_state.set(static_cast<held>('W'));
            } else if (*text == "Suspended") {
                m.market_participant_state.set(static_cast<held>('S'));
            } else if (*text == "Deleted") {
                m.market_participant_state.set(static_cast<held>('D'));
            } else {
                refuse(s, "its Member/State is '" + *text + "', and the Instrument Message's Market Participant State codes no such value (it codes 'A', 'E', 'W', 'S', 'D')");
            }
        } else {
            refuse(s, "it states no Member/State, which its Instrument Message holds in Market Participant State (a field marked Instrument = Member/State) and cannot leave unstated");
        }
    }
    {   // Mwcb Level 1: Instrument = MwcbLevel1
        using held = std::remove_cvref_t<decltype(m.mwcb_level_1.get().value())>;
        if (const std::string* text = stated(s, "MwcbLevel1")) {
            m.mwcb_level_1.set(whole<held>(s, "MwcbLevel1", *text));
        } else {
            refuse(s, "it states no MwcbLevel1, which its Instrument Message holds in Mwcb Level 1 (a field marked Instrument = MwcbLevel1) and cannot leave unstated");
        }
    }
    {   // Mwcb Level 2: Instrument = MwcbLevel2
        using held = std::remove_cvref_t<decltype(m.mwcb_level_2.get().value())>;
        if (const std::string* text = stated(s, "MwcbLevel2")) {
            m.mwcb_level_2.set(whole<held>(s, "MwcbLevel2", *text));
        } else {
            refuse(s, "it states no MwcbLevel2, which its Instrument Message holds in Mwcb Level 2 (a field marked Instrument = MwcbLevel2) and cannot leave unstated");
        }
    }
    {   // Mwcb Level 3: Instrument = MwcbLevel3
        using held = std::remove_cvref_t<decltype(m.mwcb_level_3.get().value())>;
        if (const std::string* text = stated(s, "MwcbLevel3")) {
            m.mwcb_level_3.set(whole<held>(s, "MwcbLevel3", *text));
        } else {
            refuse(s, "it states no MwcbLevel3, which its Instrument Message holds in Mwcb Level 3 (a field marked Instrument = MwcbLevel3) and cannot leave unstated");
        }
    }
    {   // Average Daily Volume: Instrument = AverageDailyVolume
        using held = std::remove_cvref_t<decltype(m.average_daily_volume.get().value())>;
        if (const std::string* text = stated(s, "AverageDailyVolume")) {
            m.average_daily_volume.set(whole<held>(s, "AverageDailyVolume", *text));
        } else {
            refuse(s, "it states no AverageDailyVolume, which its Instrument Message holds in Average Daily Volume (a field marked Instrument = AverageDailyVolume) and cannot leave unstated");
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

// The engine each symbol the venue lists is traded by, as its Instrument Message says it: its place among the engines
// the venue composes, counted from 1. Every engine hears every instrument, and says on only its own; a gateway routes
// each order by it.
inline constexpr std::uint8_t place_of(std::string_view symbol) {
    if (symbol == "ZVZZT") return 1;
    if (symbol == "ZWZZT") return 2;
    if (symbol == "ZXZZT") return 2;
    return 0;
}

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
            listing.back().message.engine.set(static_cast<std::remove_cvref_t<decltype(listing.back().message.engine.get().value())>>(place_of(symbol)));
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