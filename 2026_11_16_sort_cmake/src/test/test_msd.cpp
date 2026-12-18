#include "check.hpp"

TEST(msd, Distinct) {
    int values[] = {1, 8, 2, 5, 3, 11};
    check(biv::msd, values);
}

TEST(msd, SignsAndDuplicates) {
    int values[] = {INT_MAX, -1, 0, -1, INT_MIN, 256, -256, INT_MAX, 0};
    check(biv::msd, values);
}

TEST(msd, SortedAndReversed) {
    int values[] = {5, 4, 3, 2, 1};
    check(biv::msd, values);
    check(biv::msd, values);
}

TEST(msd, SmallAndEqual) {
    biv::msd(nullptr, 0);
    int one[] = {42};
    int equal[] = {7, 7, 7, 7};
    check(biv::msd, one);
    check(biv::msd, equal);
}

TEST(msd, Random) {
    std::mt19937 random(42);
    int values[513];
    for (int& value : values) value = int(random() % 101) - 50;
    check(biv::msd, values);
}
