# C++20 量化交易系统

一个现代化的 C++20 量化交易策略回测系统，展示了 C++20 新特性在量化交易中的应用。

## ✨ 特性

- **C++20 新特性**: Concepts, Ranges, std::format, constexpr, std::span, auto 参数等
- **技术指标**: RSI, 布林带 (Bollinger Bands), 移动平均线 (MA)
- **交易策略**: 均值回归策略 (Mean Reversion)
- **风险管理**: 持仓限制、单笔亏损限制、每日亏损限制
- **数据支持**: 支持 CSV 格式的历史数据回测

## 📋 项目架构

```
quant_trading/
├── common/                 # 公共模块
│   ├── types.h            # 基础类型定义和 C++20 Concepts
│   └── csv_loader.h       # CSV 数据加载器
├── data/                   # 数据结构
│   ├── candlestick.h      # K 线数据结构
│   ├── order.h            # 订单数据结构
│   └── position.h         # 持仓数据结构
├── indicators/             # 技术指标
│   └── indicators.h       # RSI, 布林带，移动平均线
├── strategy/               # 交易策略
│   ├── strategy.h         # 策略接口
│   └── strategy.cpp       # 均值回归策略实现
├── engine/                 # 交易引擎
│   ├── trading_engine.h   # 引擎声明
│   └── trading_engine.cpp # 引擎实现（核心逻辑）
├── risk/                   # 风险管理
│   ├── risk_manager.h     # 风控声明
│   └── risk_manager.cpp   # 风控实现
├── main.cpp                # 主程序入口
├── CMakeLists.txt          # CMake 构建配置
└── .gitignore              # Git 忽略配置
```

## 🏗️ 架构设计

### 数据层 (data/)

```cpp
Candlestick      // K 线数据：时间、开高低收、成交量
    ↓
Order            // 订单数据：ID、标的、方向、数量、价格、状态
    ↓
Position         // 持仓数据：标的、方向、数量、成本价、盈亏
```

### 指标层 (indicators/)

```cpp
MovingAverage    // 移动平均线 (MA5, MA20)
RSI              // 相对强弱指标 (7 周期)
BollingerBands   // 布林带 (20 周期，2 倍标准差)
```

### 策略层 (strategy/)

```
均值回归策略逻辑：

买入条件: 价格 < 布林下轨 AND RSI < 30 (超卖)
卖出条件: 价格 > 布林上轨 AND RSI > 70 (超买)
```

### 风控层 (risk/)

```cpp
- 最大持仓限制：100 手
- 单笔最大亏损：1000 元
- 每日最大亏损：5000 元
```

### 引擎层 (engine/)

```
TradingEngine 核心流程:

接收 K 线 → 更新价格历史 → 计算技术指标
    → 生成交易信号 → 风险检查 → 执行交易 → 更新持仓
```

## 🚀 快速开始

### 编译

```bash
cd quant_trading
mkdir build && cd build
cmake ..
make
```

### 运行

**使用模拟数据**:
```bash
./trading
```

**使用 CSV 数据**:
```bash
./trading data/hk_0700_HK.csv
```

### CSV 数据格式

```csv
Date,Open,High,Low,Close,Volume
2024-01-02,295.0,298.0,292.0,296.0,15000000
2024-01-03,296.0,300.0,294.0,298.0,18000000
```

## 💻 C++20 特性展示

### 1. Concepts (概念)

```cpp
template<typename T>
concept Serializable = requires(T t) {
    { t.serialize() } -> std::convertible_to<std::string>;
};
```

### 2. std::ranges

```cpp
auto valid_prices = prices
    | std::views::filter([](Price p) { return p > 0; })
    | std::views::take(period_);
```

### 3. std::format

```cpp
std::cout << std::format("Price: {:.2f}, RSI: {:.1f}", 100.5, 65.3);
```

### 4. constexpr

```cpp
constexpr bool isBullish() const noexcept {
    return close > open;
}
```

### 5. std::span

```cpp
void calculate(std::span<const Price> prices) const {
    // 零拷贝访问数据
}
```

### 6. auto 参数

```cpp
double calculateAuto(auto&& prices) const {
    // 通用参数类型
}
```

## 📊 策略示例

```cpp
// 交易信号生成
if (candle.close < bb.lower && rsi_value < 30) {
    return Signal::Buy;
}

if (candle.close > bb.upper && rsi_value > 70) {
    return Signal::Sell;
}
```

## 📝 注意事项

1. **仅供学习研究**: 本系统为教学演示项目，不建议直接用于实盘交易
2. **回测 ≠ 实盘**: 历史回测结果不代表未来收益
3. **数据质量**: 回测效果依赖于数据质量，请确保数据准确
4. **风险管理**: 实盘交易请务必设置严格的风控参数

## 🛠️ 技术栈

- **语言**: C++20
- **构建**: CMake 3.20+
- **编译器**: 支持 C++20 的编译器 (GCC 10+, Clang 10+, MSVC 2019+)
- **标准库**: 使用 std::format, std::ranges, std::span 等 C++20 特性

## 📖 学习资源

- [C++20 新特性](https://en.cppreference.com/w/cpp/20)
- [量化交易入门](https://www.investopedia.com/terms/q/quantitativeanalysis.asp)
- [技术指标详解](https://www.investopedia.com/technical-analysis-4689657)

## 📄 License

MIT License

## 🤝 Contributing

欢迎提交 Issue 和 Pull Request！

---

**作者**: kwjcyr
**GitHub**: https://github.com/kwjcyr/quant_trading

