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

### Core files

| File | Purpose |
| --- | --- |
| `core/Orderbook.h`, `core/Orderbook.cpp` | Order-book API and matching implementation |
| `core/Order.h` | Order details, fill state, and quantity tracking |
| `core/OrderModify.h` | Request used to replace an existing order |
| `core/OrderType.h` | Available order types |
| `core/Side.h` | Buy and sell sides |
| `core/Trade.h`, `core/TradeInfo.h` | Trade results |
| `core/OrderbookLevelInfos.h`, `core/LevelInfo.h` | Aggregated visible bid and ask levels |
| `core/Usings.h`, `core/Constants.h` | Shared aliases and constants |

### GUI files

| File | Purpose |
| --- | --- |
| `gui/main.cpp` | Qt application entry point |
| `gui/MainWindow.h` | Main-window declarations |
| `gui/MainWindow.cpp` | Order controls, tables, and Qt event handling |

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

## Core API

```cpp
Trades AddOrder(OrderPointer order);
void CancelOrder(OrderId orderId);
Trades ModifyOrder(OrderModify order);
std::size_t Size() const;
OrderbookLevelInfos GetOrderInfos() const;
```

An order is represented by a shared pointer:

```cpp
auto order = std::make_shared<Order>(
    OrderType::GoodTillCanceled,
    1,       // order ID
    Side::Buy,
    100,     // price
    10       // quantity
);

Trades trades = orderbook.AddOrder(order);
```

Each `Trade` contains separate bid and ask trade information:

```cpp
struct TradeInfo {
    OrderId orderId_;
    Price price_;
    Quantity quantity_;
};
```

`GetOrderInfos()` returns `LevelInfo` entries for visible bids and asks:

```cpp
struct LevelInfo {
    Price price_;
    Quantity quantity_;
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

## Requirements

- macOS
- C++20-capable compiler
- CMake 3.16 or newer
- Qt 6 Widgets
- Thread support

## Build

Install the dependencies:

```sh
brew install cmake qt
```

Configure and build:

```sh
cmake -S . -B build -DCMAKE_PREFIX_PATH="$(brew --prefix qt)"
cmake --build build
```

Open the application:

```sh
open build/OrderbookGUI.app
```

