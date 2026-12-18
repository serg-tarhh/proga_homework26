#include "check.hpp"

TEST(merge, Distinct) {
    int values[] = {1, 8, 2, 5, 3, 11};
    check(biv::merge, values);
}

TEST(merge, SignsAndDuplicates) {
    int values[] = {INT_MAX, -1, 0, -1, INT_MIN, 256, -256, INT_MAX, 0};
    check(biv::merge, values);
}

TEST(merge, SortedAndReversed) {
    int values[] = {5, 4, 3, 2, 1};
    check(biv::merge, values);
    check(biv::merge, values);
}

TEST(merge, SmallAndEqual) {
    biv::merge(nullptr, 0);
    int one[] = {42};
    int equal[] = {7, 7, 7, 7};
    check(biv::merge, one);
    check(biv::merge, equal);
}

TEST(merge, Random) {
    std::mt19937 random(42);
    int values[513];
    for (int& value : values) value = int(random() % 101) - 50;
    check(biv::merge, values);
}
