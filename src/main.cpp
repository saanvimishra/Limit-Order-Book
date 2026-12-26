#include <iostream>
#include <cassert>
#include "OrderBook.h"

using namespace std;

int main() {
    cout << "LOB Core Matching Engine & Trade Receipts Check\n";

    OrderBook book;
    uint32_t best_bid = 0;
    uint32_t best_ask = 0;

    // 1. Populate initial resting liquidity (no crosses yet)
    book.process_order(Order(1, Intent::Sell, OrderType::Limit, 10100, 30, 1000)); // $101.00 (1st in FIFO)
    book.process_order(Order(2, Intent::Sell, OrderType::Limit, 10100, 20, 1001)); // $101.00 (2nd in FIFO)
    book.process_order(Order(3, Intent::Sell, OrderType::Limit, 10150, 50, 1002)); // $101.50

    book.process_order(Order(4, Intent::Buy, OrderType::Limit, 10050, 40, 1003));  // $100.50 (Best Bid)
    book.process_order(Order(5, Intent::Buy, OrderType::Limit, 10000, 60, 1004));  // $100.00

    book.print_order_book();

    // 2. Aggressive Limit Buy: Buy 60 shares @ up to $101.25
    // Fills 30 @ $101.00 (#1), 20 @ $101.00 (#2), and rests remaining 10 @ $101.25
    cout << "\nSubmitting Aggressive Limit Buy #6: 60 shares @ $101.25...\n";
    auto trades1 = book.process_order(Order(6, Intent::Buy, OrderType::Limit, 10125, 60, 1005));
    for (const auto& t : trades1) t.print();

    assert(trades1.size() == 2);
    assert(trades1[0].sell_order_id == 1 && trades1[0].quantity == 30 && trades1[0].price_cents == 10100);
    assert(trades1[1].sell_order_id == 2 && trades1[1].quantity == 20 && trades1[1].price_cents == 10100);
    assert(book.get_best_bid(best_bid) && best_bid == 10125);
    assert(book.get_best_ask(best_ask) && best_ask == 10150);

    book.print_order_book();

    // 3. Market Sell: Sell 35 shares at market price
    // Fills 10 @ $101.25 (#6) and 25 @ $100.50 (#4, leaving 15 shares open on #4)
    cout << "\nSubmitting Market Sell #7: 35 shares @ MARKET...\n";
    auto trades2 = book.process_order(Order(7, Intent::Sell, OrderType::Market, 0, 35, 1006));
    for (const auto& t : trades2) t.print();

    assert(trades2.size() == 2);
    assert(trades2[0].buy_order_id == 6 && trades2[0].quantity == 10 && trades2[0].price_cents == 10125);
    assert(trades2[1].buy_order_id == 4 && trades2[1].quantity == 25 && trades2[1].price_cents == 10050);
    assert(book.get_best_bid(best_bid) && best_bid == 10050);

    // 4. Verify Order #4 still has 15 shares and can be canceled cleanly
    assert(book.cancel_order(4) == true);
    assert(book.get_best_bid(best_bid) && best_bid == 10000);

    book.print_order_book();
    cout << "\nDay-5 [PASSED]\n";
    return 0;
}