#include "check.hpp"

TEST(comb, Distinct) {
    int values[] = {1, 8, 2, 5, 3, 11};
    check(biv::comb, values);
}

TEST(comb, SignsAndDuplicates) {
    int values[] = {INT_MAX, -1, 0, -1, INT_MIN, 256, -256, INT_MAX, 0};
    check(biv::comb, values);
}

TEST(comb, SortedAndReversed) {
    int values[] = {5, 4, 3, 2, 1};
    check(biv::comb, values);
    check(biv::comb, values);
}

TEST(comb, SmallAndEqual) {
    biv::comb(nullptr, 0);
    int one[] = {42};
    int equal[] = {7, 7, 7, 7};
    check(biv::comb, one);
    check(biv::comb, equal);
}

TEST(comb, Random) {
    std::mt19937 random(42);
    int values[513];
    for (int& value : values) value = int(random() % 101) - 50;
    check(biv::comb, values);
}
