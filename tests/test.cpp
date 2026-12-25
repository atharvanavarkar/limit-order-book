#include "Exchange.h"
#include <cstdio>
#include <iostream>

#define CHECK(x) do { if (!(x)) { std::cerr << "FAILED line " << __LINE__ << ": " #x "\n"; return 1; } } while (0)

int main()
{
    std::remove("test.db");
    {
        Exchange e("test.db");
        e.add(Side::SELL, 102, 10); // 1
        e.add(Side::SELL, 101, 5);  // 2
        e.add(Side::SELL, 101, 5);  // 3
        e.add(Side::BUY, 102, 7);   // 4
        const auto &t = e.book.getTrades();
        CHECK(t.size() == 2);
        CHECK(t[0].sellOrderId == 2 && t[0].price == 101 && t[0].quantity == 5); // best price, oldest first
        CHECK(t[1].sellOrderId == 3 && t[1].quantity == 2);                      // partial fill
        CHECK(!e.cancel(2));
        CHECK(e.cancel(1));
        CHECK(!e.cancel(1));
    }
    {
        Exchange e("test.db"); // restart
        CHECK(e.book.getTrades().size() == 2);
        CHECK(e.book.levels(Side::SELL).size() == 1);
        CHECK(e.book.levels(Side::SELL)[0].second == 3);
        CHECK(e.orders[1].cancelled);
        CHECK(e.add(Side::BUY, 90, 1) == 5);
    }
    std::remove("test.db");
    std::cout << "All tests passed\n";
}
