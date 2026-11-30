#include <iostream>
#include <vector>
#include <cstdint>
#include <cstddef>

struct MonotonicityResult
{
    std::size_t normal_count = 0;
    std::size_t duplicate_count = 0;
    std::size_t backward_count = 0;

    std::vector<std::size_t> duplicate_indices;
    std::vector<std::size_t> backward_indices;
};

MonotonicityResult check_monotonicity(
    const std::vector<std::int64_t>& timestamps
);

void print_result(const std::vector<std::int64_t>& timestamps,
                  const MonotonicityResult& r);