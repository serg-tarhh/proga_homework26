#include "check.hpp"

TEST(insertion, Distinct) {
    int values[] = {1, 8, 2, 5, 3, 11};
    check(biv::insertion, values);
}

TEST(insertion, SignsAndDuplicates) {
    int values[] = {INT_MAX, -1, 0, -1, INT_MIN, 256, -256, INT_MAX, 0};
    check(biv::insertion, values);
}

TEST(insertion, SortedAndReversed) {
    int values[] = {5, 4, 3, 2, 1};
    check(biv::insertion, values);
    check(biv::insertion, values);
}

TEST(insertion, SmallAndEqual) {
    biv::insertion(nullptr, 0);
    int one[] = {42};
    int equal[] = {7, 7, 7, 7};
    check(biv::insertion, one);
    check(biv::insertion, equal);
}

TEST(insertion, Random) {
    std::mt19937 random(42);
    int values[513];
    for (int& value : values) value = int(random() % 101) - 50;
    check(biv::insertion, values);
}
