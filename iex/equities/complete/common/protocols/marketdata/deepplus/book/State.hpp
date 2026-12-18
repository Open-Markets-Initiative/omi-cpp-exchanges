#pragma once

#include <algorithm>
#include <boost/unordered/unordered_node_map.hpp>
#include <cstddef>
#include <deque>
#include <functional>
#include <utility>
#include <vector>

#include "Types.hpp"

namespace sim::deepplus::book {

// declared ahead, as a routing index points across the tree
class Book;
template <typename Compare> class BookSide;
class Level;
class Order;
class Routing;
class MarketByPrice;

// where a queue's members live: one pool for every queue of a kind, a member never moving while it rests
template <typename Member>
class Pool {
public:
    // storage for one member, reused from one given back before the pool grows
    Member* take() {
        if (recycled_ != nullptr) {
            Member* node = recycled_;
            recycled_ = node->next_;
            *node = Member{};
            return node;
        }

        storage_.emplace_back();
        return &storage_.back();
    }

    // a member that has left its queue, kept for the next take()
    void give(Member* node) {
        node->prior_ = nullptr;
        node->next_ = recycled_;
        recycled_ = node;
    }

    // how much storage is held: the most members held at once
    std::size_t held() const { return storage_.size(); }

private:
    std::deque<Member> storage_;
    Member* recycled_ = nullptr;
};

// an intrusive FIFO, allocating Fifo: the members hold each other
template <typename Member>
class Queue {
public:
    // rest a member at the tail
    void rest(Member* node) {
        node->prior_ = tail_;
        node->next_ = nullptr;

        if (tail_ != nullptr) {
            tail_->next_ = node;
        } else {
            head_ = node;
        }

        tail_ = node;
    }

    // take one member out of the queue
    void remove(Member* node) {
        if (node == nullptr) {
            return;
        }

        if (node->prior_ != nullptr) {
            node->prior_->next_ = node->next_;
        } else {
            head_ = node->next_;
        }

        if (node->next_ != nullptr) {
            node->next_->prior_ = node->prior_;
        } else {
            tail_ = node->prior_;
        }
    }

    bool empty() const { return head_ == nullptr; }

    // the member at the front, which is the one a Fifo allocation fills first
    const Member* front() const { return head_; }

private:
    Member* head_ = nullptr;
    Member* tail_ = nullptr;
};

// a side's levels kept CONTIGUOUS: sorted keys in one array, the best last, each beside a level that never moves
template <typename Key, typename Member, typename Compare>
class Ladder {
public:
    Ladder() = default;

    Ladder(const Ladder&) = delete;
    Ladder& operator=(const Ladder&) = delete;

    ~Ladder() {
        for (Member* member : members_) {
            unmake(member);
        }
    }

    bool empty() const { return keys_.empty(); }
    std::size_t size() const { return keys_.size(); }

    // the member at a key, made where there is none: the member, and whether it was made
    std::pair<Member*, bool> claim(Key at) {
        const std::size_t place = place_of(at);

        if (holds(place, at)) {
            return {members_[place], false};
        }

        Member* const made = make();
        made->price(at);
        keys_.insert(keys_.begin() + static_cast<std::ptrdiff_t>(place), at);
        members_.insert(members_.begin() + static_cast<std::ptrdiff_t>(place), made);

        return {made, true};
    }

    // the member at a key, or null where there is none: asked after in the same search, nothing made
    Member* locate(Key at) {
        const std::size_t place = place_of(at);
        return holds(place, at) ? members_[place] : nullptr;
    }

    // a member leaves, found where it is by its own key
    void close(Member* at) {
        const std::size_t place = place_of(at->price());

        keys_.erase(keys_.begin() + static_cast<std::ptrdiff_t>(place));
        members_.erase(members_.begin() + static_cast<std::ptrdiff_t>(place));
        unmake(at);
    }

    // a reader walks the members as an ordered map's, best key first
    struct Entry {
        const Key& first;
        const Member& second;
    };

    class const_iterator {
    public:
        Entry operator*() const { return {key_[-1], *member_[-1]}; }

        // an entry held where -> reaches it, as a map's iterator reaches its pair
        struct Arrow {
            Entry entry;
            const Entry* operator->() const { return &entry; }
        };

        Arrow operator->() const { return {**this}; }

        const_iterator& operator++() {
            --key_;
            --member_;
            return *this;
        }

        bool operator==(const const_iterator& other) const { return key_ == other.key_; }

    private:
        friend class Ladder;

        const_iterator(const Key* key, Member* const* member) : key_(key), member_(member) {}

        // just past the entry, walking down: the best entry is the arrays' last
        const Key* key_;
        Member* const* member_;
    };

    const_iterator begin() const { return past(keys_.size()); }
    const_iterator end() const { return past(0); }

    const_iterator find(Key at) const {
        const std::size_t place = place_of(at);
        return holds(place, at) ? past(place + 1) : end();
    }

