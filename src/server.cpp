#include "OrderBook.h"
#include "../third_party/httplib.h"
#include "../third_party/json.hpp"
#include <chrono>
#include <iostream>
#include <vector>
#include <map>
#include <mutex>
#include <string>

using json = nlohmann::json;

struct Info
{
    std::string side;
    double price;
    int quantity, filled;
    bool cancelled;
};

int main()
{
    OrderBook book;
    std::mutex lock; // requests arrive on several threads
    int nextId = 1;
    std::map<int, Info> orders;   // every accepted order
    std::vector<long long> times; // when each trade happened (ms)
    httplib::Server server;

    server.set_default_headers({{"Access-Control-Allow-Origin", "*"},
                                {"Access-Control-Allow-Methods", "GET, POST, DELETE, OPTIONS"},
                                {"Access-Control-Allow-Headers", "Content-Type"}});
    server.Options(".*", [](const httplib::Request &, httplib::Response &res)
                   { res.status = 204; });

    auto reply = [](httplib::Response &res, const json &body, int status = 200)
    {
        res.status = status;
        res.set_content(body.dump(-1, ' ', false, json::error_handler_t::replace), "application/json");
    };

    server.Post("/orders", [&](const httplib::Request &req, httplib::Response &res)
                {
        const json in = json::parse(req.body, nullptr, false);
        if (!in.is_object() || !in.contains("side") || !in.contains("price") || !in.contains("quantity") ||
            (in["side"] != "buy" && in["side"] != "sell") || !in["price"].is_number() ||
            !in["quantity"].is_number_integer())
            return reply(res, {{"error", "need side (buy/sell), price, integer quantity"}}, 400);

        const double price = in["price"].get<double>();
        const double quantity = in["quantity"].get<double>();
        if (price <= 0 || quantity <= 0 || quantity > 1000000)
            return reply(res, {{"error", "price or quantity out of range"}}, 400);

        std::lock_guard<std::mutex> guard(lock);
        const int id = nextId++;
        orders[id] = {in["side"].get<std::string>(), price, static_cast<int>(quantity), 0, false};
        const size_t before = book.getTrades().size();
        book.addOrder(Order(id, price, static_cast<int>(quantity),
                            in["side"] == "buy" ? Side::BUY : Side::SELL));

        json fills = json::array();
        for (size_t i = before; i < book.getTrades().size(); ++i)
        {
            const Trade &t = book.getTrades()[i];
            orders[t.buyOrderId].filled += t.quantity;
            orders[t.sellOrderId].filled += t.quantity;
            times.push_back(std::chrono::duration_cast<std::chrono::milliseconds>(
                                std::chrono::system_clock::now().time_since_epoch()).count());
            fills.push_back({{"price", t.price}, {"quantity", t.quantity}});
        }
        reply(res, {{"id", id}, {"fills", fills}}, 201); });

    server.Delete(R"(/orders/(\d{1,9}))", [&](const httplib::Request &req, httplib::Response &res)
                  {
        std::lock_guard<std::mutex> guard(lock);
        const int id = std::stoi(req.matches[1].str());
        if (!book.cancelOrder(id))
            return reply(res, {{"error", "order not found"}}, 404);
        orders[id].cancelled = true;
        reply(res, {{"cancelled", true}}); });

    server.Get("/book", [&](const httplib::Request &, httplib::Response &res)
               {
        std::lock_guard<std::mutex> guard(lock);
        auto toJson = [&](Side side) {
            json out = json::array();
            for (const auto &[price, quantity] : book.levels(side))
                out.push_back({{"price", price}, {"quantity", quantity}});
            return out;
        };
        reply(res, {{"bids", toJson(Side::BUY)}, {"asks", toJson(Side::SELL)}}); });

    server.Get("/orders", [&](const httplib::Request &, httplib::Response &res)
               {
        std::lock_guard<std::mutex> guard(lock);
        json out = json::array();
        for (auto it = orders.rbegin(); it != orders.rend(); ++it)
        {
            const Info &o = it->second;
            const char *status = o.cancelled ? "Cancelled" : o.filled == o.quantity ? "Filled" : o.filled ? "Partly filled" : "Open";
            out.push_back({{"id", it->first}, {"side", o.side}, {"price", o.price},
                           {"quantity", o.quantity}, {"filled", o.filled}, {"status", status}});
        }
        reply(res, out); });

    server.Get("/trades", [&](const httplib::Request &, httplib::Response &res)
               {
        std::lock_guard<std::mutex> guard(lock);
        json out = json::array();
        const auto &trades = book.getTrades();
        for (size_t i = trades.size(); i-- > 0;)
            out.push_back({{"id", i + 1}, {"time", times[i]}, {"buyId", trades[i].buyOrderId},
                           {"sellId", trades[i].sellOrderId}, {"price", trades[i].price},
                           {"quantity", trades[i].quantity}});
        reply(res, out); });

    std::cout << "API running on http://localhost:8080" << std::endl;
    if (!server.listen("0.0.0.0", 8080))
    {
        std::cerr << "Could not start: is port 8080 in use?\n";
        return 1;
    }
}