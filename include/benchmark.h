/**
 * @file benchmark.h
 * @brief Замеры времени и числа операций двух решений на массивах растущего размера.
 */
#pragma once
#include <cstddef>
#include <iosfwd>
#include <vector>

#include "selection_sort.h"
namespace sorting {
/// Размеры массивов для замеров (каждый следующий в 2 раза больше).
inline constexpr std::size_t kBenchmarkSizes[] = {1000, 2000, 4000, 8000, 16000, 32000, 64000};
/// Зерно генератора случайных чисел, чтобы входные данные были одинаковыми при каждом запуске.
inline constexpr unsigned kRandomSeed = 2026;
/// Наименьшее значение случайного элемента.
inline constexpr int kRandomMin = -1000000;
/// Наибольшее значение случайного элемента.
inline constexpr int kRandomMax = 1000000;
/// Имя файла с результатами замеров.
inline constexpr const char* kResultsFile = "benchmark.csv";
/**
 * @brief Результат замера для одного размера массива.
 */
struct BenchmarkRow {
    std::size_t size;           ///< Размер массива.
    double naive_ms;            ///< Время наивного решения, мс.
    SortStats naive_stats;      ///< Счетчики наивного решения.
    bool recursive_done;        ///< false, если размер больше kMaxRecursionDepth.
    double recursive_ms;        ///< Время рекурсивного решения, мс.
    SortStats recursive_stats;  ///< Счетчики рекурсивного решения.
    bool equal;                 ///< Совпали ли результаты решений.
};
/**
 * @brief Создание массива случайных чисел.
 *
 * @param size Количество элементов.
 * @param seed Зерно генератора.
 * @return std::vector<int> Массив чисел из диапазона [kRandomMin, kRandomMax].
 */
std::vector<int> make_random_array(std::size_t size, unsigned seed);
/**
 * @brief Замер обоих решений на одном и том же случайном массиве.
 *
 * @param size Размер массива.
 * @return BenchmarkRow Время, счетчики и результат сравнения.
 */
BenchmarkRow measure_size(std::size_t size);
/**
 * @brief Замеры для всех размеров из kBenchmarkSizes.
 *
 * @return std::vector<BenchmarkRow> Строки таблицы результатов.
 */
std::vector<BenchmarkRow> run_benchmark();
/**
 * @brief Вывод таблицы результатов замеров.
 *
 * @param out Поток вывода.
 * @param rows Строки таблицы.
 */
void print_benchmark(std::ostream& out, const std::vector<BenchmarkRow>& rows);
/**
 * @brief Сохранение результатов замеров в CSV-файл.
 *
 * @param path Имя файла.
 * @param rows Строки таблицы.
 * @return true, если файл записан, false, если его не удалось открыть.
 */
bool save_benchmark_csv(const char* path, const std::vector<BenchmarkRow>& rows);
}  // namespace sorting
