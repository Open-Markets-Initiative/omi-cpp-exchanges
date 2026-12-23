#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iterator>
#include <map>
#include <optional>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>
#include <vector>
#include "external/mdp3-sbe/v1.13/messages/application/MdIncrementalRefreshBook.hpp"
#include "external/mdp3-sbe/v1.13/messages/application/MdIncrementalRefreshOrderBook.hpp"
#include "external/mdp3-sbe/v1.13/messages/application/MdIncrementalRefreshTradeSummary.hpp"
#include "external/mdp3-sbe/v1.13/messages/application/MdIncrementalRefreshVolume.hpp"
#include "external/mdp3-sbe/v1.13/messages/application/MdIncrementalRefreshSessionStatistics.hpp"
#include "external/mdp3-sbe/v1.13/messages/application/SecurityStatus.hpp"
#include "external/mdp3-sbe/v1.13/messages/application/SnapshotFullRefresh.hpp"
#include "external/mdp3-sbe/v1.13/messages/application/SnapshotFullRefreshOrderBook.hpp"
#include "PacketPublisher.hpp"

namespace sim::commodityfutures {

namespace mdp3 = ::cme::mdp3::v13;

// Cme Globex's market data for one channel: the book of each instrument it carries, kept from the
// engine's events, and each change to it written as MDP 3.0 incremental refreshes through the
// channel's packet publisher. An event's messages go out in one packet, in the order its
// publication chart gives (Cme Globex MDP 3.0), the last of each block marked as such and the
// last of all as ending the event.
//
// Not yet published: implied prices, the session statistics but the electronic volume, the
// session's high and low trades and its high bid and low offer, daily statistics and an
// instrument's own security status. The instrument definitions and the recovery snapshots a late joiner learns the book from
// go out on loops of their own.
// Every order shows all it has: there is no display quantity to hide the rest of.
template <typename Publisher>
class Mdp3Feed {
public:
    explicit Mdp3Feed(Publisher& publisher) : publisher_(publisher) {}

    // How far the book is published: MDP 3.0 publishes ten price levels a side.
    static constexpr std::size_t depth = 10;

    // An order rested, kept with the rest of its event until the engine says the event is over.
    void rested(std::int32_t security, std::uint64_t order, bool buy, std::int64_t price, std::uint64_t qty, std::uint64_t now, bool ends) {
        Raised raised{};
        raised.kind = Raising::Rested;
        raised.security = security;
        raised.buy = buy;
        raised.order = order;
        raised.price = price;
        raised.qty = qty;
        raised_.push_back(raised);
        if (ends) publish(now);
    }

    // An order left the book, kept with the rest of its event until the engine says the event is over.
    void canceled(std::uint64_t order, std::uint64_t now, bool ends) {
        Raised raised{};
        raised.kind = Raising::Canceled;
        raised.order = order;
        raised_.push_back(raised);
        if (ends) publish(now);
    }

    // What was left of an order never to rest was eliminated: nothing of it was in the book, but the event its
    // trades are part of may end with it.
    void eliminated(std::uint64_t now, bool ends) {
        if (ends) publish(now);
    }

    // A fill, kept with the rest of its event until the engine says the event is over; crossed where an
    // uncross made it, as the engine says, the aggressor then being its buy side, which rested too.
    void traded(std::uint64_t aggressor, std::uint64_t resting_order, std::uint64_t entry, std::int64_t price, std::uint64_t qty, bool crossed, std::uint64_t now, bool ends) {
        Raised raised{};
        raised.kind = Raising::Traded;
        raised.order = resting_order;
        raised.aggressor = aggressor;
        raised.entry = entry;
        raised.price = price;
        raised.qty = qty;
        raised.crossed = crossed;
        raised_.push_back(raised);
        if (ends) publish(now);
    }

    // One round of the market recovery loop: each instrument with book activity, its price levels and
    // then its orders, the round's packets numbered from 1 again. Called on the thread that keeps the book.
    template <typename Loop>
    void recover(Loop& loop) {
        loop.restart();
        const auto reports = static_cast<std::uint32_t>(books_.size());
        for (const auto& [security, book] : books_) {
            snapshot_levels(loop, security, book, reports);
            snapshot_orders(loop, security, book, reports);
        }
        loop.flush();
    }

    // SecurityTradingStatus as the transforms restate each announcement (CmeGlobex.Ipc.Transforms.xml).
    template <typename Value>
    static constexpr mdp3::security_trading_status::enum_type security_trading_status_of(Value value) {
        switch (static_cast<std::int64_t>(value)) {
            case 'P': return mdp3::security_trading_status::enum_type::pre_open;
            case 'N': return mdp3::security_trading_status::enum_type::pre_open;
            case 'O': return mdp3::security_trading_status::enum_type::new_price_indication;
            case 'T': return mdp3::security_trading_status::enum_type::ready_to_trade;
            case 'H': return mdp3::security_trading_status::enum_type::trading_halt;
            case 'F': return mdp3::security_trading_status::enum_type::not_available_for_trading;
            case 'C': return mdp3::security_trading_status::enum_type::close;
        }
        throw std::invalid_argument("the transforms state no SecurityTradingStatus for this announcement");
    }

    // SecurityTradingEvent as the transforms restate each announcement (CmeGlobex.Ipc.Transforms.xml).
    template <typename Value>
    static constexpr mdp3::security_trading_event::enum_type security_trading_event_of(Value value) {
        switch (static_cast<std::int64_t>(value)) {
            case 'P': return mdp3::security_trading_event::enum_type::no_event;
            case 'N': return mdp3::security_trading_event::enum_type::no_cancel;
            case 'O': return mdp3::security_trading_event::enum_type::no_event;
            case 'T': return mdp3::security_trading_event::enum_type::no_event;
            case 'H': return mdp3::security_trading_event::enum_type::no_event;
            case 'F': return mdp3::security_trading_event::enum_type::no_event;
            case 'C': return mdp3::security_trading_event::enum_type::no_event;
        }
        throw std::invalid_argument("the transforms state no SecurityTradingEvent for this announcement");
    }

