#include "check.hpp"

TEST(heap, Distinct) {
    int values[] = {1, 8, 2, 5, 3, 11};
    check(biv::heap, values);
}

TEST(heap, SignsAndDuplicates) {
    int values[] = {INT_MAX, -1, 0, -1, INT_MIN, 256, -256, INT_MAX, 0};
    check(biv::heap, values);
}

TEST(heap, SortedAndReversed) {
    int values[] = {5, 4, 3, 2, 1};
    check(biv::heap, values);
    check(biv::heap, values);
}

TEST(heap, SmallAndEqual) {
    biv::heap(nullptr, 0);
    int one[] = {42};
    int equal[] = {7, 7, 7, 7};
    check(biv::heap, one);
    check(biv::heap, equal);
}

TEST(heap, Random) {
    std::mt19937 random(42);
    int values[513];
    for (int& value : values) value = int(random() % 101) - 50;
    check(biv::heap, values);
}
