#pragma once

#include "common/types.h"
#include "data/order.h"
#include "data/position.h"
#include <string>
#include <format>
#include <cmath>

// ============================================================================
// 风险管理器 - 声明
// ============================================================================

class RiskManager {
public:
    RiskManager();

    // 注意：constexpr 函数必须在头文件中定义
    bool checkOrderRisk(const Order& order, const Position& position) const noexcept {
        // 计算新持仓数量，考虑订单方向
        Quantity new_qty = position.quantity;
        if (order.side == Side::Buy) {
            new_qty += order.quantity;
        } else {
            new_qty -= order.quantity;
        }

        // 检查持仓限制
        if (new_qty > max_position_size_) {
            return false;
        }
        // 检查单笔亏损限制（使用绝对值）
        if (std::abs(order.price * order.quantity) > max_loss_per_trade_) {
            return false;
        }
        return true;
    }

    void updateDailyLoss(double pnl) noexcept {
        current_daily_loss_ += pnl;
    }

    bool isDailyLossLimitHit() const noexcept {
        return std::abs(current_daily_loss_) >= max_daily_loss_;
    }

    void setMaxPositionSize(Quantity size) noexcept {
        max_position_size_ = size;
    }

    void setMaxLossPerTrade(double loss) noexcept {
        max_loss_per_trade_ = loss;
    }

    std::string getStatus() const;

private:
    Quantity max_position_size_;
    double max_loss_per_trade_;
    double max_daily_loss_;
    double current_daily_loss_;
};

