# C++ Limit Order Book

A C++ limit order book with a Qt 6 desktop interface. The project is organized into separate **core** and **GUI** directories so matching logic remains independent from the user interface.

The application stores orders in memory and supports price-time priority matching, order cancellation, order modification, trade generation, and bid/ask level snapshots.

## Features

- Buy and sell limit orders
- Market orders
- Good-till-canceled, fill-and-kill, fill-or-kill, and good-for-day order types
- Price-time matching
- Order cancellation and modification
- Trade history
- Aggregated bid and ask levels
- Qt 6 desktop interface

## Project Structure

```text
.
├── CMakeLists.txt
├── README.md
├── core/
│   ├── Constants.h
│   ├── LevelInfo.h
│   ├── Order.h
│   ├── OrderModify.h
│   ├── OrderType.h
│   ├── Orderbook.h
│   ├── Orderbook.cpp
│   ├── OrderbookLevelInfos.h
│   ├── Side.h
│   ├── Trade.h
│   ├── TradeInfo.h
│   └── Usings.h
└── gui/
    ├── main.cpp
    ├── MainWindow.h
    └── MainWindow.cpp
```
## Core Types

```cpp
using Price = std::int32_t;
using Quantity = std::uint32_t;
using OrderId = std::uint32_t;
```

```cpp
enum class Side {
    Buy,
    Sell
};
```

```cpp
enum class OrderType {
    GoodTillCanceled,
    FillAndKill,
    FillOrKill,
    GoodForDay,
    Market
};
```

## Matching Rules

1. The highest bid is matched against the lowest ask.
2. A match occurs when the bid price is greater than or equal to the ask price.
3. The trade quantity is the smaller remaining quantity of the matched orders.
4. Filled orders are removed from the order book.
5. Orders at the same price preserve insertion order.

## Qt GUI

The desktop interface provides:

- Order ID, side, price, quantity, and order-type controls
- An **Add Order** button
- A **Cancel Order** button that uses the entered order ID
- Separate bid and ask tables
- A trade-history table
- Automatic order-book refresh after each action
