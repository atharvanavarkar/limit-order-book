#ifndef ORDER_H
#define ORDER_H

#include <string>

enum class Side
{
    BUY,
    SELL
};

struct Order
{
    int id;
    double price;
    int quantity;
    Side side;

    Order() : id(0), price(0), quantity(0), side(Side::BUY) {}
    Order(int id_, double price_, int quantity_, Side side_)
        : id(id_), price(price_), quantity(quantity_), side(side_) {}
};

#endif