#ifndef ORDERBOOK_H
#define ORDERBOOK_H

#include "Order.h"
#include <functional>
#include <list>
#include <map>
#include <unordered_map>
#include <utility>
#include <vector>

struct Trade
{
    int buyOrderId;
    int sellOrderId;
    double price;
    int quantity;
};

class OrderBook
{
private:
    using Level = std::list<Order>;

    std::map<double, Level, std::greater<double>> bids; // highest first
    std::map<double, Level> asks;                       // lowest first

    // ID -> position of the resting order inside its price level
    std::unordered_map<int, Level::iterator> orderMap;
    std::vector<Trade> trades;

public:
    bool addOrder(const Order &order); // false if rejected
    bool cancelOrder(int orderId);     // false if not resting
    void printOrderBook() const;
    void printTrades() const;
    const std::vector<Trade> &getTrades() const { return trades; }

    // {price, total quantity} per level, best price first
    std::vector<std::pair<double, int>> levels(Side side) const
    {
        std::vector<std::pair<double, int>> out;
        auto collect = [&](const auto &book)
        {
            for (const auto &[price, level] : book)
            {
                int total = 0;
                for (const Order &o : level)
                    total += o.quantity;
                out.emplace_back(price, total);
            }
        };
        if (side == Side::BUY)
            collect(bids);
        else
            collect(asks);
        return out;
    }

private:
    template <class Book, class Crosses>
    void match(Order &incoming, Book &opposite, Crosses crosses);
};

#endif