#include "engine/trading_engine.h"

TradingEngine::TradingEngine()
    : strategy_("Mean Reversion Strategy")
    , risk_manager_()
    , ma_indicator_(20)
    , ma_short_(5)
    , ma_long_(20)
    , rsi_indicator_(7)  // RSI周期改为7，更敏感
    , bb_indicator_(20, 2.0)
{}

void TradingEngine::initialize() {
    std::cout << std::format("{:=^50}\n", " Trading Engine Initialized ");
    std::cout << std::format("Strategy: {}\n", strategy_.name());
    // 初始化时设置默认空仓
    position_ = {"BTCUSDT", PositionSide::Flat, 0, 0.0, 0.0,
        std::chrono::system_clock::now()};
}

void TradingEngine::onMarketData(const Candlestick& candle) {
    // 更新价格历史
    prices_.push_back(candle.close);

    // 计算技术指标
    if (prices_.size() < 10) return;  // 至少需要10根K线开始计算指标

    std::span<const Price> price_span(prices_.data(), prices_.size());
    double rsi = rsi_indicator_.calculateSpan(price_span);
    auto bb = bb_indicator_.calculate(price_span);

    // 计算短期和长期均线（复用指标对象）
    double ma_s = ma_short_.calculateAuto(price_span);
    double ma_l = ma_long_.calculateAuto(price_span);

    // 生成交易信号
    Signal signal = strategy_.generateSignal(candle, price_span, rsi, bb, ma_s, ma_l);

    // 执行交易逻辑
    if (signal == Signal::Buy && !has_position_) {
        std::cout << std::format("[{}] >>> BUY @ {:.2f} (RSI:{:.1f}, BB-Lower:{:.2f})\n",
            formatTime(candle.time), candle.close, rsi, bb.lower);
        executeBuy(candle.close);
    } else if (signal == Signal::Sell && has_position_) {
        std::cout << std::format("[{}] >>> SELL @ {:.2f} (RSI:{:.1f}, BB-Upper:{:.2f})\n",
            formatTime(candle.time), candle.close, rsi, bb.upper);
        executeSell(candle.close);
    }

    // 更新持仓
    if (position_.quantity > 0) {
        position_.update(candle.close);
        std::cout << std::format(
            "    Position: {} @ {:.2f}, PnL: {:.2f}\n",
            position_.quantity,
            candle.close,
            position_.unrealized_pnl
        );
    }
}

bool TradingEngine::submitOrder(const Order& order) {
    if (!risk_manager_.checkOrderRisk(order, position_)) {
        std::cout << std::format("Order rejected by risk manager: {}\n", order.id);
        return false;
    }

    orders_.push_back(order);
    std::cout << std::format("Order submitted: {} {} {} @ {:.2f}\n",
        order.side == Side::Buy ? "BUY" : "SELL",
        order.symbol,
        order.quantity,
        order.price);
    return true;
}

void TradingEngine::printSummary() const {
    std::cout << std::format("\n{:=^50}\n", " Trading Summary ");
    std::cout << std::format("Total Orders: {}\n", orders_.size());
    if (position_.quantity > 0) {
        std::cout << std::format("Final Position: {} @ {:.2f}\n",
            position_.quantity, position_.avg_price);
        std::cout << std::format("Unrealized PnL: {:.2f}\n",
            position_.unrealized_pnl);
    }
}

void TradingEngine::executeBuy(Price price) {
    Order order = createOrder("ORD001", "BTCUSDT", Side::Buy, 1, price);
    if (submitOrder(order)) {
        position_ = {"BTCUSDT", PositionSide::Long, 1, price, 0.0,
            std::chrono::system_clock::now()};
        has_position_ = true;
    }
}

void TradingEngine::executeSell(Price price) {
    Order order = createOrder("ORD002", "BTCUSDT", Side::Sell, 1, price);
    if (submitOrder(order)) {
        double pnl = position_.side == PositionSide::Long
            ? (price - position_.avg_price) * position_.quantity
            : (position_.avg_price - price) * position_.quantity;

        risk_manager_.updateDailyLoss(pnl);

        position_ = {"BTCUSDT", PositionSide::Flat, 0, 0, 0.0,
            std::chrono::system_clock::now()};
        has_position_ = false;
    }
}

Order TradingEngine::createOrder(const std::string& id, const std::string& symbol,
                                  Side side, Quantity qty, Price price) {
    return Order{
        id, symbol, side, OrderType::Limit, qty, 0, price, 0,
        OrderStatus::Pending,
        std::chrono::system_clock::now(),
        std::chrono::system_clock::now()
    };
}

std::string TradingEngine::formatTime(Timestamp ts) const {
    auto duration = ts.time_since_epoch();
    auto hours = std::chrono::duration_cast<std::chrono::hours>(duration);
    auto minutes = std::chrono::duration_cast<std::chrono::minutes>(duration) % 60;
    return std::format("{:02}:{:02}", hours.count() % 24, minutes.count());
}

