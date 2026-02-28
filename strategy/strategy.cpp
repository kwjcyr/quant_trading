#include "strategy/strategy.h"

TradingStrategy::TradingStrategy(std::string name) : name_(std::move(name)) {}

Signal TradingStrategy::generateSignal(
    const Candlestick& candle,
    std::span<const Price> prices,
    double rsi_value,
    const BollingerBands::Bands& bb,
    double ma_short,
    double ma_long
) {
    // 使用传入的均线值，避免重复创建指标对象

    // 买入条件：价格突破布林带下轨 + RSI超卖 (均值回归策略核心)
    // 均线金叉作为辅助确认（但不强制要求，因为价格超卖时可能均线还在死叉）
    if (candle.close < bb.lower && rsi_value < 30) {
        return Signal::Buy;
    }

    // 卖出条件：价格突破布林带上轨 + RSI超买
    if (candle.close > bb.upper && rsi_value > 70) {
        return Signal::Sell;
    }

    return Signal::Neutral;
}

const std::string& TradingStrategy::name() const {
    return name_;
}

