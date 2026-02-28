#include "engine/trading_engine.h"
#include "common/csv_loader.h"
#include <iostream>
#include <vector>
#include <format>
#include <ranges>
#include <optional>
#include <array>
#include <filesystem>

// ============================================================================
// 主函数
// ============================================================================

// 数据源类型
enum class DataSource {
    Simulated,  // 模拟数据
    CSV          // CSV文件
};

void printUsage(const char* programName) {
    std::cout << "用法: " << programName << " [csv_file]\n";
    std::cout << "  无参数   - 使用模拟数据\n";
    std::cout << "  csv_file - 使用CSV文件路径\n\n";
    std::cout << "示例:\n";
    std::cout << "  " << programName << "                          # 运行模拟数据\n";
    std::cout << "  " << programName << " data/hk_0700_HK.csv       # 运行港股腾讯控股\n";
}

int main(int argc, char* argv[]) {
    DataSource source = DataSource::Simulated;
    std::string csvFile;

    // 解析命令行参数
    if (argc > 1) {
        if (std::string(argv[1]) == "--help" || std::string(argv[1]) == "-h") {
            printUsage(argv[0]);
            return 0;
        }
        csvFile = argv[1];
        source = DataSource::CSV;
    }

    std::cout << std::format("{:=^50}\n", " C++20 Quantitative Trading System ");
    std::cout << "Features: Concepts, Ranges, std::format, constexpr\n\n";

    // 创建交易引擎
    TradingEngine engine;
    engine.initialize();

    std::vector<Candlestick> candles;

    if (source == DataSource::CSV) {
        // 从CSV文件加载数据
        std::cout << std::format("📂 加载数据: {}\n", csvFile);

        try {
            candles = CSVLoader::loadCandles(csvFile);
            std::cout << std::format("✅ 成功加载 {} 条K线数据\n\n", candles.size());
        } catch (const std::exception& e) {
            std::cerr << "❌ 加载失败: " << e.what() << "\n";
            return 1;
        }
    } else {
        // 生成模拟市场数据
        using namespace std::chrono_literals;
        auto base_time = std::chrono::system_clock::now();

        candles = {
            // 模拟历史数据 - 创建有波动的市场
            // 前期：上涨后回调
            {base_time - 100min, 100.0, 103.0, 99.0, 102.0, 1000},
            {base_time - 95min, 102.0, 105.0, 101.0, 104.0, 1100},
            {base_time - 90min, 104.0, 107.0, 103.0, 106.0, 1200},
            {base_time - 85min, 106.0, 109.0, 105.0, 108.0, 1300},
            {base_time - 80min, 108.0, 111.0, 107.0, 110.0, 1400},
            {base_time - 75min, 110.0, 112.0, 108.0, 109.0, 1500},
            {base_time - 70min, 109.0, 111.0, 107.0, 108.0, 1400},
            {base_time - 65min, 108.0, 110.0, 106.0, 107.0, 1300},
            {base_time - 60min, 107.0, 109.0, 105.0, 106.0, 1200},
            {base_time - 55min, 106.0, 108.0, 104.0, 105.0, 1100},
            // 中期：反弹后再下跌
            {base_time - 50min, 105.0, 108.0, 104.0, 107.0, 1200},
            {base_time - 45min, 107.0, 110.0, 106.0, 109.0, 1300},
            {base_time - 40min, 109.0, 112.0, 108.0, 111.0, 1400},
            {base_time - 35min, 111.0, 114.0, 110.0, 113.0, 1500},
            {base_time - 30min, 113.0, 116.0, 112.0, 115.0, 1600},
            {base_time - 25min, 115.0, 117.0, 113.0, 114.0, 1500},
            {base_time - 20min, 114.0, 116.0, 112.0, 113.0, 1400},
            {base_time - 15min, 113.0, 115.0, 111.0, 112.0, 1300},
            {base_time - 10min, 112.0, 114.0, 110.0, 111.0, 1200},
            {base_time - 5min, 111.0, 113.0, 109.0, 110.0, 1100},
            // 近期：价格急跌后反弹
            {base_time + 0min, 100.0, 105.0, 99.0, 104.0, 1000},
            {base_time + 5min, 104.0, 106.0, 103.0, 105.0, 1100},
            {base_time + 10min, 105.0, 108.0, 104.0, 107.0, 1200},
            {base_time + 15min, 107.0, 110.0, 106.0, 109.0, 1300},
            {base_time + 20min, 109.0, 112.0, 108.0, 111.0, 1400},
            {base_time + 25min, 111.0, 112.0, 95.0, 96.0, 5000},
            {base_time + 30min, 96.0, 98.0, 94.0, 95.0, 4500},
            {base_time + 35min, 95.0, 96.0, 92.0, 93.0, 4000},
            {base_time + 40min, 93.0, 95.0, 92.0, 94.0, 3500},
            {base_time + 45min, 94.0, 96.0, 93.0, 95.0, 3000},
        };
    }

    // 处理市场数据
    std::cout << std::format("\n{:-^50}\n", " Processing Market Data ");

    for (const auto& candle : candles) {
        engine.onMarketData(candle);
    }

    // 打印交易总结
    engine.printSummary();

    // 演示 C++20 其他特性
    std::cout << "\n--- C++20 Features Demonstrated ---\n";

    // 1. std::format
    std::string formatted = std::format("Price: {:.2f}, RSI: {:.1f}", 100.5, 65.3);
    std::cout << std::format("1. std::format: {}\n", formatted);

    // 2. constexpr lambda 和 std::array
    constexpr auto square = [](int x) { return x * x; };
    constexpr int result = square(5);
    std::cout << std::format("2. constexpr lambda: square(5) = {}\n", result);

    // 3. std::ranges
    std::vector<int> numbers = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    auto even_sum = numbers
        | std::views::filter([](int n) { return n % 2 == 0; })
        | std::views::transform([](int n) { return n * n; })
        | std::views::common;

    int sum = 0;
    for (auto n : even_sum) sum += n;
    std::cout << std::format("3. std::ranges: Sum of squares of even numbers = {}\n", sum);

    // 4. concepts (已在代码中演示)
    std::cout << "4. concepts: Serializable and Computable concepts used\n";

    // 5. std::span
    std::array<double, 5> prices = {100.0, 101.0, 102.0, 103.0, 104.0};
    std::span<const double> price_span(prices);
    std::cout << std::format("5. std::span: First price = {:.2f}\n", price_span[0]);

    // 6. std::optional
    std::optional<double> maybe_price = 123.45;
    if (maybe_price) {
        std::cout << std::format("6. std::optional: Has value = {:.2f}\n", *maybe_price);
    }

    // 7. auto 参数 (在 MovingAverage::calculateAuto 中演示)
    std::cout << "7. auto parameters: Used in calculateAuto method\n";

    // 8. 三路比较运算符 <=> (std::compare_three_way)
    std::cout << "8. Three-way comparison: a <=> b\n";

    return 0;
}

