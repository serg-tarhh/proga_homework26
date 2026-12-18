#include "check.hpp"

TEST(quick, Distinct) {
    int values[] = {1, 8, 2, 5, 3, 11};
    check(biv::quick, values);
}

TEST(quick, SignsAndDuplicates) {
    int values[] = {INT_MAX, -1, 0, -1, INT_MIN, 256, -256, INT_MAX, 0};
    check(biv::quick, values);
}

TEST(quick, SortedAndReversed) {
    int values[] = {5, 4, 3, 2, 1};
    check(biv::quick, values);
    check(biv::quick, values);
}

TEST(quick, SmallAndEqual) {
    biv::quick(nullptr, 0);
    int one[] = {42};
    int equal[] = {7, 7, 7, 7};
    check(biv::quick, one);
    check(biv::quick, equal);
}

TEST(quick, Random) {
    std::mt19937 random(42);
    int values[513];
    for (int& value : values) value = int(random() % 101) - 50;
    check(biv::quick, values);
}
