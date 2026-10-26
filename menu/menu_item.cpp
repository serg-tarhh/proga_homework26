#include "menu.hpp"
#include "menu_func.hpp"
#include "menu_item.hpp"

namespace MenuApp {

void run() {
    MenuItem root{"Главное меню", show_menu};

    MenuItem programming{
        "1. Изучать программирование", show_menu, &root
    };

    MenuItem other{
        "3. Другие технологии", show_menu, &programming
    };

    MenuItem football{
        "0. Пойти играть в футбол", go_football, &root
    };

    MenuItem back_main{
        "0. Выйти в главное меню", go_back, &programming
    };

    MenuItem back_previous{
        "0. Выйти в предыдущее меню", go_back, &other
    };

    MenuItem languages{
        "1. Изучать языки программирования",
        show_topic,
        &programming
    };

    MenuItem algorithms{
        "2. Алгоритмы и структуры",
        show_topic,
        &programming
    };

    MenuItem databases{
        "1. Базы данных", show_topic, &other
    };

    MenuItem threads{
        "2. Многопоточное программирование", show_topic, &other
    };

    MenuItem networks{
        "3. Сетевые технологии", show_topic, &other
    };

    const MenuItem* const root_children[] = {
        &football, &programming
    };

    const MenuItem* const programming_children[] = {
        &back_main, &languages, &algorithms, &other
    };

    const MenuItem* const other_children[] = {
        &back_previous, &databases, &threads, &networks
    };

    root.children = root_children;
    root.children_count = 2;

    programming.children = programming_children;
    programming.children_count = 4;

    other.children = other_children;
    other.children_count = 4;

    const MenuItem* current = &root;

    while (current != nullptr) {
        current = current->func(current);
    }
}

}