    // A change of phase of the feed's market segment: a group's on its channel (ours) as its group level Security Status
    // (SecurityStatus30), each field the transforms map and set (CmeGlobex.Ipc.Transforms.xml). The segment's changes made
    // together are one event, which each channel that published a status of it ends with an empty book message once the
    // change ending it is announced (EventEndedBy EmptyBook).
    template <typename Announced>
    void announced(const Announced& announced, std::uint64_t now, bool ours) {
        const bool ends = announced.segment_event_end.get().value() != 0;   // does the change end its segment's event
        if (ours) {
            mdp3::security_status out{};
            out.fields.transact_time.set(now);
            out.fields.match_event_indicator.set_end_of_event(false);
            out.fields.security_group.set(static_cast<std::string_view>(announced.security_group.get().value()));
            if (const auto stated = announced.trade_date.get()) out.fields.trade_date.set(static_cast<typename mdp3::trade_date::result_type>(*stated));
            out.fields.security_trading_status.set(security_trading_status_of(announced.announcement.get().value()));
            out.fields.security_trading_event.set(security_trading_event_of(announced.announcement.get().value()));
            out.fields.halt_reason.set(mdp3::halt_reason::enum_type::group_schedule);
            // The group's first announcement of its trade date: SecurityTradingEvent 4.
            if (first_of_date(std::string(announced.security_group.get().value()), announced.trade_date.get() ? std::optional<std::int64_t>(static_cast<std::int64_t>(*announced.trade_date.get())) : std::nullopt)) {
                out.fields.security_trading_event.set(mdp3::security_trading_event::enum_type::reset_statistics);
            }
            publisher_.publish_message(reinterpret_cast<const char*>(&out), sizeof out);
            publisher_.flush();
            statuses_open_ = true;
            statuses_at_ = now;
        }
        if (ends && statuses_open_) {
            statuses_ended(statuses_at_);
        }
    }

    // The channel's event of changes of phase ended with nothing more to say: an empty book message, its time the
    // event's statuses', its End Of Event alone set.
    void statuses_ended(std::uint64_t at) {
        mdp3::md_incremental_refresh_book out{};
        out.fields.transact_time.set(at);
        out.fields.match_event_indicator.set_end_of_event(true);
        const auto frame = mdp3::start_group_write(out).start_incremental_refresh_book().end_incremental_refresh_book().start_incremental_refresh_book_order_id().end_incremental_refresh_book_order_id();
        publisher_.publish_message(reinterpret_cast<const char*>(frame.data()), frame.size());
        publisher_.flush();
        statuses_open_ = false;
    }

    // Is this the group's first announcement of its trade date? Each group's last announced is kept.
    bool first_of_date(std::string group, std::optional<std::int64_t> date) {
        const auto [at, fresh] = dated_.try_emplace(std::move(group), date);
        if (fresh) return true;
        const bool moved = at->second != date;
        at->second = date;
        return moved;
    }

private:
    struct Level {
        std::uint64_t qty = 0;
        std::uint32_t orders = 0;
    };

    struct Book {
        std::map<std::int64_t, Level, std::greater<std::int64_t>> bids;   // best first
        std::map<std::int64_t, Level>                            asks;   // best first
        std::uint32_t rpt_seq = 0;                                       // numbers every update to it
        std::uint64_t volume = 0;                                        // the contracts traded in the session
        bool traded = false;                                             // Cme Globex MDP 3.0: Traded
        std::int64_t high = 0;                                           // Cme Globex MDP 3.0: High
        std::int64_t low = 0;                                            // Cme Globex MDP 3.0: Low
        bool bid_reported = false;                                       // Cme Globex MDP 3.0: BidReported
        std::int64_t high_bid = 0;                                       // Cme Globex MDP 3.0: HighBid
        bool offer_reported = false;                                     // Cme Globex MDP 3.0: OfferReported
        std::int64_t low_offer = 0;                                      // Cme Globex MDP 3.0: LowOffer
        std::uint64_t transact = 0;                                      // when its last event began
        std::int64_t  last_price = 0;                                    // its last trade: the last price the last match event reached
        std::uint64_t last_qty = 0;                                      // and what it traded there
    };

    struct Resting {
        std::int32_t  security = 0;
        bool          buy = false;
        std::int64_t  price = 0;
        std::uint64_t qty = 0;
    };

    // A level's place among its side's levels, best first and counted from 1.
    std::size_t place(const Book& book, bool buy, std::int64_t price) const {
        return 1 + static_cast<std::size_t>(buy
            ? std::distance(book.bids.begin(), book.bids.find(price))
            : std::distance(book.asks.begin(), book.asks.find(price)));
    }

    // What MDP 3.0 calls an update: a level or an order new, changed or deleted.
    enum class Action { New, Change, Delete };

    // What the engine raised, kept until its event is over: an order resting (its instrument, side,
    // price and quantity), an order leaving the book, or a fill (the aggressor, the resting order,
    // the match event's trade entry, its price and quantity, and whether an uncross made it, as the
    // engine says: then the aggressor is the buy side, which rested before it too).
    enum class Raising { Rested, Canceled, Traded };

    struct Raised {
        Raising       kind = Raising::Rested;
        std::int32_t  security = 0;
        bool          buy = false;
        std::uint64_t order = 0;
        std::uint64_t aggressor = 0;
        std::uint64_t entry = 0;
        std::int64_t  price = 0;
        std::uint64_t qty = 0;
        bool          crossed = false;
    };

    // One update of the book as an event made it: the level and its place then, and the order.
    struct Update {
        std::int32_t  security = 0;
        bool          buy = false;
        std::int64_t  price = 0;
        Level         level{};
        Action        action = Action::New;
        std::size_t   at = 0;
        std::uint64_t order = 0;
        std::uint64_t shown = 0;
        Action        order_action = Action::New;
    };

    // What a price entry or a statistic is: a level of either side, the last trade, the electronic
    // volume, the session's high or low trade, or its high bid or low offer.
    enum class Entry { Bid, Offer, Trade, Volume, High, Low, HighBid, LowOffer };

    // One thing an event writes: a book update, a match event's Trade Summary - its fills from and
    // to, and its instrument and the side of the orders resting there, in the update's place - the
    // instrument's electronic volume after the match, or a statistic the event made at its price,
    // its instrument and the price in the update's place.
    enum class Writing { Update, Summary, Volume, Statistic };

    struct Write {
        Writing       kind = Writing::Update;
        std::size_t   from = 0;
        std::size_t   to = 0;
        Update        update{};
        std::uint64_t volume = 0;
        Entry         entry = Entry::Bid;
    };

