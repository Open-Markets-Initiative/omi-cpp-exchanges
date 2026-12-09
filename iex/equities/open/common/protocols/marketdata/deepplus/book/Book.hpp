#pragma once

#include "State.hpp"

namespace sim::deepplus::book {

// books/{Key}/sides/{Side}/levels/{Price}/orders/{Arrival}, below the side.
// Templated because the sides are DIFFERENT types - the comparator differs - so one
// body serves both, and the branch above says which it is called with.
template <typename Held>
inline Order* MarketByPrice::rest_order_into(Held& held, Price price, Quantity size) {
    Level& level = held.levels_open(price);
    Order* placed = order_pool_.take();
    level.orders().rest(placed);
    placed->size(size);
    level.total(static_cast<Quantity>(level.total() + size));
    level.count(level.count() + 1);

    return placed;
}

// books/{Key}/sides/{Side}/levels/{Price}/orders/{Arrival}: rest a new member at the tail of its queue
inline Order* MarketByPrice::rest_order(Key key, Side side, Price price, Quantity size) {
    Book& book = books_open(key);

    // the sides are different types, so this BRANCHES rather than selecting one
    if (side == Side::Bid) {
        return rest_order_into(book.bids(), price, size);
    }
    if (side == Side::Ask) {
        return rest_order_into(book.asks(), price, size);
    }

    // a value the enum does not name reaches no side. Reading it as the last mapping
    // instead is what put one venue's implied bids and book resets into the offers
    return nullptr;
}

// books/{Key}/sides/{Side}/levels/{Price}/orders/{Arrival}, below the side.
// Templated because the sides are DIFFERENT types - the comparator differs - so one
// body serves both, and the branch above says which it is called with.
template <typename Held>
inline void MarketByPrice::discard_order_from(Held& held, Price price, Order* node) {
    const auto level_at = held.levels_find(price);
    Level* level = held.levels_found(level_at);

    if (level == nullptr) {
        return;
    }

    level->total(static_cast<Quantity>(level->total() - node->size()));
    level->count(level->count() - 1);
    level->orders().remove(node);
    order_pool_.give(node);

    // the step the queue hung off goes with it: a ladder derives its best price from
    // its first entry, so one holding nothing would answer as the touch
    if (level->orders().empty()) {
        held.levels_close(level_at);
    }
}

// books/{Key}/sides/{Side}/levels/{Price}/orders/{Arrival}: take the member a routing index resolved out of its queue
inline void MarketByPrice::discard_order(const Routing& routed) {
    Book* book = books_locate(routed.key());

    if (book == nullptr) {
        return;
    }

    // the sides are different types, so this BRANCHES rather than selecting one
    if (routed.side() == Side::Bid) {
        discard_order_from(book->bids(), routed.price(), routed.order());
        return;
    }
    if (routed.side() == Side::Ask) {
        discard_order_from(book->asks(), routed.price(), routed.order());
        return;
    }
}

// books/{Key}/sides/{Side}/levels/{Price}/orders/{Arrival}, below the side.
// Templated because the sides are DIFFERENT types - the comparator differs - so one
// body serves both, and the branch above says which it is called with.
template <typename Held>
inline void MarketByPrice::draw_order_in(Held& held, Price price, Order* node, Quantity by) {
    Level* level = held.levels_locate(price);

    if (level == nullptr) {
        return;
    }

    node->size(static_cast<Quantity>(node->size() - by));
    level->total(static_cast<Quantity>(level->total() - by));
}

// books/{Key}/sides/{Side}/levels/{Price}/orders/{Arrival}: draw a located member down, and the total its holder keeps with it
inline void MarketByPrice::draw_order(const Routing& routed, Quantity by) {
    Book* book = books_locate(routed.key());

    if (book == nullptr) {
        return;
    }

    // the sides are different types, so this BRANCHES rather than selecting one
    if (routed.side() == Side::Bid) {
        draw_order_in(book->bids(), routed.price(), routed.order(), by);
        return;
    }
    if (routed.side() == Side::Ask) {
        draw_order_in(book->asks(), routed.price(), routed.order(), by);
        return;
    }
}

// OrderAdd: 12 statement(s)
inline OrderAddReport MarketByPrice::order_add(OrderId orderId, Key key, Side side, Price price, Quantity qty) {
    // what this reports, filled in where each output's statement stands
    OrderAddReport report;

    // routing/{OrderId}: applies only where nothing is held at this address, and makes the entry written below
    const auto [routing_made, routing_vacant] = routing_claim(orderId);

    if (!routing_vacant) {
        return report;   // already held: a second one would leave the first with nothing routing to it
    }

    // books/{Key}/sides/{Side}/levels/{Price}/orders/{Arrival}: rest a new member at the tail of its queue
    Order* order_placed = rest_order(key, side, price, qty);

    // routing/{OrderId}: the id now routes to the member just rested
    Routing& routing_entry = *routing_found(routing_made);
    routing_entry.order(order_placed);
    routing_entry.key(key);
    routing_entry.side(side);
    routing_entry.price(price);
    // OrderSide: reported as it stands here
    report.order_side = side;

    // OrderPrice: reported as it stands here
    report.order_price = price;

    // LevelQty: the total of the member of levels the operation is about, as the book stands here,
    // and nothing where none is there
    Book* book_found = books_locate(key);

    if (book_found != nullptr) {
        if (side == Side::Bid) {
            if (const auto* member = book_found->bids().levels_locate(price)) {
                report.level_qty = member->total();
            }
        }
        if (side == Side::Ask) {
            if (const auto* member = book_found->asks().levels_locate(price)) {
                report.level_qty = member->total();
            }
        }
    }

    // BidPrice, BidQty, AskPrice, AskQty: the best of each side as the book stands here,
    // and nothing where a side is empty
    if (book_found != nullptr) {
        if (const auto* best = book_found->bids().levels_best_key()) {
            report.bid_price = *best;
        }
        if (const auto* best = book_found->bids().levels_best()) {
            report.bid_qty = best->total();
        }
        if (const auto* best = book_found->asks().levels_best_key()) {
            report.ask_price = *best;
        }
        if (const auto* best = book_found->asks().levels_best()) {
            report.ask_qty = best->total();
        }
    }

    report.reported = true;

    return report;
}

// OrderDelete: 11 statement(s)
inline OrderDeleteReport MarketByPrice::order_delete(OrderId orderId) {
    // what this reports, filled in where each output's statement stands
    OrderDeleteReport report;

    // routing/{OrderId}: the subject, resolved by the id the message carries
    const auto routed_at = routing_find(orderId);
    Routing* routed = routing_found(routed_at);

    if (routed == nullptr) {
        return report;   // Ignore="true": routes nowhere
    }

    if (routed->order() == nullptr) {
        return report;   // the entry points at no member, so it resolves to nothing
    }

    // bound: Key, copied out before any statement can discard the entry
    const Key key_held = routed->key();

    // bound: Side, copied out before any statement can discard the entry
    const Side side_held = routed->side();

    // bound: Price, copied out before any statement can discard the entry
    const Price price_held = routed->price();

    // Key: reported as it stands here
    report.key = key_held;

    // OrderSide: reported as it stands here
    report.order_side = side_held;

    // OrderPrice: reported as it stands here
    report.order_price = price_held;

    // books/{Key}/sides/{Side}/levels/{Price}/orders/{Arrival}: the member the subject resolved to leaves its queue
    discard_order(*routed);

    // routing/{OrderId}: the id no longer routes
    routing_close(routed_at);   // where the Locate found it

    // LevelQty: the total of the member of levels the operation is about, as the book stands here,
    // and nothing where none is there
    Book* book_found = books_locate(key_held);

    if (book_found != nullptr) {
        if (side_held == Side::Bid) {
            if (const auto* member = book_found->bids().levels_locate(price_held)) {
                report.level_qty = member->total();
            }
        }
        if (side_held == Side::Ask) {
            if (const auto* member = book_found->asks().levels_locate(price_held)) {
                report.level_qty = member->total();
            }
        }
    }

    // BidPrice, BidQty, AskPrice, AskQty: the best of each side as the book stands here,
    // and nothing where a side is empty
    if (book_found != nullptr) {
        if (const auto* best = book_found->bids().levels_best_key()) {
            report.bid_price = *best;
        }
        if (const auto* best = book_found->bids().levels_best()) {
            report.bid_qty = best->total();
        }
        if (const auto* best = book_found->asks().levels_best_key()) {
            report.ask_price = *best;
        }
        if (const auto* best = book_found->asks().levels_best()) {
            report.ask_qty = best->total();
        }
    }

    report.reported = true;

    return report;
}

// OrderExecute: 5 statement(s)
inline OrderExecuteReport MarketByPrice::order_execute(OrderId orderId, Quantity qty) {
    // what this reports, filled in where each output's statement stands
    OrderExecuteReport report;

    // routing/{OrderId}: the subject, resolved by the id the message carries
    const auto routed_at = routing_find(orderId);
    Routing* routed = routing_found(routed_at);

    if (routed == nullptr) {
        return report;   // Ignore="true": routes nowhere
    }

    if (routed->order() == nullptr) {
        return report;   // the entry points at no member, so it resolves to nothing
    }

    // bound: Key, copied out before any statement can discard the entry
    const Key key_held = routed->key();

    // bound: Side, copied out before any statement can discard the entry
    const Side side_held = routed->side();

    // bound: Price, copied out before any statement can discard the entry
    const Price price_held = routed->price();

    // OrderSide: reported as it stands here
    report.order_side = side_held;

    // OrderPrice: reported as it stands here
    report.order_price = price_held;

    // books/{Key}/sides/{Side}/levels/{Price}/orders/{Arrival}: draw the member down by Qty
    Order* order = routed->order();

    if (order->size() > qty) {
        draw_order(*routed, qty);
    } else {
        // Exhausted="Discard": a fill for at least the resting size takes the whole member,
        // and no delete follows it on the wire
        discard_order(*routed);

        // and the id no longer routes: the member it resolved to is gone, and the
        // declaration has no verb for cascading one discard into its index
        routing_close(routed_at);   // where the Locate found it
    }

    // LevelQty: the total of the member of levels the operation is about, as the book stands here,
    // and nothing where none is there
    Book* book_found = books_locate(key_held);

    if (book_found != nullptr) {
        if (side_held == Side::Bid) {
            if (const auto* member = book_found->bids().levels_locate(price_held)) {
                report.level_qty = member->total();
            }
        }
        if (side_held == Side::Ask) {
            if (const auto* member = book_found->asks().levels_locate(price_held)) {
                report.level_qty = member->total();
            }
        }
    }

    report.reported = true;

    return report;
}

// OrderReplace: 16 statement(s)
inline OrderReplaceReport MarketByPrice::order_replace(OrderId orderId, OrderId newOrderId, Price newPrice, Quantity newQty) {
    // what this reports, filled in where each output's statement stands
    OrderReplaceReport report;

    // routing/{OrderId}: the subject, resolved by the id the message carries
    const auto routed_at = routing_find(orderId);
    Routing* routed = routing_found(routed_at);

    if (routed == nullptr) {
        return report;   // Ignore="true": routes nowhere
    }

    if (routed->order() == nullptr) {
        return report;   // the entry points at no member, so it resolves to nothing
    }

    // bound: Key, copied out before any statement can discard the entry
    const Key key_held = routed->key();

    // bound: Side, copied out before any statement can discard the entry
    const Side side_held = routed->side();

    // bound: Price, copied out before any statement can discard the entry
    const Price price_held = routed->price();

    // OrderSide: reported as it stands here
    report.order_side = side_held;

    // OrderPrice: reported as it stands here
    report.order_price = price_held;

    // books/{Key}/sides/{Side}/levels/{Price}/orders/{Arrival}: the member the subject resolved to leaves its queue
    discard_order(*routed);

    // routing/{OrderId}: the id no longer routes
    routing_close(routed_at);   // where the Locate found it

    // books/{Key}/sides/{Side}/levels/{Price}/orders/{Arrival}: the member this rests, where its condition holds
    Order* order_placed = nullptr;

    if (newQty != 0) {
        // books/{Key}/sides/{Side}/levels/{Price}/orders/{Arrival}: rest a new member at the tail of its queue
        order_placed = rest_order(key_held, side_held, newPrice, newQty);
    }

    if (newQty != 0) {
        // routing/{OrderId}: the id now routes to the member just rested
        Routing& routing_entry = routing_open(newOrderId);
        routing_entry.order(order_placed);
        routing_entry.key(key_held);
    }

    if (newQty != 0) {
        // routing/{OrderId}: the id now routes to the member just rested
        Routing& routing_entry = routing_open(newOrderId);
        routing_entry.side(side_held);
    }

    if (newQty != 0) {
        // routing/{OrderId}: the id now routes to the member just rested
        Routing& routing_entry = routing_open(newOrderId);
        routing_entry.price(newPrice);
    }

    // LevelQty: the total of the member of levels the operation is about, as the book stands here,
    // and nothing where none is there
    Book* book_found = books_locate(key_held);

    if (book_found != nullptr) {
        if (side_held == Side::Bid) {
            if (const auto* member = book_found->bids().levels_locate(price_held)) {
                report.level_qty = member->total();
            }
        }
        if (side_held == Side::Ask) {
            if (const auto* member = book_found->asks().levels_locate(price_held)) {
                report.level_qty = member->total();
            }
        }
    }

    // NewLevelQty: the total of the member of levels the operation is about, as the book stands here,
    // and nothing where none is there
    if (book_found != nullptr) {
        if (side_held == Side::Bid) {
            if (const auto* member = book_found->bids().levels_locate(newPrice)) {
                report.new_level_qty = member->total();
            }
        }
        if (side_held == Side::Ask) {
            if (const auto* member = book_found->asks().levels_locate(newPrice)) {
                report.new_level_qty = member->total();
            }
        }
    }

    // Moved: reported as it stands here
    report.moved = static_cast<decltype(newPrice)>(newPrice - price_held);

    // BidPrice, BidQty, AskPrice, AskQty: the best of each side as the book stands here,
    // and nothing where a side is empty
    if (book_found != nullptr) {
        if (const auto* best = book_found->bids().levels_best_key()) {
            report.bid_price = *best;
        }
        if (const auto* best = book_found->bids().levels_best()) {
            report.bid_qty = best->total();
        }
        if (const auto* best = book_found->asks().levels_best_key()) {
            report.ask_price = *best;
        }
        if (const auto* best = book_found->asks().levels_best()) {
            report.ask_qty = best->total();
        }
    }

    report.reported = true;

    return report;
}

// Top: 4 statement(s)
inline TopReport MarketByPrice::top(Key key) {
    // what this reports, filled in where each output's statement stands
    TopReport report;

    // BidPrice, BidQty, AskPrice, AskQty: the best of each side as the book stands here,
    // and nothing where a side is empty
    Book* book_found = books_locate(key);

    if (book_found != nullptr) {
        if (const auto* best = book_found->bids().levels_best_key()) {
            report.bid_price = *best;
        }
        if (const auto* best = book_found->bids().levels_best()) {
            report.bid_qty = best->total();
        }
        if (const auto* best = book_found->asks().levels_best_key()) {
            report.ask_price = *best;
        }
        if (const auto* best = book_found->asks().levels_best()) {
            report.ask_qty = best->total();
        }
    }

    report.reported = true;

    return report;
}

}
