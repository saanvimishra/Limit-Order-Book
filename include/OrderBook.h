#ifndef ORDER_BOOK_H
#define ORDER_BOOK_H

#include <map>
#include <unordered_map>
#include <list>
#include <vector>
#include <iostream>
#include <iomanip>
#include <cstdint>
#include "Order.h"
#include "PriceLevel.h"

// represents a trade that occurs when a buy and sell order are matched
struct Trade {
    uint64_t buy_order_id;
    uint64_t sell_order_id;
    uint32_t price_cents;
    uint32_t quantity;
    uint64_t timestamp;

    void print() const {
        std::cout<< " [TRADE] Buy ID #" << buy_order_id
            << " Sell ID #" << sell_order_id
            << " | " << quantity << " shares @ $" 
            << std::fixed << std::setprecision(2) << price_cents / 100.0
            << " Timestamp: " << timestamp
            << "\n";
    }
};

// location data of data stored in hashmap for order lookup
struct OrderLocation {
    Intent intent;
    uint32_t price_cents;
    std::list<Order>::iterator order_iter;
};

class OrderBook {
private:
    // buy ladder: highest bid at begin()
    std::map<uint32_t, PriceLevel, std::greater<uint32_t>> bids;
    //key: price, value: PriceLevel queue

    // sell ladder: lowest ask at begin()
    std::map<uint32_t, PriceLevel> asks;
    //key: price, value: PriceLevel queue

    // hashmap for order lookup by order id
    std::unordered_map<uint64_t, OrderLocation> order_map;
    //maps order id to order location

    // insert a resting limit order into the order book
    bool add_resting_order(const Order& order);

public:
    OrderBook() = default;

    // matches an incoming order (limit or market) and returns executed trade
    std::vector<Trade> process_order(Order order);

    // cancel an existing order by its order id
    bool cancel_order(uint64_t order_id);

    bool get_best_bid(uint32_t& out_price) const;
    bool get_best_ask(uint32_t& out_price) const;
    size_t active_order_count() const { return order_map.size(); }
    bool is_empty() const { return bids.empty() && asks.empty(); }

    void print_order_book() const;
};

#endif