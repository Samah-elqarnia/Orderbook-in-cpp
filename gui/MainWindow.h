#pragma once

#include <QMainWindow>

#include "Orderbook.h"

class QComboBox;
class QLineEdit;
class QSpinBox;
class QTableWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private:
    void addOrder();
    void cancelOrder();
    void refreshBook();
    void appendTrades(const Trades& trades);

    Orderbook orderbook_;
    QSpinBox* orderIdInput_;
    QComboBox* sideInput_;
    QSpinBox* priceInput_;
    QSpinBox* quantityInput_;
    QComboBox* typeInput_;
    QTableWidget* bidsTable_;
    QTableWidget* asksTable_;
    QTableWidget* tradesTable_;
};
