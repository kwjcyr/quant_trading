#pragma once

#include "common/types.h"
#include <vector>
#include <span>
#include <ranges>
#include <algorithm>
#include <numeric>
#include <cmath>

// ============================================================================
// 技术指标
// ============================================================================

// 移动平均线指标
class MovingAverage {
public:
    explicit MovingAverage(int period) : period_(period) {}

    // 使用 C++20 requires 子句
    template<std::ranges::input_range Range>
        requires std::ranges::view<Range> || std::ranges::sized_range<Range>
    double calculate(const Range& prices) const {
        auto valid_prices = prices
            | std::views::filter([](Price p) { return p > 0; })
            | std::views::take(period_);

        auto vec = std::vector<Price>(valid_prices.begin(), valid_prices.end());
        if (vec.empty()) return 0.0;

        return std::accumulate(vec.begin(), vec.end(), 0.0) / vec.size();
    }

    // C++20 auto 参数
    double calculateAuto(auto&& prices) const {
        std::vector<Price> vec;
        for (auto&& p : prices) {
            if (p > 0) vec.push_back(p);
            if (static_cast<int>(vec.size()) >= period_) break;
        }
        if (vec.empty()) return 0.0;
        return std::accumulate(vec.begin(), vec.end(), 0.0) / vec.size();
    }

private:
    int period_;
};

// RSI 指标
class RSI {
public:
    explicit RSI(int period = 14) : period_(period) {}

    // 使用 C++20 concepts
    template<Computable T>
    double calculate(const T& data) const {
        return calculateImpl(data);
    }

    // 使用 span 的重载方法（主要使用的）
    double calculateSpan(std::span<const Price> prices) const {
        if (prices.size() < period_ + 1) return 50.0;

        std::vector<double> gains;
        std::vector<double> losses;

        for (size_t i = 1; i < prices.size(); ++i) {
            double change = prices[i] - prices[i - 1];
            if (change > 0) {
                gains.push_back(change);
                losses.push_back(0);
            } else {
                gains.push_back(0);
                losses.push_back(std::abs(change));
            }
        }

        auto avg_gain = std::accumulate(gains.end() - period_, gains.end(), 0.0) / period_;
        auto avg_loss = std::accumulate(losses.end() - period_, losses.end(), 0.0) / period_;

        if (avg_loss == 0) return 100.0;
        double rs = avg_gain / avg_loss;
        return 100.0 - (100.0 / (1.0 + rs));
    }

private:
    int period_;

    template<Computable T>
    double calculateImpl(const T& data) const {
        // 简化实现
        return 50.0;
    }
};

// 布林带指标
class BollingerBands {
public:
    BollingerBands(int period = 20, double std_dev = 2.0)
        : period_(period), std_dev_(std_dev) {}

    struct Bands {
        double upper;
        double middle;
        double lower;
    };

    Bands calculate(std::span<const Price> prices) const {
        if (prices.size() < period_) {
            return {0, 0, 0};
        }

        // 使用 C++20 std::ranges
        auto recent = prices | std::views::take(period_);
        std::vector<Price> vec(recent.begin(), recent.end());

        double sum = std::accumulate(vec.begin(), vec.end(), 0.0);
        double mean = sum / period_;

        double sq_sum = 0;
        for (const auto& p : vec) {
            sq_sum += (p - mean) * (p - mean);
        }
        double std = std::sqrt(sq_sum / period_);

        return {
            mean + std_dev_ * std,
            mean,
            mean - std_dev_ * std
        };
    }

private:
    int period_;
    double std_dev_;
};

