#include "check.hpp"

TEST(shaker_last, Distinct) {
    int values[] = {1, 8, 2, 5, 3, 11};
    check(biv::shaker_last, values);
}

TEST(shaker_last, SignsAndDuplicates) {
    int values[] = {INT_MAX, -1, 0, -1, INT_MIN, 256, -256, INT_MAX, 0};
    check(biv::shaker_last, values);
}

TEST(shaker_last, SortedAndReversed) {
    int values[] = {5, 4, 3, 2, 1};
    check(biv::shaker_last, values);
    check(biv::shaker_last, values);
}

TEST(shaker_last, SmallAndEqual) {
    biv::shaker_last(nullptr, 0);
    int one[] = {42};
    int equal[] = {7, 7, 7, 7};
    check(biv::shaker_last, one);
    check(biv::shaker_last, equal);
}

TEST(shaker_last, Random) {
    std::mt19937 random(42);
    int values[513];
    for (int& value : values) value = int(random() % 101) - 50;
    check(biv::shaker_last, values);
}
