#include <cassert>
#include "../src/01_monotonicity_check/monotonicity_check.h"

void run_test(
    const std::vector<std::int64_t>& timestamps,
    std::size_t expected_normal,
    const std::vector<std::size_t>& expected_duplicates,
    const std::vector<std::size_t>& expected_backwards)
{
    const auto result = check_monotonicity(timestamps);

    assert(result.normal_count == expected_normal);

    assert(result.duplicate_count ==
           expected_duplicates.size());

    assert(result.backward_count ==
           expected_backwards.size());

    assert(result.duplicate_indices ==
           expected_duplicates);

    assert(result.backward_indices ==
           expected_backwards);

    const std::size_t comparisons =
        timestamps.empty() ? 0 : timestamps.size() - 1;

    assert(result.normal_count +
           result.duplicate_count +
           result.backward_count == comparisons);
}

int main()
{
    // T01 正常递增
    run_test({10, 20, 30, 40}, 3, {}, {});

    // T02 时间戳重复
    run_test({10, 20, 20, 30}, 2, {2}, {});

    // T03 时间戳回退
    run_test({10, 30, 20, 40}, 2, {}, {2});

    // T04 空容器
    run_test({}, 0, {}, {});

    // T05 单元素
    run_test({10}, 0, {}, {});

    // T06 全部重复
    run_test({10, 10, 10}, 0, {1, 2}, {});

    // T07 全部递减
    run_test({40, 30, 20, 10}, 0, {}, {1, 2, 3});

    // T08 混合异常
    run_test({10, 20, 20, 10, 30}, 2, {2}, {3});

    std::cout << "[PASS] All 8 tests passed.\n";

    return 0;
}
