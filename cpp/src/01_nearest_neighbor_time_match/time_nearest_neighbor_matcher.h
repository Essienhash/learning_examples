#pragma once

#include <vector>
#include <cstddef>
#include <cstdint>
#include <limits>

struct NearestResult
{
    bool found = false;      // 是否找到有效匹配
    std::size_t index = 0;   // 原始索引 i*
    std::int64_t diff = 0;   // |t_i - t_camera|，仅在 found=true 时有效
};

// 声明时给默认参数，定义时不要再给
NearestResult findNearestLinear(
    const std::vector<std::int64_t>& t,
    std::int64_t t_camera,
    std::uint64_t maxDiff = std::numeric_limits<std::uint64_t>::max());