#include "check.hpp"

TEST(bubble_sort_classic, Distinct) {
    int values[] = {1, 8, 2, 5, 3, 11};
    check(biv::bubble_sort_classic, values);
}

TEST(bubble_sort_classic, SignsAndDuplicates) {
    int values[] = {INT_MAX, -1, 0, -1, INT_MIN, 256, -256, INT_MAX, 0};
    check(biv::bubble_sort_classic, values);
}

TEST(bubble_sort_classic, SortedAndReversed) {
    int values[] = {5, 4, 3, 2, 1};
    check(biv::bubble_sort_classic, values);
    check(biv::bubble_sort_classic, values);
}

TEST(bubble_sort_classic, SmallAndEqual) {
    biv::bubble_sort_classic(nullptr, 0);
    int one[] = {42};
    int equal[] = {7, 7, 7, 7};
    check(biv::bubble_sort_classic, one);
    check(biv::bubble_sort_classic, equal);
}

TEST(bubble_sort_classic, Random) {
    std::mt19937 random(42);
    int values[513];
    for (int& value : values) value = int(random() % 101) - 50;
    check(biv::bubble_sort_classic, values);
}
