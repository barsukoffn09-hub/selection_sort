/**
 * @file array_io.h
 * @brief Ввод массива с клавиатуры и вывод результатов сортировки.
 */
#pragma once
#include <cstddef>
#include <iosfwd>
#include <vector>

#include "selection_sort.h"
namespace sorting {
/// Наибольшее количество элементов, вводимых с клавиатуры.
inline constexpr std::size_t kMaxInputSize = 1000;
/**
 * @brief Ввод количества элементов массива.
 *
 * При вводе букв, отрицательного числа или числа больше kMaxInputSize
 * выводится сообщение и ввод повторяется.
 *
 * @param in Поток ввода.
 * @param out Поток вывода для подсказок.
 * @return std::size_t Количество элементов от 0 до kMaxInputSize.
 *
 * @exception std::runtime_error Если поток ввода закончился.
 */
std::size_t read_size(std::istream& in, std::ostream& out);
/**
 * @brief Ввод элементов массива.
 *
 * Некорректный элемент (буквы, число вне диапазона int) запрашивается повторно.
 *
 * @param in Поток ввода.
 * @param out Поток вывода для подсказок.
 * @param size Количество элементов.
 * @return std::vector<int> Введенный массив.
 *
 * @exception std::runtime_error Если поток ввода закончился.
 */
std::vector<int> read_array(std::istream& in, std::ostream& out, std::size_t size);
/**
 * @brief Вывод массива в одну строку.
 *
 * @param out Поток вывода.
 * @param title Подпись перед массивом.
 * @param data Массив.
 */
void print_array(std::ostream& out, const char* title, const std::vector<int>& data);
/**
 * @brief Вывод отсортированного массива и счетчиков операций.
 *
 * @param out Поток вывода.
 * @param title Название решения.
 * @param data Отсортированный массив.
 * @param stats Счетчики операций.
 */
void print_sort_result(std::ostream& out, const char* title, const std::vector<int>& data,
                       const SortStats& stats);
/**
 * @brief Вывод результата сравнения двух решений.
 *
 * @param out Поток вывода.
 * @param equal true, если результаты совпали.
 */
void print_compare_result(std::ostream& out, bool equal);
}  // namespace sorting
