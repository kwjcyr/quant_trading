#pragma once

#include "common/types.h"
#include <string>
#include <format>

// ============================================================================
// 持仓数据
// ============================================================================

struct Position {
    std::string symbol;
    PositionSide side;
    Quantity quantity;
    Price avg_price;
    Price unrealized_pnl;
    Timestamp update_time;

    void update(Price current_price) {
        if (side == PositionSide::Long) {
            unrealized_pnl = (current_price - avg_price) * quantity;
        } else if (side == PositionSide::Short) {
            unrealized_pnl = (avg_price - current_price) * quantity;
        }
    }

    std::string serialize() const {
        return std::format("{},{},{},{},{}",
            symbol, static_cast<int>(side), quantity, avg_price, unrealized_pnl);
    }
};

