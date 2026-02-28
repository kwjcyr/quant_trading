#pragma once

#include "common/types.h"
#include <string>
#include <format>

// ============================================================================
// 订单数据
// ============================================================================

struct Order {
    std::string id;
    std::string symbol;
    Side side;
    OrderType type;
    Quantity quantity;
    Quantity filled_qty;
    Price price;
    Price stop_price;
    OrderStatus status;
    Timestamp create_time;
    Timestamp update_time;

    bool isFilled() const noexcept { return status == OrderStatus::Filled; }
    bool isPending() const noexcept { return status == OrderStatus::Pending; }

    std::string serialize() const {
        return std::format("{},{},{},{},{},{}",
            id, symbol, static_cast<int>(side),
            static_cast<int>(type), quantity,
            static_cast<int>(status));
    }
};

