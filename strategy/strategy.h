#pragma once

#include "common/types.h"
#include "data/candlestick.h"
#include "indicators/indicators.h"
#include <span>
#include <string>

// ============================================================================
// 交易策略 - 声明
// ============================================================================

class TradingStrategy {
public:
    explicit TradingStrategy(std::string name);

    Signal generateSignal(
        const Candlestick& candle,
        std::span<const Price> prices,
        double rsi_value,
        const BollingerBands::Bands& bb,
        double ma_short = 0.0,
        double ma_long = 0.0
    );

    const std::string& name() const;

private:
    std::string name_;
};

