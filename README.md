# Limit Order Book

A C++17 matching engine with price-time priority, a REST API, SQLite persistence and a Next.js dashboard.

## Features
- Limit orders, partial fills, cancel
- Event log in SQLite, replayed on restart
- Live book, price chart, order and trade history

## Run (Windows, MSYS2 MinGW64)
```
g++ -std=c++17 -D_WIN32_WINNT=0x0A00 -Iinclude src/server.cpp src/OrderBook.cpp -o server.exe -lsqlite3 -lws2_32
.\server.exe
cd web
npm install
npm run dev
```

## Test
```
g++ -std=c++17 -Iinclude tests/test.cpp src/OrderBook.cpp -o test.exe -lsqlite3
.\test.exe
```

## Benchmark
Matching engine only (no network or database), 1M synthetic orders, single thread, `-O2`:

| Add p50 | Add p99 | Cancel p99 | Throughput |
|---|---|---|---|
| 200 ns | 700 ns | 300 ns | ~3.5M orders/sec |

## Limitations
No authentication or rate limiting. Prices are floating point.
