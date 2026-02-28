#pragma once

#include "common/types.h"
#include "data/candlestick.h"
#include "data/order.h"
#include "data/position.h"
#include "indicators/indicators.h"
#include "strategy/strategy.h"
#include "risk/risk_manager.h"
#include <vector>
#include <span>
#include <chrono>
#include <format>
#include <string>
#include <iostream>

// ============================================================================
// 交易引擎 - 声明
// ============================================================================

class TradingEngine {
public:
    TradingEngine();

    void initialize();
    void onMarketData(const Candlestick& candle);
    bool submitOrder(const Order& order);
    void printSummary() const;

private:
    void executeBuy(Price price);
    void executeSell(Price price);
    Order createOrder(const std::string& id, const std::string& symbol,
                      Side side, Quantity qty, Price price);
    std::string formatTime(Timestamp ts) const;

    TradingStrategy strategy_;
    RiskManager risk_manager_;
    MovingAverage ma_indicator_;      // 长期均线 (20日)
    MovingAverage ma_short_;          // 短期均线 (5日)
    MovingAverage ma_long_;           // 长期均线 (20日)
    RSI rsi_indicator_;
    BollingerBands bb_indicator_;
    std::vector<Price> prices_;
    std::vector<Order> orders_;
    Position position_;
    bool has_position_ = false;
};

