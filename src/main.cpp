#include <exception>
#include <iostream>
#include <vector>

#include "array_io.h"
#include "benchmark.h"
#include "selection_sort.h"
int main() {
    try {
        std::size_t size = sorting::read_size(std::cin, std::cout);
        std::vector<int> source = sorting::read_array(std::cin, std::cout, size);
        std::vector<int> naive = source;
        std::vector<int> recursive = source;
        sorting::SortStats naive_stats = sorting::selection_sort_naive(naive.data(), naive.size());
        sorting::SortStats recursive_stats =
            sorting::selection_sort_recursive(recursive.data(), recursive.size());
        sorting::print_array(std::cout, "Исходный массив", source);
        sorting::print_sort_result(std::cout, "Наивное решение", naive, naive_stats);
        sorting::print_sort_result(std::cout, "Рекурсивное решение", recursive, recursive_stats);
        sorting::print_compare_result(
            std::cout, sorting::arrays_equal(naive.data(), recursive.data(), naive.size()));
        std::vector<sorting::BenchmarkRow> rows = sorting::run_benchmark();
        sorting::print_benchmark(std::cout, rows);
        if (!sorting::save_benchmark_csv(sorting::kResultsFile, rows)) {
            std::cerr << "Не удалось записать файл " << sorting::kResultsFile << '\n';
            return 1;
        }
        std::cout << "Результаты сохранены в файл " << sorting::kResultsFile << '\n';
    } catch (const std::exception& error) {
        std::cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
