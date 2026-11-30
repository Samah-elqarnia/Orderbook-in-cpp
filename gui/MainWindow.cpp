#include "MainWindow.h"

#include <QComboBox>
#include <QFormLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QHeaderView>
#include <QLabel>
#include <QPushButton>
#include <QSpinBox>
#include <QTableWidget>
#include <QVBoxLayout>
#include <memory>

namespace
{
QTableWidget* createTable(const QStringList& headers)
{
    auto* table = new QTableWidget();
    table->setColumnCount(headers.size());
    table->setHorizontalHeaderLabels(headers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->horizontalHeader()->setStretchLastSection(true);
    table->verticalHeader()->hide();
    return table;
}
}

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle("C++ Order Book");
    resize(1000, 700);

    orderIdInput_ = new QSpinBox();
    orderIdInput_->setRange(1, 2147483647);
    orderIdInput_->setValue(1);

    sideInput_ = new QComboBox();
    sideInput_->addItems({"Buy", "Sell"});

    priceInput_ = new QSpinBox();
    priceInput_->setRange(-2147483647, 2147483647);
    priceInput_->setValue(100);

    quantityInput_ = new QSpinBox();
    quantityInput_->setRange(1, 2147483647);
    quantityInput_->setValue(10);

    typeInput_ = new QComboBox();
    typeInput_->addItems({
        "Good Till Canceled",
        "Fill And Kill",
        "Fill Or Kill",
        "Good For Day",
        "Market"
    });

    auto* addButton = new QPushButton("Add Order");
    auto* cancelButton = new QPushButton("Cancel Order");

    auto* form = new QFormLayout();
    form->addRow("Order ID:", orderIdInput_);
    form->addRow("Side:", sideInput_);
    form->addRow("Price:", priceInput_);
    form->addRow("Quantity:", quantityInput_);
    form->addRow("Type:", typeInput_);
    form->addRow(addButton);
    form->addRow(cancelButton);

    auto* controls = new QGroupBox("Order Controls");
    controls->setLayout(form);

    bidsTable_ = createTable({"Price", "Quantity"});
    asksTable_ = createTable({"Price", "Quantity"});
    tradesTable_ = createTable({"Bid ID", "Bid Price", "Ask ID", "Ask Price", "Quantity"});

    auto* bidsGroup = new QGroupBox("Bids");
    auto* bidsLayout = new QVBoxLayout();
    bidsLayout->addWidget(bidsTable_);
    bidsGroup->setLayout(bidsLayout);

    auto* asksGroup = new QGroupBox("Asks");
    auto* asksLayout = new QVBoxLayout();
    asksLayout->addWidget(asksTable_);
    asksGroup->setLayout(asksLayout);

    auto* tradesGroup = new QGroupBox("Trades");
    auto* tradesLayout = new QVBoxLayout();
    tradesLayout->addWidget(tradesTable_);
    tradesGroup->setLayout(tradesLayout);

    auto* grid = new QGridLayout();
    grid->addWidget(controls, 0, 0);
    grid->addWidget(bidsGroup, 0, 1);
    grid->addWidget(asksGroup, 0, 2);
    grid->addWidget(tradesGroup, 1, 0, 1, 3);
    grid->setColumnStretch(1, 1);
    grid->setColumnStretch(2, 1);
    grid->setRowStretch(1, 1);

    auto* central = new QWidget();
    central->setLayout(grid);
    setCentralWidget(central);

    connect(addButton, &QPushButton::clicked, this, &MainWindow::addOrder);
    connect(cancelButton, &QPushButton::clicked, this, &MainWindow::cancelOrder);

    refreshBook();
}

void MainWindow::addOrder()
{
    OrderType type = static_cast<OrderType>(typeInput_->currentIndex());
    const Side side = sideInput_->currentIndex() == 0 ? Side::Buy : Side::Sell;

    auto order = std::make_shared<Order>(
        type,
        static_cast<OrderId>(orderIdInput_->value()),
        side,
        static_cast<Price>(priceInput_->value()),
        static_cast<Quantity>(quantityInput_->value())
    );

    appendTrades(orderbook_.AddOrder(order));
    refreshBook();
}

void MainWindow::cancelOrder()
{
    orderbook_.CancelOrder(static_cast<OrderId>(orderIdInput_->value()));
    refreshBook();
}

void MainWindow::refreshBook()
{
    const OrderbookLevelInfos levels = orderbook_.GetOrderInfos();
    const LevelInfos& bids = levels.GetBids();
    const LevelInfos& asks = levels.GetAsks();

    bidsTable_->setRowCount(static_cast<int>(bids.size()));
    for (std::size_t row = 0; row < bids.size(); ++row)
    {
        bidsTable_->setItem(static_cast<int>(row), 0,
            new QTableWidgetItem(QString::number(bids[row].price_)));
        bidsTable_->setItem(static_cast<int>(row), 1,
            new QTableWidgetItem(QString::number(bids[row].quantity_)));
    }

    asksTable_->setRowCount(static_cast<int>(asks.size()));
    for (std::size_t row = 0; row < asks.size(); ++row)
    {
        asksTable_->setItem(static_cast<int>(row), 0,
            new QTableWidgetItem(QString::number(asks[row].price_)));
        asksTable_->setItem(static_cast<int>(row), 1,
            new QTableWidgetItem(QString::number(asks[row].quantity_)));
    }
}

void MainWindow::appendTrades(const Trades& trades)
{
    tradesTable_->setRowCount(tradesTable_->rowCount() + static_cast<int>(trades.size()));
    int row = tradesTable_->rowCount() - static_cast<int>(trades.size());

    for (const Trade& trade : trades)
    {
        const TradeInfo& bid = trade.GetBidTrade();
        const TradeInfo& ask = trade.GetAskTrade();

        tradesTable_->setItem(row, 0,
            new QTableWidgetItem(QString::number(bid.orderId_)));
        tradesTable_->setItem(row, 1,
            new QTableWidgetItem(QString::number(bid.price_)));
        tradesTable_->setItem(row, 2,
            new QTableWidgetItem(QString::number(ask.orderId_)));
        tradesTable_->setItem(row, 3,
            new QTableWidgetItem(QString::number(ask.price_)));
        tradesTable_->setItem(row, 4,
            new QTableWidgetItem(QString::number(bid.quantity_)));
        ++row;
    }
}
