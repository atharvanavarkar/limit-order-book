# Limit Order Book (C++)

A small C++17 limit order book implementation with:

- Buy and sell order entry
- Price-time priority queues
- Automatic matching on crossing prices
- Order cancellation by ID

## Build

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

## Run

From the `build` directory:

```bash
./orderbook
```

On Windows (PowerShell), executable is typically:

```powershell
.\Debug\orderbook.exe
```

## Project Structure

```text
limit-order-book/
│── CMakeLists.txt
│── README.md
│
├── include/
│   ├── Order.h
│   ├── OrderBook.h
│
├── src/
│   ├── OrderBook.cpp
│   ├── main.cpp
```