    // What an event comes to for one instrument, as its publication chart is told it (Cme Globex MDP 3.0):
    // the prices it traded at, and those its orders rested at.
    struct Publishing {
        bool traded = false;            // whether it traded
        std::int64_t highest = 0;       // the highest price it traded at
        std::int64_t lowest = 0;        // and the lowest
        bool bid_rested = false;        // whether a bid rested
        std::int64_t highest_bid = 0;   // the highest price one rested at
        bool offer_rested = false;      // whether an offer rested
        std::int64_t lowest_offer = 0;  // the lowest price one rested at
    };

    // What the book calls New, Change and Delete, as md_update_action codes each.
    static constexpr mdp3::md_update_action::enum_type md_update_action_of(Action action) {
        if (action == Action::New) return mdp3::md_update_action::enum_type::new_value;
        if (action == Action::Change) return mdp3::md_update_action::enum_type::change;
        return mdp3::md_update_action::enum_type::delete_value;
    }

    // An order's side, as md_entry_type_book codes it.
    static constexpr mdp3::md_entry_type_book::enum_type md_entry_type_book_of(bool buy) {
        if (buy) return mdp3::md_entry_type_book::enum_type::bid;
        return mdp3::md_entry_type_book::enum_type::offer;
    }

    // What the book calls New, Change and Delete, as order_update_action codes each.
    static constexpr mdp3::order_update_action::enum_type order_update_action_of(Action action) {
        if (action == Action::New) return mdp3::order_update_action::enum_type::new_value;
        if (action == Action::Change) return mdp3::order_update_action::enum_type::update;
        return mdp3::order_update_action::enum_type::delete_value;
    }

    // An order's side, as aggressor_side codes it.
    static constexpr mdp3::aggressor_side::enum_type aggressor_side_of(bool buy) {
        if (buy) return mdp3::aggressor_side::enum_type::buy;
        return mdp3::aggressor_side::enum_type::sell;
    }

    // What an entry is - High, Low, HighBid, LowOffer - as md_entry_type_statistics codes it.
    static constexpr mdp3::md_entry_type_statistics::enum_type md_entry_type_statistics_of(Entry entry) {
        if (entry == Entry::High) return mdp3::md_entry_type_statistics::enum_type::high_trade;
        if (entry == Entry::Low) return mdp3::md_entry_type_statistics::enum_type::low_trade;
        if (entry == Entry::HighBid) return mdp3::md_entry_type_statistics::enum_type::highest_bid;
        if (entry == Entry::LowOffer) return mdp3::md_entry_type_statistics::enum_type::lowest_offer;
        throw std::invalid_argument("md_entry_type_statistics codes no such entry");
    }

    // What an entry is - Bid, Offer, Trade, Volume, High, Low, HighBid, LowOffer - as md_entry_type codes it.
    static constexpr mdp3::md_entry_type::enum_type md_entry_type_of(Entry entry) {
        if (entry == Entry::Bid) return mdp3::md_entry_type::enum_type::bid;
        if (entry == Entry::Offer) return mdp3::md_entry_type::enum_type::offer;
        if (entry == Entry::Trade) return mdp3::md_entry_type::enum_type::trade;
        if (entry == Entry::Volume) return mdp3::md_entry_type::enum_type::electronic_volume;
        if (entry == Entry::High) return mdp3::md_entry_type::enum_type::trading_session_high_price;
        if (entry == Entry::Low) return mdp3::md_entry_type::enum_type::trading_session_low_price;
        if (entry == Entry::HighBid) return mdp3::md_entry_type::enum_type::session_high_bid;
        if (entry == Entry::LowOffer) return mdp3::md_entry_type::enum_type::session_low_offer;
        throw std::invalid_argument("md_entry_type codes no such entry");
    }

    // The event whole, once the engine says it is over: each change it raised made to the book in the order
    // raised - a match event's fills together - then each instrument it made anything of published in the
    // order its publication chart gives, then every message written, one TransactTime for all, the last of
    // each block marked as closing it and the last of all as ending the event.
    void publish(std::uint64_t now) {
        for (std::size_t at = 0; at < raised_.size();) {
            const Raised& raised = raised_[at];
            if (raised.kind == Raising::Traded) {
                std::size_t to = at + 1;
                while (to < raised_.size() && raised_[to].kind == Raising::Traded && raised_[to].entry == raised.entry) ++to;
                match(at, to);
                at = to;
                continue;
            }
            if (raised.kind == Raising::Rested) rest(raised);
            else cancel(raised.order);
            ++at;
        }
        // Each instrument the event made anything of, in the order it first did, and what the event came to there.
        std::vector<std::int32_t> instruments;
        for (const Write& write : pending_)
            if (std::find(instruments.begin(), instruments.end(), write.update.security) == instruments.end()) instruments.push_back(write.update.security);
        for (const std::int32_t security : instruments) {
            Publishing event{};
            for (const Write& write : pending_) {
                if (write.kind != Writing::Summary || write.update.security != security) continue;
                for (std::size_t at = write.from; at < write.to; ++at) {
                    if (!event.traded || fills_[at].price > event.highest) event.highest = fills_[at].price;
                    if (!event.traded || fills_[at].price < event.lowest) event.lowest = fills_[at].price;
                    event.traded = true;
                }
            }
            for (const Raised& raised : raised_) {
                if (raised.kind != Raising::Rested || raised.security != security) continue;
                if (raised.buy) {
                    if (!event.bid_rested || raised.price > event.highest_bid) event.highest_bid = raised.price;
                    event.bid_rested = true;
                } else {
                    if (!event.offer_rested || raised.price < event.lowest_offer) event.lowest_offer = raised.price;
                    event.offer_rested = true;
                }
            }
            published(books_[security], security, event);
        }
        // Where each kind of write is last, which closes its block; an event's statistics go out together.
        std::array<std::size_t, 4> closing{};
        for (std::size_t at = 0; at < writes_.size(); ++at) closing[static_cast<std::size_t>(writes_[at].kind)] = at;
        for (std::size_t at = 0; at < writes_.size();) {
            const Write& write = writes_[at];
            std::size_t to = at + 1;
            if (write.kind == Writing::Statistic)
                while (to < writes_.size() && writes_[to].kind == Writing::Statistic) ++to;
            const bool closes = closing[static_cast<std::size_t>(write.kind)] < to;
            const bool end = to == writes_.size() && !statuses_open_;   // nor where the channel's event of changes of phase goes on
            if (write.kind == Writing::Summary) summarize(write, now, closes, end);
            else if (write.kind == Writing::Volume) write_volume(write, now, closes, end);
            else if (write.kind == Writing::Statistic) write_statistics(at, to, now, closes, end);
            else write_update(write.update, now, closes, end);
            at = to;
        }
        if (!writes_.empty()) publisher_.flush();
        raised_.clear();
        fills_.clear();
        pending_.clear();
        writes_.clear();
    }

