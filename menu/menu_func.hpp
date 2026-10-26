#ifndef MENU_FUNC_HPP
#define MENU_FUNC_HPP

#include "menu_item.hpp"

namespace MenuApp {
    const MenuItem* go_back(const MenuItem* current);
    const MenuItem* go_football(const MenuItem* current);
    const MenuItem* show_menu(const MenuItem* current);
    const MenuItem* show_topic(const MenuItem* current);
}

#endif