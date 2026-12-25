#ifndef EXCHANGE_H
#define EXCHANGE_H

#include "OrderBook.h"
#include <sqlite3.h>
#include <chrono>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

struct Info
{
    Side side;
    double price;
    int quantity, filled;
    bool cancelled;
};

// Order book + SQLite event log. Every add and cancel is saved in sequence;
// on startup the events are replayed to rebuild the same book and trades.
class Exchange
{
public:
    OrderBook book;
    std::map<int, Info> orders;
    std::vector<long long> times; // one per trade (ms)

    explicit Exchange(const std::string &path)
    {
        if (sqlite3_open(path.c_str(), &db) != SQLITE_OK)
            throw std::runtime_error("cannot open database");
        run("CREATE TABLE IF NOT EXISTS events(seq INTEGER PRIMARY KEY, type INTEGER, id INTEGER,"
            " side INTEGER, price REAL, quantity INTEGER, time INTEGER)");

        sqlite3_stmt *s = nullptr;
        sqlite3_prepare_v2(db, "SELECT type,id,side,price,quantity,time FROM events ORDER BY seq", -1, &s, nullptr);
        while (sqlite3_step(s) == SQLITE_ROW)
        {
            const int id = sqlite3_column_int(s, 1);
            if (sqlite3_column_int(s, 0) == 0)
                applyAdd(id, sqlite3_column_int(s, 2) == 0 ? Side::BUY : Side::SELL,
                         sqlite3_column_double(s, 3), sqlite3_column_int(s, 4), sqlite3_column_int64(s, 5));
            else
                applyCancel(id);
        }
        sqlite3_finalize(s);
    }
    ~Exchange() { sqlite3_close(db); }
    Exchange(const Exchange &) = delete;
    Exchange &operator=(const Exchange &) = delete;

    // Returns the new order ID. Caller validates price and quantity.
    int add(Side side, double price, int quantity)
    {
        const int id = orders.empty() ? 1 : orders.rbegin()->first + 1;
        const long long time = std::chrono::duration_cast<std::chrono::milliseconds>(
                                   std::chrono::system_clock::now().time_since_epoch()).count();
        save(0, id, side, price, quantity, time); // save first, then apply
        applyAdd(id, side, price, quantity, time);
        return id;
    }

    bool cancel(int id)
    {
        auto it = orders.find(id);
        if (it == orders.end() || it->second.cancelled || it->second.filled == it->second.quantity)
            return false;
        save(1, id, it->second.side, 0, 0, 0);
        applyCancel(id);
        return true;
    }

private:
    sqlite3 *db = nullptr;

    void run(const char *sql)
    {
        if (sqlite3_exec(db, sql, nullptr, nullptr, nullptr) != SQLITE_OK)
            throw std::runtime_error(sqlite3_errmsg(db));
    }

    void save(int type, int id, Side side, double price, int quantity, long long time)
    {
        sqlite3_stmt *s = nullptr;
        sqlite3_prepare_v2(db, "INSERT INTO events(type,id,side,price,quantity,time) VALUES(?,?,?,?,?,?)", -1, &s, nullptr);
        sqlite3_bind_int(s, 1, type);
        sqlite3_bind_int(s, 2, id);
        sqlite3_bind_int(s, 3, side == Side::BUY ? 0 : 1);
        sqlite3_bind_double(s, 4, price);
        sqlite3_bind_int(s, 5, quantity);
        sqlite3_bind_int64(s, 6, time);
        const int result = sqlite3_step(s);
        sqlite3_finalize(s);
        if (result != SQLITE_DONE)
            throw std::runtime_error("could not save event");
    }

    void applyAdd(int id, Side side, double price, int quantity, long long time)
    {
        orders[id] = {side, price, quantity, 0, false};
        const size_t before = book.getTrades().size();
        book.addOrder(Order(id, price, quantity, side));
        for (size_t i = before; i < book.getTrades().size(); ++i)
        {
            const Trade &t = book.getTrades()[i];
            orders[t.buyOrderId].filled += t.quantity;
            orders[t.sellOrderId].filled += t.quantity;
            times.push_back(time);
        }
    }

    void applyCancel(int id)
    {
        if (book.cancelOrder(id))
            orders[id].cancelled = true;
    }
};

#endif
