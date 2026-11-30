
#include "monotonicity_check.h"

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdint>
#include <cmath>
#include <limits>
#include <iomanip>

// 秒转换为纳秒
bool seconds_to_nanoseconds(
    const std::string& value,
    std::int64_t& timestamp_ns)
{
    try
    {
        std::size_t pos = 0;
        const long double seconds = std::stold(value, &pos);

        // 必须完整解析，不能存在无效尾部字符
        if (pos != value.size() || !std::isfinite(seconds))
        {
            return false;
        }

        const long double ns = seconds * 1000000000.0L;
        const long double rounded_ns = std::round(ns);

        // 检查 int64_t 数值范围
        if (rounded_ns >
                static_cast<long double>(
                    std::numeric_limits<std::int64_t>::max()) ||
            rounded_ns <
                static_cast<long double>(
                    std::numeric_limits<std::int64_t>::min()))
        {
            return false;
        }

        timestamp_ns = static_cast<std::int64_t>(rounded_ns);
        return true;
    }
    catch (const std::exception&)
    {
        return false;
    }
}

// 提取 CSV 第一列
bool extract_timestamp(
    const std::string& line,
    std::int64_t& timestamp_ns)
{
    const std::size_t comma_pos = line.find(',');

    if (comma_pos == std::string::npos)
    {
        return false;
    }

    std::string field = line.substr(0, comma_pos);

    // 去除首尾空白字符
    const auto first = field.find_first_not_of(" \t\r\n");
    if (first == std::string::npos)
    {
        return false;
    }

    const auto last = field.find_last_not_of(" \t\r\n");
    field = field.substr(first, last - first + 1);

    return seconds_to_nanoseconds(field, timestamp_ns);
}

void print_report(
    const std::vector<std::int64_t>& timestamps,
    const MonotonicityResult& result)
{
    const std::size_t total = timestamps.size();

    const std::size_t comparisons =
        total > 0 ? total - 1 : 0;

    const bool strictly_increasing =
        result.duplicate_count == 0 &&
        result.backward_count == 0;

    std::cout << "\n========== A01 IMU Quality Report ==========\n";

    std::cout << "Total samples: " << total << "\n";
    std::cout << "Total comparisons: " << comparisons << "\n";

    if (!timestamps.empty())
    {
        std::cout << std::fixed << std::setprecision(9);

        std::cout << "First timestamp: "
                  << timestamps.front() / 1e9 << " s\n";

        std::cout << "Last timestamp: "
                  << timestamps.back() / 1e9 << " s\n";
    }

    std::cout << "\nNormal: "
              << result.normal_count << "\n";

    std::cout << "Duplicate: "
              << result.duplicate_count << "\n";

    std::cout << "Backward: "
              << result.backward_count << "\n";

    std::cout << "\nDuplicate indices:";

    for (const auto index : result.duplicate_indices)
    {
        std::cout << " " << index;
    }

    std::cout << "\nBackward indices:";

    for (const auto index : result.backward_indices)
    {
        std::cout << " " << index;
    }

    std::cout << "\nStrictly increasing: "
              << (strictly_increasing ? "true" : "false");

    std::cout << "\n============================================\n";
}

int main(int argc, char* argv[])
{
    if (argc != 2)
    {
        std::cerr << "Usage: ./advio_imu_check <csv_path>\n";
        return 1;
    }

    std::ifstream file(argv[1]);

    if (!file.is_open())
    {
        std::cerr << "Failed to open CSV file\n";
        return 1;
    }

    std::vector<std::int64_t> timestamps;

    std::string line;
    std::size_t line_number = 0;
    bool first_nonempty_line = true;

    while (std::getline(file, line))
    {
        ++line_number;

        if (line.empty())
        {
            continue;
        }

        std::int64_t timestamp_ns = 0;

        if (!extract_timestamp(line, timestamp_ns))
        {
            // 允许第一条非空记录是 CSV 表头
            if (first_nonempty_line)
            {
                first_nonempty_line = false;
                std::cout << "[INFO] CSV header detected\n";
                continue;
            }

            std::cerr << "[ERROR] Invalid timestamp at line "
                      << line_number << "\n";

            return 2;
        }

        first_nonempty_line = false;

        // 保留原始数据顺序
        timestamps.push_back(timestamp_ns);
    }

    file.close();

    if (timestamps.empty())
    {
        std::cerr << "No valid timestamp records found\n";
        return 3;
    }

    // 调用已有的 A01 算法
    const auto result = check_monotonicity(timestamps);

    print_report(timestamps, result);

    return 0;
}
