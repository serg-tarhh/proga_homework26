#include "check.hpp"

TEST(bubble_early, Distinct) {
    int values[] = {1, 8, 2, 5, 3, 11};
    check(biv::bubble_early, values);
}

TEST(bubble_early, SignsAndDuplicates) {
    int values[] = {INT_MAX, -1, 0, -1, INT_MIN, 256, -256, INT_MAX, 0};
    check(biv::bubble_early, values);
}

TEST(bubble_early, SortedAndReversed) {
    int values[] = {5, 4, 3, 2, 1};
    check(biv::bubble_early, values);
    check(biv::bubble_early, values);
}

TEST(bubble_early, SmallAndEqual) {
    biv::bubble_early(nullptr, 0);
    int one[] = {42};
    int equal[] = {7, 7, 7, 7};
    check(biv::bubble_early, one);
    check(biv::bubble_early, equal);
}

TEST(bubble_early, Random) {
    std::mt19937 random(42);
    int values[513];
    for (int& value : values) value = int(random() % 101) - 50;
    check(biv::bubble_early, values);
}
