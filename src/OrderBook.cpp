#include "OrderBook.h"
#include <algorithm>
#include <iostream>
#include <iterator>

bool OrderBook::addOrder(const Order &order)
{
    // Only resting IDs are checked for duplicates
    if (order.quantity <= 0 || order.price <= 0 || orderMap.count(order.id))
        return false;

    Order incoming = order;
    const bool isBuy = incoming.side == Side::BUY;

    if (isBuy)
        match(incoming, asks, [&](double ask)
              { return ask <= incoming.price; });
    else
        match(incoming, bids, [&](double bid)
              { return bid >= incoming.price; });

    if (incoming.quantity > 0)
    {
        Level &level = isBuy ? bids[incoming.price] : asks[incoming.price];
        level.push_back(incoming);
        orderMap[incoming.id] = std::prev(level.end());
    }
    return true;
}

template <class Book, class Crosses>
void OrderBook::match(Order &incoming, Book &opposite, Crosses crosses)
{
    while (incoming.quantity > 0 && !opposite.empty())
    {
        auto best = opposite.begin();
        if (!crosses(best->first))
            break;

        Level &level = best->second;
        Order &resting = level.front();
        const int qty = std::min(incoming.quantity, resting.quantity);
        const bool isBuy = incoming.side == Side::BUY;

        trades.push_back({isBuy ? incoming.id : resting.id,
                          isBuy ? resting.id : incoming.id,
                          best->first, qty});

        incoming.quantity -= qty;
        resting.quantity -= qty;

        if (resting.quantity == 0)
        {
            orderMap.erase(resting.id);
            level.pop_front();
        }
        if (level.empty())
            opposite.erase(best);
    }
}

bool OrderBook::cancelOrder(int orderId)
{
    auto found = orderMap.find(orderId);
    if (found == orderMap.end())
        return false;

    auto position = found->second;
    const double price = position->price;

    auto removeFrom = [&](auto &book)
    {
        auto level = book.find(price);
        level->second.erase(position);
        if (level->second.empty())
            book.erase(level);
    };

    if (position->side == Side::BUY)
        removeFrom(bids);
    else
        removeFrom(asks);

    orderMap.erase(found);
    return true;
}

void OrderBook::printOrderBook() const
{
    auto print = [](const auto &book)
    {
        for (const auto &[price, level] : book)
        {
            int total = 0;
            for (const Order &o : level)
                total += o.quantity;
            std::cout << "Price: " << price << " Qty: " << total << '\n';
        }
    };

    std::cout << "\n--- ORDER BOOK ---\nSELL (Asks):\n";
    print(asks);
    std::cout << "BUY (Bids):\n";
    print(bids);
}

void OrderBook::printTrades() const
{
    for (const Trade &t : trades)
        std::cout << "Trade: BUY#" << t.buyOrderId << " SELL#" << t.sellOrderId
                  << " Qty: " << t.quantity << " Price: " << t.price << '\n';
}