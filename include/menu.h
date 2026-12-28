#ifndef MENU_H
#define MENU_H

#include <string>

typedef struct MenuElement *MenuAddress;

struct MenuInfotype
{
    int id;
    std::string label;
};

struct MenuElement
{
    MenuInfotype info;
    MenuAddress next;
};


struct MenuList
{
    MenuAddress first;
};

void createMenu(MenuList &menu_list);

bool isMenuListEmpty(MenuList menu_list);

MenuAddress createMenuElement(int id, std::string label);

MenuAddress findMenu(MenuList menu_list, int id);

bool isMenuExist(MenuList menu_list, int id);

void addMenuFirst(MenuList &menu_list, MenuAddress menu);

void addMenuLast(MenuList &menu_list, MenuAddress menu);

void addMenuAfter(MenuAddress &prec, MenuAddress menu);

void removeFirstMenu(MenuList &menu_list, MenuAddress &out);

void removeLastMenu(MenuList &menu_list, MenuAddress &out);

void removeMenuAfter(MenuAddress &prec, MenuAddress &out);

int getMenuResult(MenuList menu_list);

#endif // MENU_H
