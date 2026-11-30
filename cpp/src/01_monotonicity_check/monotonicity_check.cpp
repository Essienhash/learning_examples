
#include "monotonicity_check.h"

MonotonicityResult check_monotonicity(
    const std::vector<std::int64_t>& timestamps)
{
    MonotonicityResult result{};

    // 少于两个样本时，不存在相邻比较
    if (timestamps.size() < 2)
    {
        return result;
    }

    // 从第二个样本开始，逐个比较相邻时间戳
    for (std::size_t i = 1; i < timestamps.size(); ++i)
    {
        const auto& current = timestamps[i];
        const auto& previous = timestamps[i - 1];

        // 正常递增
        if (current > previous)
        {
            ++result.normal_count;
        }
        // 相邻时间戳重复
        else if (current == previous)
        {
            ++result.duplicate_count;
            result.duplicate_indices.push_back(i);
        }
        // 时间戳回退
        else
        {
            ++result.backward_count;
            result.backward_indices.push_back(i);
        }
    }

    return result;
}