    // An order rested: its level gains it, the level's update and its own.
    void rest(const Raised& raised) {
        auto& book = books_[raised.security];
        orders_[raised.order] = Resting{ raised.security, raised.buy, raised.price, raised.qty };
        const auto join = [&](auto& levels) {
            const auto [at, opened] = levels.try_emplace(raised.price);
            at->second.qty += raised.qty;
            at->second.orders += 1;
            changed(book, raised.security, raised.buy, raised.price, at->second, opened ? Action::New : Action::Change, raised.order, raised.qty, Action::New);
        };
        if (raised.buy) join(book.bids); else join(book.asks);
    }

    // An order left the book: its level loses what it had, and is deleted when nothing is left at it.
    void cancel(std::uint64_t order) {
        const auto found = orders_.find(order);
        if (found == orders_.end()) return;   // an order this feed never published
        const Resting resting = found->second;
        orders_.erase(found);
        lower(books_[resting.security], resting, resting.qty, order);
    }

    // An instrument's event published as its publication chart orders it (Cme Globex MDP 3.0), the chart resting
    // in Waiting between events: each block the event makes, in the chart's order, and the statistics it makes.
    void published([[maybe_unused]] Book& book, [[maybe_unused]] std::int32_t security, [[maybe_unused]] const Publishing& event) {
        publication_trades(book, security, event);
    }

    // Cme Globex MDP 3.0: Trades.
    void publication_trades([[maybe_unused]] Book& book, [[maybe_unused]] std::int32_t security, [[maybe_unused]] const Publishing& event) {
        for (const Write& write : pending_) if (write.kind == Writing::Summary && write.update.security == security) writes_.push_back(write);
        if (event.traded == true) {
            {
                Write volume{};
                volume.kind = Writing::Volume;
                volume.volume = book.volume;
                volume.update.security = security;
                writes_.push_back(volume);
            }
            publication_book(book, security, event);
        } else if (event.traded == false) {
            publication_book(book, security, event);
        } else {
            throw std::logic_error("Cme Globex MDP 3.0: no transition out of Trades holds");
        }
    }

    // Cme Globex MDP 3.0: Book.
    void publication_book([[maybe_unused]] Book& book, [[maybe_unused]] std::int32_t security, [[maybe_unused]] const Publishing& event) {
        for (const Write& write : pending_) if (write.kind == Writing::Update && write.update.security == security) writes_.push_back(write);
        if (event.traded == true) {
            publication_high(book, security, event);
        } else if (event.traded == false) {
            publication_high_bid(book, security, event);
        } else {
            throw std::logic_error("Cme Globex MDP 3.0: no transition out of Book holds");
        }
    }

    // Cme Globex MDP 3.0: High.
    void publication_high([[maybe_unused]] Book& book, [[maybe_unused]] std::int32_t security, [[maybe_unused]] const Publishing& event) {
        if (book.traded == false) {
            book.high = event.highest;
            {
                Write statistic{};
                statistic.kind = Writing::Statistic;
                statistic.entry = Entry::High;
                statistic.update.security = security;
                statistic.update.price = book.high;
                writes_.push_back(statistic);
            }
            publication_low(book, security, event);
        } else if (event.highest > book.high) {
            book.high = event.highest;
            {
                Write statistic{};
                statistic.kind = Writing::Statistic;
                statistic.entry = Entry::High;
                statistic.update.security = security;
                statistic.update.price = book.high;
                writes_.push_back(statistic);
            }
            publication_low(book, security, event);
        } else if (event.highest <= book.high) {
            publication_low(book, security, event);
        } else {
            throw std::logic_error("Cme Globex MDP 3.0: no transition out of High holds");
        }
    }

    // Cme Globex MDP 3.0: Low.
    void publication_low([[maybe_unused]] Book& book, [[maybe_unused]] std::int32_t security, [[maybe_unused]] const Publishing& event) {
        if (book.traded == false) {
            book.traded = true;
            book.low = event.lowest;
            {
                Write statistic{};
                statistic.kind = Writing::Statistic;
                statistic.entry = Entry::Low;
                statistic.update.security = security;
                statistic.update.price = book.low;
                writes_.push_back(statistic);
            }
            publication_high_bid(book, security, event);
        } else if (event.lowest < book.low) {
            book.traded = true;
            book.low = event.lowest;
            {
                Write statistic{};
                statistic.kind = Writing::Statistic;
                statistic.entry = Entry::Low;
                statistic.update.security = security;
                statistic.update.price = book.low;
                writes_.push_back(statistic);
            }
            publication_high_bid(book, security, event);
        } else if (event.lowest >= book.low) {
            book.traded = true;
            publication_high_bid(book, security, event);
        } else {
            throw std::logic_error("Cme Globex MDP 3.0: no transition out of Low holds");
        }
    }

    // Cme Globex MDP 3.0: HighBid.
    void publication_high_bid([[maybe_unused]] Book& book, [[maybe_unused]] std::int32_t security, [[maybe_unused]] const Publishing& event) {
        if (event.bid_rested == false) {
            publication_low_offer(book, security, event);
        } else if (book.bid_reported == false) {
            book.high_bid = event.highest_bid;
            book.bid_reported = true;
            {
                Write statistic{};
                statistic.kind = Writing::Statistic;
                statistic.entry = Entry::HighBid;
                statistic.update.security = security;
                statistic.update.price = book.high_bid;
                writes_.push_back(statistic);
            }
            publication_low_offer(book, security, event);
        } else if (event.highest_bid > book.high_bid) {
            book.high_bid = event.highest_bid;
            {
                Write statistic{};
                statistic.kind = Writing::Statistic;
                statistic.entry = Entry::HighBid;
                statistic.update.security = security;
                statistic.update.price = book.high_bid;
                writes_.push_back(statistic);
            }
            publication_low_offer(book, security, event);
        } else if (event.highest_bid <= book.high_bid) {
            publication_low_offer(book, security, event);
        } else {
            throw std::logic_error("Cme Globex MDP 3.0: no transition out of HighBid holds");
        }
    }

