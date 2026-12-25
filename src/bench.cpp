#include "OrderBook.h"
#include <algorithm>
#include <chrono>
#include <iostream>
#include <random>
#include <string>
#include <vector>

using Clock = std::chrono::steady_clock;

static long long nanos(Clock::time_point a, Clock::time_point b)
{
    return std::chrono::duration_cast<std::chrono::nanoseconds>(b - a).count();
}

static void report(const std::string &name, std::vector<long long> &ns)
{
    std::sort(ns.begin(), ns.end());
    const size_t n = ns.size();
    std::cout << name << " (" << n << " calls)  p50: " << ns[n / 2]
              << " ns  p99: " << ns[n * 99 / 100]
              << " ns  p99.9: " << ns[n * 999 / 1000] << " ns\n";
}

int main()
{
    const int N = 1000000;
    std::mt19937 rng(42); // fixed seed: same orders every run
    std::uniform_int_distribution<int> price(95, 105), qty(1, 10), side(0, 1);
    std::vector<Order> input;
    input.reserve(N);
    for (int id = 1; id <= N; ++id)
        input.emplace_back(id, price(rng), qty(rng), side(rng) ? Side::BUY : Side::SELL);

    // Run 1: latency of each add, plus a cancel of a random earlier order
    OrderBook book;
    std::vector<long long> adds, cancels;
    adds.reserve(N);
    for (int i = 0; i < N; ++i)
    {
        auto start = Clock::now();
        book.addOrder(input[i]);
        adds.push_back(nanos(start, Clock::now()));

        if (i % 4 == 3)
        {
            const int id = std::uniform_int_distribution<int>(std::max(1, i - 100), i + 1)(rng);
            start = Clock::now();
            const bool cancelled = book.cancelOrder(id);
            const auto took = nanos(start, Clock::now());
            if (cancelled) // only count real cancels
                cancels.push_back(took);
        }
    }

    // Run 2: throughput, without a timer around every call
    OrderBook fresh;
    auto start = Clock::now();
    for (const Order &o : input)
        fresh.addOrder(o);
    const double seconds = nanos(start, Clock::now()) / 1e9;

    report("add   ", adds);
    if (!cancels.empty())
        report("cancel", cancels);
    std::cout << "throughput: " << static_cast<long long>(N / seconds) << " orders/sec\n"
              << "trades: " << fresh.getTrades().size() << '\n';
}