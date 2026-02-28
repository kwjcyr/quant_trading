#pragma once

#include "data/candlestick.h"
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <stdexcept>

// ============================================================================
// CSV 数据加载器
// ============================================================================

class CSVLoader {
public:
    // 从 CSV 文件加载 K 线数据
    // CSV 格式: Date,Open,High,Low,Close,Volume
    // 例如: 2024-01-01,100.0,105.0,99.0,104.0,1000000
    static std::vector<Candlestick> loadCandles(const std::string& filename) {
        std::vector<Candlestick> candles;
        std::ifstream file(filename);

        if (!file.is_open()) {
            throw std::runtime_error("无法打开文件: " + filename);
        }

        std::string line;
        bool firstLine = true;

        while (std::getline(file, line)) {
            // 跳过标题行
            if (firstLine) {
                firstLine = false;
                if (line.find("Date") != std::string::npos ||
                    line.find("Date") != std::string::npos) {
                    continue;
                }
            }

            std::stringstream ss(line);
            std::string dateStr, openStr, highStr, lowStr, closeStr, volumeStr;

            if (!std::getline(ss, dateStr, ',')) continue;
            if (!std::getline(ss, openStr, ',')) continue;
            if (!std::getline(ss, highStr, ',')) continue;
            if (!std::getline(ss, lowStr, ',')) continue;
            if (!std::getline(ss, closeStr, ',')) continue;
            if (!std::getline(ss, volumeStr, ',')) continue;

            try {
                Candlestick candle;
                candle.time = parseDate(dateStr);
                candle.open = std::stod(openStr);
                candle.high = std::stod(highStr);
                candle.low = std::stod(lowStr);
                candle.close = std::stod(closeStr);
                candle.volume = std::stoll(volumeStr);

                candles.push_back(candle);
            } catch (const std::exception& e) {
                // 跳过无效行
                continue;
            }
        }

        return candles;
    }

private:
    // 解析日期字符串为 Timestamp
    static Timestamp parseDate(const std::string& dateStr) {
        // 支持多种日期格式
        int year, month, day;

        // 尝试 "YYYY-MM-DD" 格式
        if (dateStr.find('-') != std::string::npos) {
            std::stringstream ss(dateStr);
            char dash;
            ss >> year >> dash >> month >> dash >> day;
        }
        // 尝试 "YYYY/MM/DD" 格式
        else if (dateStr.find('/') != std::string::npos) {
            std::stringstream ss(dateStr);
            char slash;
            ss >> year >> slash >> month >> slash >> day;
        }
        else {
            throw std::runtime_error("不支持的日期格式: " + dateStr);
        }

        // 构建时间点
        std::tm tm = {};
        tm.tm_year = year - 1900;
        tm.tm_mon = month - 1;
        tm.tm_mday = day;
        tm.tm_hour = 9;  // 默认为开盘时间

        std::time_t t = std::mktime(&tm);
        return std::chrono::system_clock::from_time_t(t);
    }
};

