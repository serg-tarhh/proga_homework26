#include "check.hpp"

TEST(odd_even, Distinct) {
    int values[] = {1, 8, 2, 5, 3, 11};
    check(biv::odd_even, values);
}

TEST(odd_even, SignsAndDuplicates) {
    int values[] = {INT_MAX, -1, 0, -1, INT_MIN, 256, -256, INT_MAX, 0};
    check(biv::odd_even, values);
}

TEST(odd_even, SortedAndReversed) {
    int values[] = {5, 4, 3, 2, 1};
    check(biv::odd_even, values);
    check(biv::odd_even, values);
}

TEST(odd_even, SmallAndEqual) {
    biv::odd_even(nullptr, 0);
    int one[] = {42};
    int equal[] = {7, 7, 7, 7};
    check(biv::odd_even, one);
    check(biv::odd_even, equal);
}

TEST(odd_even, Random) {
    std::mt19937 random(42);
    int values[513];
    for (int& value : values) value = int(random() % 101) - 50;
    check(biv::odd_even, values);
}