    // Cme Globex MDP 3.0: LowOffer.
    void publication_low_offer([[maybe_unused]] Book& book, [[maybe_unused]] std::int32_t security, [[maybe_unused]] const Publishing& event) {
        if (event.offer_rested == false) {
            // Back in Waiting.
        } else if (book.offer_reported == false) {
            book.low_offer = event.lowest_offer;
            book.offer_reported = true;
            {
                Write statistic{};
                statistic.kind = Writing::Statistic;
                statistic.entry = Entry::LowOffer;
                statistic.update.security = security;
                statistic.update.price = book.low_offer;
                writes_.push_back(statistic);
            }
            // Back in Waiting.
        } else if (event.lowest_offer < book.low_offer) {
            book.low_offer = event.lowest_offer;
            {
                Write statistic{};
                statistic.kind = Writing::Statistic;
                statistic.entry = Entry::LowOffer;
                statistic.update.security = security;
                statistic.update.price = book.low_offer;
                writes_.push_back(statistic);
            }
            // Back in Waiting.
        } else if (event.lowest_offer >= book.low_offer) {
            // Back in Waiting.
        } else {
            throw std::logic_error("Cme Globex MDP 3.0: no transition out of LowOffer holds");
        }
    }

    // A match event, its fills from and to in the event: those of orders this feed published are its Trade
    // Summary, the session's electronic volume grows by them, and each takes what it filled off its order, as
    // it stands then; an uncross's off both its orders, each of which rested. When each is written is the
    // publication chart's.
    void match(std::size_t from, std::size_t to) {
        const std::size_t first = fills_.size();
        for (std::size_t at = from; at < to; ++at)
            if (orders_.count(raised_[at].order) != 0) fills_.push_back(raised_[at]);
        if (fills_.size() == first) return;
        const Resting resting = orders_.at(fills_[first].order);
        Write summary{};
        summary.kind = Writing::Summary;
        summary.from = first;
        summary.to = fills_.size();
        summary.update.security = resting.security;
        summary.update.buy = resting.buy;
        pending_.push_back(summary);
        auto& traded = books_[resting.security];
        for (std::size_t at = first; at < fills_.size(); ++at) traded.volume += fills_[at].qty;
        traded.last_price = fills_.back().price;
        traded.last_qty = 0;
        for (std::size_t at = fills_.size(); at > first && fills_[at - 1].price == traded.last_price; --at) traded.last_qty += fills_[at - 1].qty;
        const auto take = [&](std::uint64_t order, std::uint64_t qty) {
            const auto found = orders_.find(order);
            if (found == orders_.end()) return;
            const Resting filled = found->second;
            if (qty >= filled.qty) orders_.erase(found);
            else found->second.qty -= qty;
            lower(books_[filled.security], filled, qty, order);
        };
        for (std::size_t at = first; at < fills_.size(); ++at) {
            take(fills_[at].order, fills_[at].qty);
            if (fills_[at].crossed) take(fills_[at].aggressor, fills_[at].qty);
        }
    }

    // A match event's Trade Summary, as Cme publishes one: an entry for each price the aggression traded at,
    // in the order it reached them, and for each an order detail - the aggressor's order, then each resting
    // order filled there. Order details that do not fit one message go on in the next, with no price entries.
    void summarize(const Write& summary, std::uint64_t now, bool closes, bool end) {
        auto& book = books_[summary.update.security];
        book.transact = now;

        // Each price's fills, from and to in the order they were made.
        std::vector<std::pair<std::size_t, std::size_t>> prices;
        for (std::size_t at = summary.from; at < summary.to; ++at) {
            if (prices.empty() || fills_[at].price != fills_[prices.back().first].price) prices.emplace_back(at, at + 1);
            else prices.back().second = at + 1;
        }
        const auto traded_at = [&](const std::pair<std::size_t, std::size_t>& fills) {
            std::uint64_t qty = 0;
            for (std::size_t at = fills.first; at < fills.second; ++at) qty += fills_[at].qty;
            return qty;
        };
        // The order details: each price's aggressor first, with all it was filled there, then each order it filled;
        // in an uncross every buy order, then every sell order, each once with all it was filled there. How many
        // each price names is its entry's number of orders.
        std::vector<std::pair<std::uint64_t, std::uint64_t>> details;
        std::vector<std::size_t> named;
        const auto credit = [&](std::size_t from, std::uint64_t order, std::uint64_t qty) {
            const auto it = std::find_if(details.begin() + static_cast<std::ptrdiff_t>(from), details.end(), [&](const auto& detail) { return detail.first == order; });
            if (it == details.end()) details.emplace_back(order, qty);
            else it->second += qty;
        };
        for (const auto& fills : prices) {
            const std::size_t begun = details.size();
            if (fills_[fills.first].crossed) {
                for (std::size_t at = fills.first; at < fills.second; ++at) credit(begun, fills_[at].aggressor, fills_[at].qty);
                const std::size_t sells = details.size();
                for (std::size_t at = fills.first; at < fills.second; ++at) credit(sells, fills_[at].order, fills_[at].qty);
            } else {
                details.emplace_back(fills_[fills.first].aggressor, traded_at(fills));
                for (std::size_t at = fills.first; at < fills.second; ++at) details.emplace_back(fills_[at].order, fills_[at].qty);
            }
            named.push_back(details.size() - begun);
        }

        // Every price entry goes in the first message, so an aggression through more prices than it holds is refused.
        if (prices.size() * sizeof(mdp3::md_incremental_refresh_trade_summary_incremental_refresh_trade_summary_groups_entry) + sizeof(mdp3::md_incremental_refresh_trade_summary_incremental_refresh_trade_summary_order_id_groups_entry) + (sizeof(mdp3::group_size) + sizeof(mdp3::group_size_8_byte)) > mdp3::md_incremental_refresh_trade_summary::tail_capacity)
            throw std::length_error("a match event through more prices than one Trade Summary holds");
        std::size_t sent = 0;
        for (bool summarized = false; !summarized || sent < details.size(); summarized = true) {
            mdp3::md_incremental_refresh_trade_summary out{};
            out.fields.transact_time.set(now);
            // What fits after its price entries - its two group headers set aside - is how many order details it carries.
            const std::size_t room = (mdp3::md_incremental_refresh_trade_summary::tail_capacity - (sizeof(mdp3::group_size) + sizeof(mdp3::group_size_8_byte))
                                    - (summarized ? 0 : prices.size() * sizeof(mdp3::md_incremental_refresh_trade_summary_incremental_refresh_trade_summary_groups_entry))) / sizeof(mdp3::md_incremental_refresh_trade_summary_incremental_refresh_trade_summary_order_id_groups_entry);
            const std::size_t last = std::min(details.size(), sent + room);
            // Its last message closes the event's trades where no other summary follows it, and ends the event where nothing does.
            out.fields.match_event_indicator.set_last_trade_msg(closes && last == details.size());
            out.fields.match_event_indicator.set_end_of_event(end && last == details.size());
            auto entries = mdp3::start_group_write(out).start_incremental_refresh_trade_summary();
            if (!summarized) {
                for (std::size_t price = 0; price < prices.size(); ++price) {
                    const auto& fills = prices[price];
                    entries.md_entry_px_ex(static_cast<std::int64_t>(fills_[fills.first].price)).md_entry_size_short(static_cast<std::int32_t>(traded_at(fills))).security_id(static_cast<std::int32_t>(summary.update.security)).rpt_seq(static_cast<std::uint32_t>(++book.rpt_seq)).number_of_orders(static_cast<std::int32_t>(named[price])).aggressor_side(aggressor_side_of(!summary.update.buy)).md_update_action(md_update_action_of(Action::New)).md_trade_entry_optional(static_cast<typename mdp3::md_trade_entry_optional::result_type>(fills_[fills.first].entry)).padding_2({});
                }
            }
            auto detailed = entries.end_incremental_refresh_trade_summary().start_incremental_refresh_trade_summary_order_id();
            for (; sent < last; ++sent) detailed.order_id(static_cast<std::uint64_t>(details[sent].first)).last_qty(static_cast<std::int32_t>(details[sent].second)).padding_4({});
            const auto frame = detailed.end_incremental_refresh_trade_summary_order_id();
            publisher_.publish_message(reinterpret_cast<const char*>(frame.data()), frame.size());
        }
    }

