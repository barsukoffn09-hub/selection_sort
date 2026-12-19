#include "selection_sort.h"

#include <stdexcept>
#include <utility>
namespace sorting {
namespace {
void check_array(const int* data, std::size_t size) {
    if (data == nullptr && size > 0) {
        throw std::invalid_argument("Указатель на массив равен nullptr");
    }
}
std::size_t find_min_index(const int* data, std::size_t start, std::size_t size, SortStats& stats) {
    std::size_t min_index = start;
    for (std::size_t j = start + 1; j < size; ++j) {
        ++stats.comparisons;
        if (data[j] < data[min_index]) {
            min_index = j;
        }
    }
    return min_index;
}
void sort_from(int* data, std::size_t start, std::size_t size, std::size_t depth,
               SortStats& stats) {
    ++stats.calls;
    if (depth > stats.max_depth) {
        stats.max_depth = depth;
    }
    if (size - start < 2) {
        return;
    }
    std::size_t min_index = find_min_index(data, start, size, stats);
    if (min_index != start) {
        std::swap(data[start], data[min_index]);
        ++stats.swaps;
    }
    sort_from(data, start + 1, size, depth + 1, stats);
}
}  // namespace
SortStats selection_sort_naive(int* data, std::size_t size) {
    check_array(data, size);
    SortStats stats{0, 0, 0, 0};
    for (std::size_t i = 0; i + 1 < size; ++i) {
        std::size_t min_index = i;
        for (std::size_t j = i + 1; j < size; ++j) {
            ++stats.comparisons;
            if (data[j] < data[min_index]) {
                min_index = j;
            }
        }
        if (min_index != i) {
            std::swap(data[i], data[min_index]);
            ++stats.swaps;
        }
    }
    return stats;
}
SortStats selection_sort_recursive(int* data, std::size_t size) {
    check_array(data, size);
    if (size > kMaxRecursionDepth) {
        throw std::length_error("Слишком большой массив для рекурсивной сортировки");
    }
    SortStats stats{0, 0, 0, 0};
    if (size > 0) {
        sort_from(data, 0, size, 1, stats);
    }
    return stats;
}
bool is_sorted_array(const int* data, std::size_t size) {
    check_array(data, size);
    for (std::size_t i = 0; i + 1 < size; ++i) {
        if (data[i] > data[i + 1]) {
            return false;
        }
    }
    return true;
}
bool arrays_equal(const int* first, const int* second, std::size_t size) {
    check_array(first, size);
    check_array(second, size);
    for (std::size_t i = 0; i < size; ++i) {
        if (first[i] != second[i]) {
            return false;
        }
    }
    return true;
}
}  // namespace sorting
