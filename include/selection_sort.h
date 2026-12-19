/**
 * @file selection_sort.h
 * @brief Сортировка выбором: наивное решение и решение уменьшением размера задачи.
 */
#pragma once
#include <cstddef>
namespace sorting {
/// Наибольший размер массива для рекурсивной сортировки (глубина рекурсии равна размеру).
inline constexpr std::size_t kMaxRecursionDepth = 50000;
/**
 * @brief Счетчики ключевых операций сортировки.
 */
struct SortStats {
    long long comparisons;  ///< Число сравнений элементов.
    long long swaps;        ///< Число обменов элементов.
    long long calls;        ///< Число рекурсивных вызовов (0 для наивного решения).
    std::size_t max_depth;  ///< Наибольшая глубина рекурсии (0 для наивного решения).
};
/**
 * @brief Наивная сортировка выбором (метод «грубая сила»).
 *
 * Для каждой позиции i перебором ищется минимальный элемент в части [i, size)
 * и меняется местами с элементом i.
 *
 * @param data Указатель на массив (может быть nullptr, если size == 0).
 * @param size Количество элементов.
 * @return SortStats Число сравнений и обменов.
 *
 * @exception std::invalid_argument Если data == nullptr и size > 0.
 * @note Время выполнения: O(n^2), дополнительная память: O(1).
 */
SortStats selection_sort_naive(int* data, std::size_t size);
/**
 * @brief Рекурсивная сортировка выбором (метод уменьшения размера задачи).
 *
 * Минимальный элемент ставится в начало массива, после чего та же задача
 * решается для массива, меньшего на один элемент.
 *
 * @param data Указатель на массив (может быть nullptr, если size == 0).
 * @param size Количество элементов.
 * @return SortStats Число сравнений, обменов, вызовов и глубина рекурсии.
 *
 * @exception std::invalid_argument Если data == nullptr и size > 0.
 * @exception std::length_error Если size > kMaxRecursionDepth (стек может переполниться).
 * @note Время выполнения: O(n^2), дополнительная память (стек): O(n).
 */
SortStats selection_sort_recursive(int* data, std::size_t size);
/**
 * @brief Проверка, упорядочен ли массив по неубыванию.
 *
 * @param data Указатель на массив.
 * @param size Количество элементов.
 * @return true, если массив упорядочен (пустой массив считается упорядоченным).
 *
 * @exception std::invalid_argument Если data == nullptr и size > 0.
 */
bool is_sorted_array(const int* data, std::size_t size);
/**
 * @brief Поэлементное сравнение двух массивов одинакового размера.
 *
 * @param first Указатель на первый массив.
 * @param second Указатель на второй массив.
 * @param size Количество элементов.
 * @return true, если все элементы совпадают.
 *
 * @exception std::invalid_argument Если один из указателей nullptr и size > 0.
 */
bool arrays_equal(const int* first, const int* second, std::size_t size);
}  // namespace sorting