    // An instrument's electronic volume after a match event: every contract traded in the session.
    void write_volume(const Write& volume, std::uint64_t now, bool closes, bool end) {
        auto& book = books_[volume.update.security];
        book.transact = now;
        mdp3::md_incremental_refresh_volume out{};
        out.fields.transact_time.set(now);
        out.fields.match_event_indicator.set_last_volume_msg(closes);
        out.fields.match_event_indicator.set_end_of_event(end);
        const auto frame = mdp3::start_group_write(out).start_incremental_refresh_volume().md_entry_size_short(static_cast<std::int32_t>(volume.volume)).security_id(static_cast<std::int32_t>(volume.update.security)).rpt_seq(static_cast<std::uint32_t>(++book.rpt_seq)).md_update_action(md_update_action_of(Action::New)).padding_3({}).end_incremental_refresh_volume();
        publisher_.publish_message(reinterpret_cast<const char*>(frame.data()), frame.size());
    }

    // An event's statistics, from and to in what it writes: one Session Statistics message, an entry for each at
    // its price - the session's high or low trade, its high bid or low offer - each a new update to its instrument.
    void write_statistics(std::size_t from, std::size_t to, std::uint64_t now, bool closes, bool end) {
        mdp3::md_incremental_refresh_session_statistics out{};
        out.fields.transact_time.set(now);
        out.fields.match_event_indicator.set_last_stats_msg(closes);
        out.fields.match_event_indicator.set_end_of_event(end);
        auto entries = mdp3::start_group_write(out).start_incremental_refresh_session_statistics();
        for (std::size_t at = from; at < to; ++at) {
            const Write& statistic = writes_[at];
            auto& book = books_[statistic.update.security];
            book.transact = now;
            entries.md_entry_px_ex(static_cast<std::int64_t>(statistic.update.price)).security_id(static_cast<std::int32_t>(statistic.update.security)).rpt_seq(static_cast<std::uint32_t>(++book.rpt_seq)).md_update_action(md_update_action_of(Action::New)).md_entry_type_statistics(md_entry_type_statistics_of(statistic.entry)).padding_1({});
        }
        const auto frame = entries.end_incremental_refresh_session_statistics();
        publisher_.publish_message(reinterpret_cast<const char*>(frame.data()), frame.size());
    }

    // Quantity off an order where it rests: its level is changed, or deleted when it is empty, and
    // the order is changed, or deleted when nothing of it is left.
    void lower(Book& book, const Resting& resting, std::uint64_t qty, std::uint64_t order) {
        const auto take = [&](auto& levels) {
            const auto at = levels.find(resting.price);
            if (at == levels.end()) return;
            const bool gone = qty >= resting.qty;
            at->second.qty -= std::min(qty, at->second.qty);
            if (gone && at->second.orders > 0) at->second.orders -= 1;
            const Level left = at->second;
            const bool empty = left.orders == 0;
            // Its place is where it stood before it went.
            changed(book, resting.security, resting.buy, resting.price, left, empty ? Action::Delete : Action::Change,
                    order, gone ? 0 : resting.qty - qty, gone ? Action::Delete : Action::Change);
            if (empty) levels.erase(at);
        };
        if (resting.buy) take(book.bids); else take(book.asks);
    }

    // One update, kept to be written with the rest of its event, at the place its level has now.
    void changed(const Book& book, std::int32_t security, bool buy, std::int64_t price, const Level& level, Action action,
                 std::uint64_t order, std::uint64_t shown, Action order_action) {
        Write change{};
        change.update = Update{ security, buy, price, level, action, place(book, buy, price), order, shown, order_action };
        pending_.push_back(change);
    }

