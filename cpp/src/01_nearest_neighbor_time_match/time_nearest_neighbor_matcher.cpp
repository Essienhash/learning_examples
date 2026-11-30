#include <vector>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <cmath>
#include "time_nearest_neighbor_matcher.h"


inline std::uint64_t absDiff(std::int64_t a, std::int64_t b)
{
    if (a >= b)
        return static_cast<std::uint64_t>(a) - static_cast<std::uint64_t>(b);
    else
        return static_cast<std::uint64_t>(b) - static_cast<std::uint64_t>(a);
}

NearestResult findNearestLinear(const std::vector<std::int64_t>& t,
                                std::int64_t t_camera,
                                std::uint64_t maxDiff)
{
    NearestResult res;

    if (t.empty())
        return res; // found = false

    std::size_t bestIdx = 0;
    std::uint64_t bestDiff = absDiff(t[0], t_camera);

    for (std::size_t i = 1; i < t.size(); ++i)
    {
        std::uint64_t d = absDiff(t[i], t_camera);
        if (d < bestDiff)   // 严格小于：并列时保留较小索引
        {
            bestDiff = d;
            bestIdx = i;
        }
    }

    if (bestDiff <= maxDiff)
    {
        res.found = true;
        res.index = bestIdx;
        res.diff  = static_cast<std::int64_t>(bestDiff);
    }
    return res;
}