    // the best member and its key, or null where there is none: the arrays' last
    const Member* best() const { return members_.empty() ? nullptr : members_.back(); }
    const Key* best_key() const { return keys_.empty() ? nullptr : &keys_.back(); }

private:
    const_iterator past(std::size_t place) const { return {keys_.data() + place, members_.data() + place}; }

    // where a key is, or would be made: how many keys are worse than it, searched from the best end
    std::size_t place_of(Key at) const {
        const Compare better{};
        const Key* const keys = keys_.data();
        std::size_t high = keys_.size();
        std::size_t step = 1;

        while (step <= high && !better(at, keys[high - step])) {
            high -= step;
            step *= 2;
        }

        const std::size_t low = step <= high ? high - step + 1 : 0;

        return static_cast<std::size_t>(
            std::partition_point(keys + low, keys + high, [&](Key key) { return better(at, key); }) - keys);
    }

    // whether the key at a place is the one asked after: not worse, which the place says, and not better
    bool holds(std::size_t place, Key at) const { return place < keys_.size() && !Compare{}(keys_[place], at); }

    Member* make() { return new Member(); }
    void unmake(Member* member) { delete member; }

    std::vector<Key> keys_;
    std::vector<Member*> members_;
};

// routing/{OrderId} addressed Key on OrderId
class Routing {
public:
    // the member this index resolves to: routing is Of="Order", as orders is
    Order* order() const { return order_; }
    void order(Order* value) { order_ = value; }

    // key: cleared with the book
    Key key() const { return key_; }
    void key(Key value) { key_ = value; }

    // side: cleared with the book
    Side side() const { return side_; }
    void side(Side value) { side_ = value; }

    // price: cleared with the book
    Price price() const { return price_; }
    void price(Price value) { price_ = value; }

private:
    Order* order_ = nullptr;
    Key key_ = {};
    Side side_ = {};
    Price price_ = {};
};

// books/{Key}/sides/{Side}/levels/{Price} addressed Key on Price, walked BySide
class Level {
public:
    // its Price, which its side keeps it by: made once and never moved, it holds its own key
    Price price() const { return price_; }
    void price(Price value) { price_ = value; }

    // total: the total its members rest with, kept as they rest, fill and leave
    Quantity total() const { return total_; }
    void total(Quantity value) { total_ = value; }

    // count: how many members rest here, kept as they rest and leave
    std::size_t count() const { return count_; }
    void count(std::size_t value) { count_ = value; }

    // books/{Key}/sides/{Side}/levels/{Price}/orders/{Arrival}
    Queue<Order>& orders() { return orders_; }
    const Queue<Order>& orders() const { return orders_; }

private:
    Price price_ = {};
    Quantity total_ = 0;
    std::size_t count_ = 0;
    Queue<Order> orders_;
};

// Where a Level is held: the Level itself, made once and never moved by its side's Ladder,
// which a member resting in it keeps.
using LevelAt = Level*;

// books/{Key}/sides/{Side}/levels/{Price}/orders/{Arrival} addressed Insertion, allocating Fifo
class Order {
public:
    // the declaration states no fields for a Order; the quantity it rests with is all a book can hold without them
    Quantity size() const { return size_; }
    void size(Quantity value) { size_ = value; }

    // where the level it rests in is held, for as long as it rests there: a discard, a fill or a restatement reaches it through this, and one emptied closes where it is
    LevelAt level_at() const { return level_at_; }
    void level_at(LevelAt value) { level_at_ = value; }

    // the member queued behind this one, for a reader walking in arrival order
    const Order* behind() const { return next_; }

private:
    Quantity size_ = 0;
    LevelAt level_at_ = {};

    // the queue's links, the container's rather than the declaration's
    Order* next_ = nullptr;
    Order* prior_ = nullptr;

    template <typename Member> friend class Queue;
    template <typename Member> friend class Pool;
};

// books/{Key}/sides/{Side} addressed Key on Side
template <typename Compare>
class BookSide {
public:
    // books/{Key}/sides/{Side}/levels/{Price}
    const Ladder<Price, Level, Compare>& levels() const { return levels_; }

