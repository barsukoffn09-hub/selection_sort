#include "benchmark.h"

#include <chrono>
#include <fstream>
#include <iomanip>
#include <ostream>
#include <random>
namespace sorting {
namespace {
double elapsed_ms(std::chrono::steady_clock::time_point start) {
    std::chrono::duration<double, std::milli> duration = std::chrono::steady_clock::now() - start;
    return duration.count();
}
}  // namespace
std::vector<int> make_random_array(std::size_t size, unsigned seed) {
    std::mt19937 generator(seed);
    std::uniform_int_distribution<int> distribution(kRandomMin, kRandomMax);
    std::vector<int> data(size);
    for (std::size_t i = 0; i < size; ++i) {
        data[i] = distribution(generator);
    }
    return data;
}
BenchmarkRow measure_size(std::size_t size) {
    BenchmarkRow row{size, 0.0, {0, 0, 0, 0}, false, 0.0, {0, 0, 0, 0}, true};
    std::vector<int> naive = make_random_array(size, kRandomSeed);
    std::vector<int> recursive = naive;
    std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
    row.naive_stats = selection_sort_naive(naive.data(), naive.size());
    row.naive_ms = elapsed_ms(start);
    if (size <= kMaxRecursionDepth) {
        start = std::chrono::steady_clock::now();
        row.recursive_stats = selection_sort_recursive(recursive.data(), recursive.size());
        row.recursive_ms = elapsed_ms(start);
        row.recursive_done = true;
        row.equal = arrays_equal(naive.data(), recursive.data(), size);
    }
    return row;
}
std::vector<BenchmarkRow> run_benchmark() {
    std::vector<BenchmarkRow> rows;
    for (std::size_t size : kBenchmarkSizes) {
        rows.push_back(measure_size(size));
    }
    return rows;
}
void print_benchmark(std::ostream& out, const std::vector<BenchmarkRow>& rows) {
    out << "\nЗамеры на случайных массивах (одинаковые данные для обоих решений):\n";
    out << std::setw(7) << "n" << std::setw(12) << "naive_ms" << std::setw(12) << "rec_ms"
        << std::setw(13) << "naive_cmp" << std::setw(13) << "rec_cmp" << std::setw(8) << "swaps"
        << std::setw(8) << "calls" << std::setw(8) << "depth" << std::setw(7) << "equal" << '\n';
    out << std::fixed << std::setprecision(2);
    for (const BenchmarkRow& row : rows) {
        out << std::setw(7) << row.size << std::setw(12) << row.naive_ms;
        if (row.recursive_done) {
            out << std::setw(12) << row.recursive_ms << std::setw(13) << row.naive_stats.comparisons
                << std::setw(13) << row.recursive_stats.comparisons << std::setw(8)
                << row.naive_stats.swaps << std::setw(8) << row.recursive_stats.calls
                << std::setw(8) << row.recursive_stats.max_depth << std::setw(7)
                << (row.equal ? "yes" : "no");
        } else {
            out << std::setw(12) << "-" << std::setw(13) << row.naive_stats.comparisons
                << std::setw(13) << "-" << std::setw(8) << row.naive_stats.swaps << std::setw(8)
                << "-" << std::setw(8) << "-" << std::setw(7) << "-";
        }
        out << '\n';
    }
    out << "Прочерк: n > " << kMaxRecursionDepth
        << ", рекурсивное решение не запускается (стек может переполниться).\n";
}
bool save_benchmark_csv(const char* path, const std::vector<BenchmarkRow>& rows) {
    std::ofstream file(path);
    if (!file) {
        return false;
    }
    file << "n;naive_ms;recursive_ms;naive_comparisons;recursive_comparisons;swaps;calls;depth;"
            "equal\n";
    file << std::fixed << std::setprecision(3);
    for (const BenchmarkRow& row : rows) {
        file << row.size << ';' << row.naive_ms << ';';
        if (row.recursive_done) {
            file << row.recursive_ms;
        }
        file << ';' << row.naive_stats.comparisons << ';' << row.recursive_stats.comparisons << ';'
             << row.naive_stats.swaps << ';' << row.recursive_stats.calls << ';'
             << row.recursive_stats.max_depth << ';' << (row.equal ? 1 : 0) << '\n';
    }
    return true;
}
}  // namespace sorting
