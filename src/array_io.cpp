#include "array_io.h"

#include <istream>
#include <limits>
#include <ostream>
#include <stdexcept>
namespace sorting {
namespace {
void skip_bad_input(std::istream& in) {
    in.clear();
    in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}
long long read_number(std::istream& in, std::ostream& out, const char* prompt) {
    long long value = 0;
    while (true) {
        out << prompt;
        if (in >> value) {
            return value;
        }
        if (in.eof()) {
            throw std::runtime_error("Ввод прерван");
        }
        skip_bad_input(in);
        out << "Ошибка: нужно ввести целое число.\n";
    }
}
}  // namespace
std::size_t read_size(std::istream& in, std::ostream& out) {
    while (true) {
        long long value = read_number(in, out, "Введите количество элементов (0-1000): ");
        if (value >= 0 && value <= static_cast<long long>(kMaxInputSize)) {
            return static_cast<std::size_t>(value);
        }
        out << "Ошибка: количество должно быть от 0 до " << kMaxInputSize << ".\n";
    }
}
std::vector<int> read_array(std::istream& in, std::ostream& out, std::size_t size) {
    std::vector<int> data(size);
    for (std::size_t i = 0; i < size; ++i) {
        while (true) {
            long long value = read_number(in, out, "Элемент: ");
            if (value >= std::numeric_limits<int>::min() &&
                value <= std::numeric_limits<int>::max()) {
                data[i] = static_cast<int>(value);
                break;
            }
            out << "Ошибка: число не помещается в int.\n";
        }
    }
    return data;
}
void print_array(std::ostream& out, const char* title, const std::vector<int>& data) {
    out << title << ":";
    if (data.empty()) {
        out << " (пустой массив)";
    }
    for (int value : data) {
        out << ' ' << value;
    }
    out << '\n';
}
void print_sort_result(std::ostream& out, const char* title, const std::vector<int>& data,
                       const SortStats& stats) {
    print_array(out, title, data);
    out << "  сравнений: " << stats.comparisons << ", обменов: " << stats.swaps
        << ", вызовов: " << stats.calls << ", глубина рекурсии: " << stats.max_depth << '\n';
}
void print_compare_result(std::ostream& out, bool equal) {
    if (equal) {
        out << "Результаты двух решений совпадают.\n";
    } else {
        out << "Результаты двух решений НЕ совпадают!\n";
    }
}
}  // namespace sorting