    // asked after and made in one search, from the best end: the member, and whether it was made
    std::pair<Level*, bool> levels_claim(Price at) { return levels_.claim(at); }
    // asked after in the same search, nothing made: the member, or null where none is held
    Level* levels_locate(Price at) { return levels_.locate(at); }
    // closed where it is: the member an order kept (Helpers.Positioned)
    void levels_close(Level* at) { levels_.close(at); }
    // the best member and its key, or null where nothing rests on this side
    const Level* levels_best() const { return levels_.best(); }
    const Price* levels_best_key() const { return levels_.best_key(); }

private:
    Ladder<Price, Level, Compare> levels_;
};

// books/{Key} addressed Key on Key
class Book {
public:
    // books/{Key}/sides/{Side}
    BookSide<std::greater<Price>>& bids() { return bids_; }
    const BookSide<std::greater<Price>>& bids() const { return bids_; }
    BookSide<std::less<Price>>& asks() { return asks_; }
    const BookSide<std::less<Price>>& asks() const { return asks_; }

private:
    BookSide<std::greater<Price>> bids_;
    BookSide<std::less<Price>> asks_;
};

// what order_add reports; reported is false where it ended before reaching them
struct OrderAddReport {
    bool reported = false;
    Side order_side{};   // OrderSide
    Price order_price{};   // OrderPrice
    std::optional<Quantity> level_qty{};   // LevelQty
    std::optional<Price> bid_price{};   // BidPrice
    std::optional<Quantity> bid_qty{};   // BidQty
    std::optional<Price> ask_price{};   // AskPrice
    std::optional<Quantity> ask_qty{};   // AskQty
};

// what order_delete reports; reported is false where it ended before reaching them
struct OrderDeleteReport {
    bool reported = false;
    Key key{};   // Key
    Side order_side{};   // OrderSide
    Price order_price{};   // OrderPrice
    std::optional<Quantity> level_qty{};   // LevelQty
    std::optional<Price> bid_price{};   // BidPrice
    std::optional<Quantity> bid_qty{};   // BidQty
    std::optional<Price> ask_price{};   // AskPrice
    std::optional<Quantity> ask_qty{};   // AskQty
};

// what order_execute reports; reported is false where it ended before reaching them
struct OrderExecuteReport {
    bool reported = false;
    Side order_side{};   // OrderSide
    Price order_price{};   // OrderPrice
    std::optional<Quantity> level_qty{};   // LevelQty
};

// what order_replace reports; reported is false where it ended before reaching them
struct OrderReplaceReport {
    bool reported = false;
    Side order_side{};   // OrderSide
    Price order_price{};   // OrderPrice
    std::optional<Quantity> level_qty{};   // LevelQty
    std::optional<Quantity> new_level_qty{};   // NewLevelQty
    Price moved{};   // Moved
    std::optional<Price> bid_price{};   // BidPrice
    std::optional<Quantity> bid_qty{};   // BidQty
    std::optional<Price> ask_price{};   // AskPrice
    std::optional<Quantity> ask_qty{};   // AskQty
};

// what top reports; reported is false where it ended before reaching them
struct TopReport {
    bool reported = false;
    std::optional<Price> bid_price{};   // BidPrice
    std::optional<Quantity> bid_qty{};   // BidQty
    std::optional<Price> ask_price{};   // AskPrice
    std::optional<Quantity> ask_qty{};   // AskQty
};

// The book itself: every collection the model hangs off its root, every scalar it holds per listing, and the operations a feed may ask of it
class MarketByPrice {
public:
    // How many orders the routing is reserved for when the book is made, as the venue's data was measured, so it is sized once rather than rehashed while orders arrive
    static constexpr std::size_t routing_reserved = 65536; // Orders

    MarketByPrice() {
        routing_.reserve(routing_reserved);
    }

    explicit MarketByPrice(std::size_t orders) {
        routing_.reserve(orders);
    }

    // What a message does to the book
    OrderAddReport order_add(OrderId orderId, Key key, Side side, Price price, Quantity qty);
    OrderDeleteReport order_delete(OrderId orderId);
    OrderExecuteReport order_execute(OrderId orderId, Quantity qty);
    OrderReplaceReport order_replace(OrderId orderId, OrderId newOrderId, Price newPrice, Quantity newQty);
    TopReport top(Key key) const;

    // books/{Key}
    const boost::unordered_node_map<Key, Book, std::hash<Key>>& books() const { return books_; }

    // routing/{OrderId}
    const boost::unordered_node_map<OrderId, Routing, std::hash<OrderId>>& routing() const { return routing_; }

    // how much storage the book holds for orders, bounded by members being given back
    std::size_t order_pooled() const { return order_pool_.held(); }

private:
    boost::unordered_node_map<Key, Book, std::hash<Key>> books_;
    boost::unordered_node_map<OrderId, Routing, std::hash<OrderId>> routing_;
    Pool<Order> order_pool_;

    // The ways in
    Book& books_open(Key at) { return books_[at]; }
    Book* books_locate(Key at) {
        const auto found = books_.find(at);
        return found == books_.end() ? nullptr : &found->second;
    }
    const Book* books_seen(Key at) const {
        const auto found = books_.find(at);
        return found == books_.end() ? nullptr : &found->second;
    }

    Routing& routing_open(OrderId at) { return routing_[at]; }
    auto routing_claim(OrderId at) { return routing_.try_emplace(at); }
    auto routing_find(OrderId at) { return routing_.find(at); }
    Routing* routing_found(typename boost::unordered_node_map<OrderId, Routing, std::hash<OrderId>>::iterator at) { return at == routing_.end() ? nullptr : &at->second; }
    void routing_close(typename boost::unordered_node_map<OrderId, Routing, std::hash<OrderId>>::iterator at) { routing_.erase(at); }

    // The routed paths, written once each rather than inlined into every operation that walks them
    template <typename Held> Order* rest_order_into(Held& held, Price price, Quantity size);
    Order* rest_order(Key key, Side side, Price price, Quantity size);
    void discard_order(const Routing& routed);
    void draw_order(const Routing& routed, Quantity by);
};

}
