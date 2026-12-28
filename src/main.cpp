#include "menu.h"

#include <iostream>

int main(void)
{
    MenuList menu_list;

    createMenu(menu_list);

    addMenuLast(menu_list, createMenuElement(1, "User"));
    addMenuLast(menu_list, createMenuElement(2, "Song"));
    
    std::cout << getMenuResult(menu_list) << std::endl;

    return 0;
}
