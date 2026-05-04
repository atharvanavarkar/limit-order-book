#include "../include/OrderBook.h"
#include <iostream>

using namespace std;

int main()
{
    OrderBook ob;

    // Add multiple orders to generate more trades
    ob.addOrder(Order(1, 100, 10, Side::BUY));
    ob.addOrder(Order(2, 101, 5, Side::BUY));
    ob.addOrder(Order(3, 102, 7, Side::SELL));
    ob.addOrder(Order(4, 99, 8, Side::SELL));
    ob.addOrder(Order(5, 98, 6, Side::SELL));
    ob.addOrder(Order(6, 103, 4, Side::BUY));
    ob.addOrder(Order(7, 97, 9, Side::SELL));
    ob.addOrder(Order(8, 104, 3, Side::BUY));
    ob.addOrder(Order(9, 96, 5, Side::SELL));
    ob.addOrder(Order(10, 105, 2, Side::BUY));
    ob.addOrder(Order(11, 95, 7, Side::SELL));
    ob.addOrder(Order(12, 106, 1, Side::BUY));
    ob.addOrder(Order(13, 107, 3, Side::BUY));
    ob.addOrder(Order(14, 94, 4, Side::SELL));
    ob.addOrder(Order(15, 108, 1, Side::BUY));

    ob.printOrderBook();

    ob.cancelOrder(2);

    ob.printOrderBook();

    ob.printTrades();

    return 0;
}