# C++ Limit Order Book

A header-and-source implementation of an in-memory limit order book in C++. The project supports adding, modifying, and cancelling orders, matching buy and sell orders by price-time priority, and reporting the resulting trades and visible order-book levels.


## Features

- Limit and market order types
- Buy and sell sides
- Good-till-cancelled, fill-and-kill, fill-or-kill, good-for-day, and market order categories
- Price-time matching with ordered bid and ask maps
- Order cancellation and modification
- Trade results containing the bid and ask order IDs, prices, and quantities
- Best visible bid and ask level snapshots 
- A background thread for pruning good-for-day orders

## Project Layout

| File | Purpose |
| --- | --- |
| `Orderbook.h`, `Orderbook.cpp` | Core order-book API and matching implementation |
| `Order.h` | Order state and quantity filling |
| `OrderModify.h` | Request used to replace an existing order |
| `OrderType.h` | Available order types |
| `Side.h` | Buy/sell side enum |
| `Trade.h`, `TradeInfo.h` | Trade result types |
| `OrderbookLevelInfos.h`, `LevelInfo.h` | Visible bid and ask snapshot types |
| `Usings.h`, `Constants.h` | Shared aliases and constants |
| `main.cpp` | Current placeholder entry point |
| `initial_code.cpp` | Earlier monolithic implementation/reference; it is not the current build entry point |
| `test.cpp` | Placeholder for future tests |

## Core Types

### Price, quantity, and order ID

```cpp
using Price = std::int32_t;
using Quantity = std::uint32_t;
using OrderId = std::uint32_t;
```

### Order types

```cpp
enum class OrderType {
    GoodTillCanceled,
    FillAndKill,
    FillOrKill,
    GoodForDay,
    Market
};
```

### Side

```cpp
enum class Side {
    Buy,
    Sell
};
```

### Main operations

- `Trades AddOrder(OrderPointer)` adds an order and returns trades produced by matching.
- `void CancelOrder(OrderId)` removes an existing order.
- `Trades ModifyOrder(OrderModify)` cancels and replaces an existing order while preserving its order type.
- `std::size_t Size() const` returns the number of live orders.
- `OrderbookLevelInfos GetOrderInfos() const` returns aggregated bid and ask price levels.

### Trade result

Each `Trade` contains a bid-side `TradeInfo` and an ask-side `TradeInfo`. A `TradeInfo` includes:

- `orderId_`
- `price_`
- `quantity_`

### Order-book snapshot

`GetOrderInfos()` returns an `OrderbookLevelInfos` object with separate vectors for bids and asks. Each `LevelInfo` contains:

- `price_`
- `quantity_`

## Matching Rules

1. The highest bid is matched against the lowest ask.
2. A buy and sell match when the bid price is greater than or equal to the ask price.
3. The trade quantity is the smaller remaining quantity of the two orders.
4. Filled orders are removed from the book.
5. `std::list` preserves insertion order for orders at the same price level.

## Requirements

- A C++20-capable compiler
- A standard library with `<format>` support
- Thread support
- macOS or POSIX time APIs for the good-for-day pruning thread

