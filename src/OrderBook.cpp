#include "../include/OrderBook.h"
#include <iostream>

using namespace std;

void OrderBook::addOrder(const Order &order)
{
    if (order.side == Side::BUY)
    {
        matchBuy(order);
    }
    else
    {
        matchSell(order);
    }
}

void OrderBook::matchBuy(Order buy)
{
    while (buy.quantity > 0 && !asks.empty())
    {
        auto bestAsk = asks.begin();

        if (bestAsk->first > buy.price)
            break;

        auto &q = bestAsk->second;
        Order &sell = q.front();

        int tradedQty = min(buy.quantity, sell.quantity);

        cout << "Trade: BUY " << tradedQty << " @ " << bestAsk->first << endl;

        Trade t;
        t.buyOrderId = buy.id;
        t.sellOrderId = sell.id;
        t.price = bestAsk->first;
        t.quantity = tradedQty;
        trades.push_back(t);

        buy.quantity -= tradedQty;
        sell.quantity -= tradedQty;

        if (sell.quantity == 0)
            q.pop();
        if (q.empty())
            asks.erase(bestAsk);
    }

    if (buy.quantity > 0)
    {
        bids[buy.price].push(buy);
        orderMap.insert({buy.id, buy});
    }
}

void OrderBook::matchSell(Order sell)
{
    while (sell.quantity > 0 && !bids.empty())
    {
        auto bestBid = bids.begin();

        if (bestBid->first < sell.price)
            break;

        auto &q = bestBid->second;
        Order &buy = q.front();

        int tradedQty = min(sell.quantity, buy.quantity);

        cout << "Trade: SELL " << tradedQty << " @ " << bestBid->first << endl;

        Trade t;
        t.buyOrderId = buy.id;
        t.sellOrderId = sell.id;
        t.price = bestBid->first;
        t.quantity = tradedQty;
        trades.push_back(t);

        sell.quantity -= tradedQty;
        buy.quantity -= tradedQty;

        if (buy.quantity == 0)
            q.pop();
        if (q.empty())
            bids.erase(bestBid);
    }

    if (sell.quantity > 0)
    {
        asks[sell.price].push(sell);
        orderMap.insert({sell.id, sell});
    }
}

void OrderBook::cancelOrder(int orderId)
{
    if (orderMap.find(orderId) == orderMap.end())
    {
        cout << "Order not found\n";
        return;
    }

    Order ord = orderMap[orderId];
    auto &book = (ord.side == Side::BUY) ? bids : asks;

    if (book.find(ord.price) != book.end())
    {
        auto &q = book[ord.price];
        queue<Order> temp;

        while (!q.empty())
        {
            Order curr = q.front();
            q.pop();
            if (curr.id != orderId)
                temp.push(curr);
        }

        q = temp;
        if (q.empty())
            book.erase(ord.price);
    }

    orderMap.erase(orderId);
    cout << "Order " << orderId << " cancelled\n";
}

void OrderBook::printOrderBook()
{
    cout << "\n--- ORDER BOOK ---\n";

    cout << "SELL (Asks):\n";
    for (auto &p : asks)
    {
        cout << "Price: " << p.first << " Qty: " << p.second.front().quantity << endl;
    }

    cout << "BUY (Bids):\n";
    for (auto &p : bids)
    {
        cout << "Price: " << p.first << " Qty: " << p.second.front().quantity << endl;
    }
}

void OrderBook::printTrades()
{
    for (auto &t : trades)
    {
        cout << "Trade: BUY#" << t.buyOrderId
             << " SELL#" << t.sellOrderId
             << " Qty: " << t.quantity
             << " Price: " << t.price << endl;
    }
}