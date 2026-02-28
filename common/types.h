#pragma once

#include <chrono>
#include <string>
#include <concepts>

// ============================================================================
// C++20 Concepts - 概念定义
// ============================================================================

// 可序列化概念
template<typename T>
concept Serializable = requires(T t) {
    { t.serialize() } -> std::convertible_to<std::string>;
};

// 可计算概念
template<typename T>
concept Computable = requires(T t) {
    { t.calculate() } -> std::convertible_to<double>;
};

// ============================================================================
// 基础类型定义
// ============================================================================

using Price = double;
using Quantity = int;
using Timestamp = std::chrono::system_clock::time_point;

// ============================================================================
// 枚举定义
// ============================================================================

// 订单方向
enum class Side { Buy, Sell };

// 订单类型
enum class OrderType { Market, Limit, Stop, StopLimit };

// 订单状态
enum class OrderStatus { Pending, Filled, PartiallyFilled, Cancelled, Rejected };

// 持仓方向
enum class PositionSide { Long, Short, Flat };

// 交易信号
enum class Signal { Buy, Sell, Neutral };

