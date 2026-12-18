#include <iostream>
#include <cstdlib>
#include <utility>

void fillArray(int numbers[], int size, int range);
void printArray(const int numbers[], int size);
void reverseArray(int numbers[], int size);

int main()
{
    const int array_size = 20;
    const int random_range = 20;

    int numbers[array_size];

    fillArray(numbers, array_size, random_range);

    printArray(numbers, array_size);
    std::cout << std::endl;

    reverseArray(numbers, array_size);

    printArray(numbers, array_size);

    return 0;
}

void fillArray(int numbers[], int size, int range)
{
    for (int i = 0; i < size; i++)
    {
        numbers[i] = std::rand() % range;
    }
}

void printArray(const int numbers[], int size)
{
    for (int i = 0; i < size; i++)
    {
        std::cout << numbers[i] << ' ';
    }
}


void reverseArray(int numbers[], int size)
{
    for (int i = 0; i < size / 2; i++)
    {
        std::swap(numbers[i], numbers[size - 1 - i]);
    }
}
