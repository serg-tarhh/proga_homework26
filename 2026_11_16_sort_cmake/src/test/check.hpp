#pragma once
#include "sort.hpp"
#include <gtest/gtest.h>
#include <algorithm>
#include <climits>
#include <random>

template<int N>
void check(void (*sort)(int*, int), int (&values)[N]) {
    int expected[N];
    std::copy_n(values, N, expected);
    std::sort(expected, expected + N);
    sort(values, N);
    for (int i = 0; i < N; ++i)
        ASSERT_EQ(expected[i], values[i]) << "Индекс " << i;
}
