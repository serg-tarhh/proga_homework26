#ifndef MENU_ITEM_HPP
#define MENU_ITEM_HPP

namespace MenuApp {

struct MenuItem {
    const char* title;
    const MenuItem* (*func)(const MenuItem*);
    const MenuItem* parent = nullptr;
    const MenuItem* const* children = nullptr;
    int children_count = 0;
};

}

#endif