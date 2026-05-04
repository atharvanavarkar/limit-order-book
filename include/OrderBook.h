#ifndef ORDERBOOK_H
#define ORDERBOOK_H

#include "Order.h"
#include <map>
#include <queue>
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
    std::map<double, std::queue<Order>, std::greater<double>> bids;
    std::map<double, std::queue<Order>, std::greater<double>> asks;

    std::unordered_map<int, Order> orderMap;
    std::vector<Trade> trades;

public:
    void addOrder(const Order &order);
    void cancelOrder(int orderId);
    void printOrderBook();
    void printTrades();

private:
    void matchBuy(Order order);
    void matchSell(Order order);
};

#endif