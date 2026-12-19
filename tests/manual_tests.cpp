#include <algorithm>
#include <climits>
#include <iostream>
#include <stdexcept>
#include <vector>

#include "benchmark.h"
#include "selection_sort.h"
namespace {
inline constexpr int kRandomTestCount = 200;
inline constexpr std::size_t kTypicalSize = 20;
int failed_count = 0;
void check(bool condition, const char* name) {
    std::cout << (condition ? "[  OK  ] " : "[ FAIL ] ") << name << '\n';
    if (!condition) {
        ++failed_count;
    }
}
bool both_sort_like_std(std::vector<int> data) {
    std::vector<int> naive = data;
    std::vector<int> recursive = data;
    std::sort(data.begin(), data.end());
    sorting::selection_sort_naive(naive.data(), naive.size());
    sorting::selection_sort_recursive(recursive.data(), recursive.size());
    return naive == data && recursive == data;
}
void test_typical() {
    check(both_sort_like_std(sorting::make_random_array(kTypicalSize, 1)),
          "Typical: random array of 20 elements");
    check(both_sort_like_std({5, 3, 8, 1, 9, 2}), "Typical: 5 3 8 1 9 2 -> 1 2 3 5 8 9");
}
void test_empty_and_nullptr() {
    sorting::SortStats naive = sorting::selection_sort_naive(nullptr, 0);
    sorting::SortStats recursive = sorting::selection_sort_recursive(nullptr, 0);
    check(naive.comparisons == 0 && recursive.comparisons == 0 && recursive.calls == 0,
          "Edge: empty array (nullptr, size 0)");
    bool naive_thrown = false;
    bool recursive_thrown = false;
    try {
        sorting::selection_sort_naive(nullptr, 5);
    } catch (const std::invalid_argument&) {
        naive_thrown = true;
    }
    try {
        sorting::selection_sort_recursive(nullptr, 5);
    } catch (const std::invalid_argument&) {
        recursive_thrown = true;
    }
    check(naive_thrown && recursive_thrown, "Error: nullptr with size 5 -> invalid_argument");
}
void test_one_element() {
    std::vector<int> data = {42};
    sorting::SortStats stats = sorting::selection_sort_recursive(data.data(), data.size());
    check(data[0] == 42 && stats.comparisons == 0 && stats.max_depth == 1, "Edge: one element");
}
void test_sorted_and_reversed() {
    std::vector<int> sorted = {1, 2, 3, 4, 5, 6};
    sorting::SortStats stats = sorting::selection_sort_naive(sorted.data(), sorted.size());
    check(stats.swaps == 0 && sorting::is_sorted_array(sorted.data(), sorted.size()),
          "Edge: already sorted array, 0 swaps");
    check(both_sort_like_std({6, 5, 4, 3, 2, 1}), "Edge: reversed array");
}
void test_duplicates_and_limits() {
    check(both_sort_like_std({3, -1, 3, 0, -1, 3, 0}), "Edge: duplicates and negative numbers");
    check(both_sort_like_std({INT_MAX, 0, INT_MIN, INT_MAX, -1, INT_MIN}),
          "Edge: INT_MIN and INT_MAX");
}
void test_counters() {
    std::vector<int> data = sorting::make_random_array(100, 7);
    std::vector<int> copy = data;
    sorting::SortStats naive = sorting::selection_sort_naive(data.data(), data.size());
    sorting::SortStats recursive = sorting::selection_sort_recursive(copy.data(), copy.size());
    check(naive.comparisons == 100 * 99 / 2 && recursive.comparisons == naive.comparisons,
          "Counters: n(n-1)/2 comparisons for n = 100");
    check(recursive.calls == 100 && recursive.max_depth == 100,
          "Counters: 100 calls and depth 100 for n = 100");
}
void test_too_large_for_recursion() {
    std::vector<int> data(sorting::kMaxRecursionDepth + 1, 0);
    bool thrown = false;
    try {
        sorting::selection_sort_recursive(data.data(), data.size());
    } catch (const std::length_error&) {
        thrown = true;
    }
    check(thrown, "Error: size > kMaxRecursionDepth -> length_error");
}
void test_many_random() {
    bool all_ok = true;
    for (int seed = 0; seed < kRandomTestCount; ++seed) {
        std::size_t size = static_cast<std::size_t>(seed);
        if (!both_sort_like_std(sorting::make_random_array(size, static_cast<unsigned>(seed)))) {
            all_ok = false;
        }
    }
    check(all_ok, "Random: 200 arrays of size 0..199 match std::sort");
}
}  // namespace
int main() {
    test_typical();
    test_empty_and_nullptr();
    test_one_element();
    test_sorted_and_reversed();
    test_duplicates_and_limits();
    test_counters();
    test_too_large_for_recursion();
    test_many_random();
    std::cout << (failed_count == 0 ? "All tests passed\n" : "Some tests FAILED\n");
    return failed_count == 0 ? 0 : 1;
}
