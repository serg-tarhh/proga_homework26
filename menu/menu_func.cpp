#include "menu_func.hpp"

#include <iostream>
#include <limits>

namespace MenuApp {

const MenuItem* go_back(const MenuItem* current) {
    return current->parent->parent;
}

const MenuItem* go_football(const MenuItem*) {
    std::cout << "Идём играть в футбол!\n";
    return nullptr;
}

const MenuItem* show_topic(const MenuItem* current) {
    std::cout << "\nОткрыта тема: " << current->title << '\n';
    return current->parent;
}

const MenuItem* show_menu(const MenuItem* current) {
    std::cout << '\n' << current->title << '\n';

    for (int i = 1; i < current->children_count; ++i) {
        std::cout << current->children[i]->title << '\n';
    }
    std::cout << current->children[0]->title << '\n';

    std::cout << "Ваш выбор: ";
    int choice = 0;

    if (!(std::cin >> choice)) {
        if (std::cin.eof()) {
            return nullptr;
        }

        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "Введите целое число.\n";
        return current;
    }

    if (choice < 0 || choice >= current->children_count) {
        std::cout << "Такого пункта нет.\n";
        return current;
    }

    return current->children[choice];
}

}
