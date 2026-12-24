#ifndef ORDERBOOK_H
#define ORDERBOOK_H

#include "Order.h"
#include <functional>
#include <list>
#include <map>
#include <unordered_map>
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

private:
    template <class Book, class Crosses>
    void match(Order &incoming, Book &opposite, Crosses crosses);
};

#endif