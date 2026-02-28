#include "risk/risk_manager.h"

RiskManager::RiskManager()
    : max_position_size_(100)
    , max_loss_per_trade_(1000.0)
    , max_daily_loss_(5000.0)
    , current_daily_loss_(0.0) {}

std::string RiskManager::getStatus() const {
    return std::format(
        "Risk Status: Daily Loss={:.2f}/{:.2f}, Max Position={}",
        current_daily_loss_, max_daily_loss_, max_position_size_
    );
}

