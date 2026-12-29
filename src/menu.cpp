#include "menu.h"

#include <stdio.h>

void createMenu(MenuList &menu_list)
{
    menu_list.first = nullptr;
}

bool isMenuListEmpty(MenuList menu_list)
{
    return (menu_list.first == nullptr);
}

MenuAddress createMenuElement(int id, std::string label)
{
    MenuAddress menu = new MenuElement;
    
    menu->info.id = id;
    menu->info.label = label;

    menu->next = nullptr;

    return menu;
}

MenuAddress findMenu(MenuList menu_list, int id)
{
    MenuAddress curr;

    curr = menu_list.first;

    while (curr != nullptr && curr->info.id != id)
    {
        curr = curr->next;
    }

    return curr;
}

bool isMenuExist(MenuList menu_list, int id)
{
    return findMenu(menu_list, id) != nullptr;
}

void addMenuFirst(MenuList &menu_list, MenuAddress menu)
{
    if (isMenuListEmpty(menu_list))
    {
        menu_list.first = menu;
    }
    else
    {
        menu->next = menu_list.first;
        menu_list.first = menu;
    }
}

void addMenuLast(MenuList &menu_list, MenuAddress menu)
{
    MenuAddress curr;

    if (isMenuListEmpty(menu_list))
    {
        menu_list.first = menu;
    }
    else
    {
        curr = menu_list.first;

        while (curr->next != nullptr)
        {
            curr = curr->next;
        }

        curr->next = menu;
    }
}

void addMenuAfter(MenuAddress &prec, MenuAddress menu)
{
    menu->next = prec->next;
    prec->next = menu;
}

void removeFirstMenu(MenuList &menu_list, MenuAddress &out)
{
    out = menu_list.first;
    menu_list.first = menu_list.first->next;
    out->next = nullptr;
}

void removeLastMenu(MenuList &menu_list, MenuAddress &out)
{
    MenuAddress prev, curr;

    prev = nullptr;
    curr = menu_list.first;

    while (curr->next != nullptr)
    {
        prev = curr;
        curr = curr->next;
    }

    out = curr;

    if (prev == nullptr)
    {
        menu_list.first = nullptr;
    }
    else
    {
        prev->next = nullptr;
    }
}

void removeMenuAfter(MenuAddress &prec, MenuAddress &out)
{
    out = prec->next;
    prec->next = prec->next->next;
    out->next = nullptr;
}

void printMenu(MenuList menu_list)
{
    MenuAddress curr;

    curr = menu_list.first;

    printf("┌─────┬────────────────────────────┐\n");
    printf("│ %-3s │ %-26s │\n", "No.", "Menu");
    printf("├─────┼────────────────────────────┤\n");

    while (curr != nullptr)
    {
        printf("│ %-3d │ %-26s │\n", curr->info.id, curr->info.label.c_str());
        curr = curr->next;
    }

    printf("└─────┴────────────────────────────┘\n");
}

int getMenuResult(MenuList menu_list)
{
    int menu_selected;
    int scan_status;
    bool running, invalid;

    running = true;
    invalid = false;

    while (running)
    {
        printMenu(menu_list);

        if (invalid)
        {
            printf("Invalid menu selected!\n");
            invalid = false;
        }

        printf("Please enter menu: ");
        scan_status = scanf("%d", &menu_selected);

        if (scan_status == EOF)
        {
            exit(0);
        }
        else if (scan_status != 1)
        {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
            invalid = true;
        }
        else if (isMenuExist(menu_list, menu_selected))
        {
            running = false;
        }
        else
        {
            invalid = true;
        }

        printf("\n");
    }

    return menu_selected;
}
