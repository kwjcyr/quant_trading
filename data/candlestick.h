#pragma once

#include "common/types.h"
#include <string>
#include <format>
#include <cmath>

// ============================================================================
// K线数据
// ============================================================================

struct Candlestick {
    Timestamp time;
    Price open;
    Price high;
    Price low;
    Price close;
    Quantity volume;

    // C++20 constexpr 函数
    constexpr bool isBullish() const noexcept {
        return close > open;
    }

    constexpr Price body() const noexcept {
        return std::abs(close - open);
    }

    constexpr Price range() const noexcept {
        return high - low;
    }

    std::string serialize() const {
        return std::format("{},{},{},{},{},{}",
            std::chrono::duration_cast<std::chrono::seconds>(time.time_since_epoch()).count(),
            open, high, low, close, volume);
    }
};

