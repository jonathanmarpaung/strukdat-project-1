#include "menu.h"
#include "exception.h"

#include <iostream>
#include <utility>

void CreateMenu(Menu &menu)
{
    menu.list = nullptr;
}

void DestroyMenu(Menu &menu)
{
    MenuAddress removed_item = nullptr;

    while (!IsMenuEmpty(menu))
    {
        removed_item = menu.list;
        menu.list = menu.list->next;
        removed_item->next = nullptr;
        DestroyMenuItem(menu, removed_item);
    }
}

bool IsMenuEmpty(const Menu &menu)
{
    return menu.list == nullptr;
}

MenuAddress CreateMenuItem(MenuInfotype info)
{
    MenuAddress new_menu = new MenuItem;
    new_menu->info = std::move(info);
    new_menu->next = nullptr;

    return new_menu;
}

void DestroyMenuItem(const Menu &menu, MenuAddress &menu_item)
{
    if (menu_item == nullptr)
    {
        return;
    }

    for (MenuAddress current = menu.list; current != nullptr; current = current->next)
    {
        if (current == menu_item)
        {
            ThrowException("DestroyMenuItem", "Elemen tidak dapat dihapus selama masih berada di menu.");
        }
    }

    delete menu_item;
    menu_item = nullptr;
}

MenuAddress SearchMenuItem(const Menu &menu, std::string_view id)
{
    MenuAddress current = menu.list;

    while (current != nullptr && current->info.id != id)
    {
        current = current->next;
    }

    return current;
}

bool IsMenuItemExist(const Menu &menu, std::string_view id)
{
    return SearchMenuItem(menu, id) != nullptr;
}

void AddMenuItem(Menu &menu, MenuAddress menu_item)
{
    if (menu_item == nullptr)
    {
        ThrowException("AddMenuItem", "Elemen menu tidak boleh kosong.");
    }

    if (IsMenuItemExist(menu, menu_item->info.id))
    {
        ThrowException("AddMenuItem", "ID elemen menu sudah digunakan.");
    }

    if (IsMenuEmpty(menu))
    {
        menu.list = menu_item;
        return;
    }

    MenuAddress current = menu.list;

    while (current->next != nullptr)
    {
        current = current->next;
    }

    current->next = menu_item;
}

void DisplayMenu(const Menu &menu)
{
    if (IsMenuEmpty(menu))
    {
        std::cout << "Menu masih kosong.\n";
        return;
    }

    MenuAddress current = menu.list;

    while (current != nullptr)
    {
        std::cout << '[' << current->info.id << "] "
                  << current->info.label << '\n';
        current = current->next;
    }
}

void SelectMenuItem(const Menu &menu, std::string_view id)
{
    MenuAddress item = SearchMenuItem(menu, id);

    if (item == nullptr)
    {
        ThrowException("SelectMenuItem", "Pilihan menu tidak tersedia.");
    }

    if (item->info.action)
    {
        item->info.action();
    }
}