    // One update written, within the published depth as the level's update and the order's together
    // (linked by its reference), beyond it as the order's alone; the event's last closes its quotes.
    void write_update(const Update& update, std::uint64_t now, bool closes, bool end) {
        auto& book = books_[update.security];
        book.transact = now;
        if (update.at <= depth) {
            mdp3::md_incremental_refresh_book out{};
            out.fields.transact_time.set(now);
            out.fields.match_event_indicator.set_last_quote_msg(closes);
            out.fields.match_event_indicator.set_end_of_event(end);
            const auto frame = mdp3::start_group_write(out).start_incremental_refresh_book().md_entry_px_optional_ex(static_cast<typename mdp3::md_entry_px_optional_ex::result_type>(update.price)).md_entry_size_short_optional(static_cast<typename mdp3::md_entry_size_short_optional::result_type>(update.level.qty)).security_id(static_cast<std::int32_t>(update.security)).rpt_seq(static_cast<std::uint32_t>(++book.rpt_seq)).number_of_orders_optional(static_cast<typename mdp3::number_of_orders_optional::result_type>(update.level.orders)).md_price_level(static_cast<std::uint8_t>(update.at)).md_update_action(md_update_action_of(update.action)).md_entry_type_book(md_entry_type_book_of(update.buy)).padding_1({}).end_incremental_refresh_book().start_incremental_refresh_book_order_id().order_id(static_cast<std::uint64_t>(update.order)).md_order_priority_optional(static_cast<typename mdp3::md_order_priority_optional::result_type>(update.order)).md_display_qty_optional(static_cast<typename mdp3::md_display_qty_optional::result_type>(update.shown)).reference_id(static_cast<typename mdp3::reference_id::result_type>(1)).order_update_action(order_update_action_of(update.order_action)).padding_2({}).end_incremental_refresh_book_order_id();
            publisher_.publish_message(reinterpret_cast<const char*>(frame.data()), frame.size());
            return;
        }
        mdp3::md_incremental_refresh_order_book out{};
        out.fields.transact_time.set(now);
        out.fields.match_event_indicator.set_last_quote_msg(closes);
        out.fields.match_event_indicator.set_end_of_event(end);
        const auto frame = mdp3::start_group_write(out).start_incremental_refresh_order_book().order_id_optional(static_cast<typename mdp3::order_id_optional::result_type>(update.order)).md_order_priority_optional(static_cast<typename mdp3::md_order_priority_optional::result_type>(update.order)).md_entry_px_optional_ex(static_cast<typename mdp3::md_entry_px_optional_ex::result_type>(update.price)).md_display_qty_optional(static_cast<typename mdp3::md_display_qty_optional::result_type>(update.shown)).security_id(static_cast<std::int32_t>(update.security)).md_update_action(md_update_action_of(update.order_action)).md_entry_type_book(md_entry_type_book_of(update.buy)).padding_6({}).end_incremental_refresh_order_book();
        publisher_.publish_message(reinterpret_cast<const char*>(frame.data()), frame.size());
    }

    // An instrument's price levels, best first and as deep as the book publishes: one snapshot, which may
    // share a packet with others.
    template <typename Loop>
    void snapshot_levels(Loop& loop, std::int32_t security, const Book& book, std::uint32_t reports) {
        mdp3::snapshot_full_refresh out{};
        out.fields.last_msg_seq_num_processed.set(static_cast<std::uint32_t>(publisher_.last_packet()));
        out.fields.tot_num_reports.set(static_cast<std::uint32_t>(reports));
        out.fields.security_id.set(static_cast<std::int32_t>(security));
        out.fields.rpt_seq.set(static_cast<std::uint32_t>(book.rpt_seq));
        out.fields.transact_time.set(static_cast<std::uint64_t>(book.transact));
        stated(security, out);
        auto entries = mdp3::start_group_write(out).start_groups();
        {
            std::uint32_t at = 0;
            for (const auto& [price, level] : book.bids) {
                if (at == depth) break;
                ++at;
                entries.md_entry_px_optional_ex(static_cast<typename mdp3::md_entry_px_optional_ex::result_type>(price)).md_entry_size_short_optional(static_cast<typename mdp3::md_entry_size_short_optional::result_type>(level.qty)).number_of_orders_optional(static_cast<typename mdp3::number_of_orders_optional::result_type>(level.orders)).md_price_level_optional(static_cast<typename mdp3::md_price_level_optional::result_type>(at)).md_entry_type(md_entry_type_of(Entry::Bid));
            }
        }
        {
            std::uint32_t at = 0;
            for (const auto& [price, level] : book.asks) {
                if (at == depth) break;
                ++at;
                entries.md_entry_px_optional_ex(static_cast<typename mdp3::md_entry_px_optional_ex::result_type>(price)).md_entry_size_short_optional(static_cast<typename mdp3::md_entry_size_short_optional::result_type>(level.qty)).number_of_orders_optional(static_cast<typename mdp3::number_of_orders_optional::result_type>(level.orders)).md_price_level_optional(static_cast<typename mdp3::md_price_level_optional::result_type>(at)).md_entry_type(md_entry_type_of(Entry::Offer));
            }
        }
        // And the statistics the incremental refreshes have made, as its publication chart says (Cme Globex MDP 3.0).
        publication_snapshot_traded(entries, book);
        const auto frame = entries.end_groups();
        loop.publish_message(reinterpret_cast<const char*>(frame.data()), frame.size());
    }

    // Cme Globex MDP 3.0: SnapshotTraded.
    template <typename Entries>
    void publication_snapshot_traded([[maybe_unused]] Entries& entries, [[maybe_unused]] const Book& book) {
        if (book.traded == true) {
            entries.md_entry_px_optional_ex(static_cast<typename mdp3::md_entry_px_optional_ex::result_type>(book.last_price)).md_entry_size_short_optional(static_cast<typename mdp3::md_entry_size_short_optional::result_type>(book.last_qty)).md_entry_type(md_entry_type_of(Entry::Trade));
            entries.md_entry_size_short_optional(static_cast<typename mdp3::md_entry_size_short_optional::result_type>(book.volume)).md_entry_type(md_entry_type_of(Entry::Volume));
            entries.md_entry_px_optional_ex(static_cast<typename mdp3::md_entry_px_optional_ex::result_type>(book.high)).md_entry_type(md_entry_type_of(Entry::High));
            entries.md_entry_px_optional_ex(static_cast<typename mdp3::md_entry_px_optional_ex::result_type>(book.low)).md_entry_type(md_entry_type_of(Entry::Low));
            publication_snapshot_bid(entries, book);
        } else if (book.traded == false) {
            publication_snapshot_bid(entries, book);
        } else {
            throw std::logic_error("Cme Globex MDP 3.0: no transition out of SnapshotTraded holds");
        }
    }

