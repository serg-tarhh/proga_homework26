#include "check.hpp"

TEST(binary_insertion, Distinct) {
    int values[] = {1, 8, 2, 5, 3, 11};
    check(biv::binary_insertion, values);
}

TEST(binary_insertion, SignsAndDuplicates) {
    int values[] = {INT_MAX, -1, 0, -1, INT_MIN, 256, -256, INT_MAX, 0};
    check(biv::binary_insertion, values);
}

TEST(binary_insertion, SortedAndReversed) {
    int values[] = {5, 4, 3, 2, 1};
    check(biv::binary_insertion, values);
    check(biv::binary_insertion, values);
}

TEST(binary_insertion, SmallAndEqual) {
    biv::binary_insertion(nullptr, 0);
    int one[] = {42};
    int equal[] = {7, 7, 7, 7};
    check(biv::binary_insertion, one);
    check(biv::binary_insertion, equal);
}

TEST(binary_insertion, Random) {
    std::mt19937 random(42);
    int values[513];
    for (int& value : values) value = int(random() % 101) - 50;
    check(biv::binary_insertion, values);
}
