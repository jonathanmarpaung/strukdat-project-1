#include "menu.h"

#include <iostream>

#if defined(_WIN32) || defined(_WIN64)
#include <windows.h>
#endif

int main(void)
{
#if defined(_WIN32) || defined(_WIN64)
    SetConsoleOutputCP(CP_UTF8);
#endif

    MenuList menu_list;

    createMenu(menu_list);

    addMenuLast(menu_list, createMenuElement(1, "User"));
    addMenuLast(menu_list, createMenuElement(2, "Song"));
    
    std::cout << getMenuResult(menu_list) << std::endl;

    return 0;
}
