#include "sort.hpp"
#include <algorithm>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <memory>
#include <random>

struct Algorithm {
    const char* name;
    void (*sort)(int*, int);
    double ms[2];
};

int main() {
    Algorithm algorithms[] = {
        {"bubble_sort_classic", biv::bubble_sort_classic, {}},
        {"bubble_early", biv::bubble_early, {}},
        {"bubble_last", biv::bubble_last, {}},
        {"shaker", biv::shaker, {}},
        {"shaker_last", biv::shaker_last, {}},
        {"odd_even", biv::odd_even, {}},
        {"comb", biv::comb, {}},
        {"selection", biv::selection, {}},
        {"insertion", biv::insertion, {}},
        {"binary_insertion", biv::binary_insertion, {}},
        {"shell", biv::shell, {}},
        {"quick", biv::quick, {}},
        {"merge", biv::merge, {}},
        {"heap", biv::heap, {}},
        {"intro", biv::intro, {}},
        {"msd", biv::msd, {}},
        {"lsd", biv::lsd, {}},
    };
    const int sizes[] = {10000, 100000};
    std::mt19937 random(42);
    std::uniform_int_distribution<int> number(-1000000, 1000000);
    for (int k = 0; k < 2; ++k) {
        const int n = sizes[k];
        auto input = std::make_unique<int[]>(n);
        auto expected = std::make_unique<int[]>(n);
        auto copy = std::make_unique<int[]>(n);
        for (int i = 0; i < n; ++i) input[i] = number(random);
        std::copy_n(input.get(), n, expected.get());
        std::sort(expected.get(), expected.get() + n);
        for (auto& algorithm : algorithms) {
            std::copy_n(input.get(), n, copy.get());
            const auto start = std::chrono::steady_clock::now();
            algorithm.sort(copy.get(), n);
            const auto elapsed = std::chrono::steady_clock::now() - start;
            algorithm.ms[k] = std::chrono::duration<double, std::milli>(elapsed).count();
            if (!std::equal(copy.get(), copy.get() + n, expected.get())) {
                std::cerr << "Ошибка сортировки " << algorithm.name << '\n';
                return 1;
            }
            std::cout << n << ' ' << algorithm.name << ' ' << algorithm.ms[k] << std::endl;
        }
    }
    std::ofstream out("Results.md");
    out << "# Время сортировки, мс\n\nОдин запуск на размер. Все алгоритмы получают копии одного массива "
           "для каждого размера (mt19937, seed 42, целые от −1 000 000 до 1 000 000). "
           "Копирование входа и сверка со std::sort в замер не входят.\n\n"
           "| Функция | 10 000 | 100 000 |\n|:---|---:|---:|\n";
    out << std::fixed << std::setprecision(3);
    for (const auto& row : algorithms)
        out << "| " << row.name << " | " << row.ms[0] << " | " << row.ms[1] << " |\n";
    out.close();
    return out.fail() ? 1 : 0;
}