    // Cme Globex MDP 3.0: SnapshotBid.
    template <typename Entries>
    void publication_snapshot_bid([[maybe_unused]] Entries& entries, [[maybe_unused]] const Book& book) {
        if (book.bid_reported == true) {
            entries.md_entry_px_optional_ex(static_cast<typename mdp3::md_entry_px_optional_ex::result_type>(book.high_bid)).md_entry_type(md_entry_type_of(Entry::HighBid));
            publication_snapshot_offer(entries, book);
        } else if (book.bid_reported == false) {
            publication_snapshot_offer(entries, book);
        } else {
            throw std::logic_error("Cme Globex MDP 3.0: no transition out of SnapshotBid holds");
        }
    }

    // Cme Globex MDP 3.0: SnapshotOffer.
    template <typename Entries>
    void publication_snapshot_offer([[maybe_unused]] Entries& entries, [[maybe_unused]] const Book& book) {
        if (book.offer_reported == true) {
            entries.md_entry_px_optional_ex(static_cast<typename mdp3::md_entry_px_optional_ex::result_type>(book.low_offer)).md_entry_type(md_entry_type_of(Entry::LowOffer));
            // Back in Waiting.
        } else if (book.offer_reported == false) {
            // Back in Waiting.
        } else {
            throw std::logic_error("Cme Globex MDP 3.0: no transition out of SnapshotOffer holds");
        }
    }

    // How many orders a snapshot of an instrument's orders carries; the rest go in the next chunk.
    static constexpr std::size_t orders_a_chunk = 40;

    // An instrument's orders, highest priority first - the order they arrived in, which their numbers
    // keep - a bid then an offer in turn, as Cme interleaves them; each chunk a packet of its own, and
    // one chunk of none where the book has no order.
    template <typename Loop>
    void snapshot_orders(Loop& loop, std::int32_t security, const Book& book, std::uint32_t reports) {
        std::vector<std::pair<std::uint64_t, const Resting*>> bids, asks, interleaved;
        for (const auto& [order, resting] : orders_)
            if (resting.security == security) (resting.buy ? bids : asks).emplace_back(order, &resting);
        std::sort(bids.begin(), bids.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
        std::sort(asks.begin(), asks.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
        for (std::size_t at = 0; at < std::max(bids.size(), asks.size()); ++at) {
            if (at < bids.size()) interleaved.push_back(bids[at]);
            if (at < asks.size()) interleaved.push_back(asks[at]);
        }
        const auto chunks = static_cast<std::uint32_t>(std::max<std::size_t>(1, (interleaved.size() + orders_a_chunk - 1) / orders_a_chunk));
        for (std::uint32_t chunk = 1; chunk <= chunks; ++chunk) {
            mdp3::snapshot_full_refresh_order_book out{};
            out.fields.last_msg_seq_num_processed.set(static_cast<std::uint32_t>(publisher_.last_packet()));
            out.fields.tot_num_reports.set(static_cast<std::uint32_t>(reports));
            out.fields.security_id.set(static_cast<std::int32_t>(security));
            out.fields.no_chunks.set(static_cast<std::uint32_t>(chunks));
            out.fields.current_chunk.set(static_cast<std::uint32_t>(chunk));
            out.fields.transact_time.set(static_cast<std::uint64_t>(book.transact));
            auto entries = mdp3::start_group_write(out).start_groups();
            const std::size_t last = std::min<std::size_t>(interleaved.size(), chunk * orders_a_chunk);
            for (std::size_t at = (chunk - 1) * orders_a_chunk; at < last; ++at) {
                const auto& [order, resting] = interleaved[at];
                entries.order_id(static_cast<std::uint64_t>(order)).md_order_priority_optional(static_cast<typename mdp3::md_order_priority_optional::result_type>(order)).md_entry_px_ex(static_cast<std::int64_t>(resting->price)).md_display_qty(static_cast<std::int32_t>(resting->qty)).md_entry_type_book(md_entry_type_book_of(resting->buy));
            }
            const auto frame = entries.end_groups();
            loop.publish_message(reinterpret_cast<const char*>(frame.data()), frame.size());
            loop.flush();
        }
        (void)book;
    }

    // What a snapshot says of an instrument that its book does not, as Cme defines the instrument.
    static void stated(std::int32_t security, mdp3::snapshot_full_refresh& out) {
        switch (security) {
            case 705041:   // CPVZ6
                out.fields.last_update_time.set(static_cast<std::uint64_t>(1793536541000297000));
                out.fields.md_security_trading_status.set(mdp3::md_security_trading_status::enum_type::not_available_for_trading);
                out.fields.low_limit_price.set(static_cast<typename mdp3::low_limit_price::result_type>(0));
                out.fields.max_price_variation.set(static_cast<typename mdp3::max_price_variation::result_type>(1500000000000));
                break;
            case 42211895:   // CBZ6
                out.fields.last_update_time.set(static_cast<std::uint64_t>(1793536541000297000));
                out.fields.md_security_trading_status.set(mdp3::md_security_trading_status::enum_type::not_available_for_trading);
                out.fields.high_limit_price.set(static_cast<typename mdp3::high_limit_price::result_type>(156000000000000));
                out.fields.low_limit_price.set(static_cast<typename mdp3::low_limit_price::result_type>(126000000000000));
                out.fields.max_price_variation.set(static_cast<typename mdp3::max_price_variation::result_type>(4000000000000));
                break;
            case 42006429:   // G4J7
                out.fields.last_update_time.set(static_cast<std::uint64_t>(1793536540000947000));
                out.fields.md_security_trading_status.set(mdp3::md_security_trading_status::enum_type::not_available_for_trading);
                out.fields.low_limit_price.set(static_cast<typename mdp3::low_limit_price::result_type>(0));
                out.fields.max_price_variation.set(static_cast<typename mdp3::max_price_variation::result_type>(25000000000));
                break;
            default:
                break;
        }
    }

    Publisher& publisher_;
    std::unordered_map<std::int32_t, Book> books_;
    std::unordered_map<std::uint64_t, Resting> orders_;
    std::vector<Raised> raised_;    // the event going on, until the engine says it is over
    std::vector<Raised> fills_;     // its fills of orders this feed published, for its Trade Summaries
    std::vector<Write>  pending_;   // what it made of the book, before its publication chart orders it
    std::vector<Write>  writes_;    // what it writes, in the chart's order
    std::unordered_map<std::string, std::optional<std::int64_t>> dated_;   // each group's trade date last announced
    bool statuses_open_ = false;   // has the channel published a status of an event of changes not yet ended
    std::uint64_t statuses_at_ = 0;   // and the time of its last such status
};
}
