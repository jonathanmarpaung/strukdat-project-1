#include "menu.h"

#include <iostream>
#include <stdexcept>

void CreateMenu(Menu &menu) {
    menu.list = nullptr;
}

void DestroyMenu(Menu &menu) {
    MenuAddress temp_item = nullptr;
    while (!IsMenuEmpty(menu)) {
        temp_item = menu.list;
        menu.list = menu.list->next;
        temp_item->next = nullptr;
        DestroyMenuItem(menu, temp_item);
    }
}

bool IsMenuEmpty(const Menu &menu) {
    return menu.list == nullptr;
}

MenuAddress CreateMenuItem(MenuInfotype info) {
    MenuAddress new_menu = new MenuItem;
    new_menu->info = std::move(info);
    new_menu->next = nullptr;
    return new_menu;
}

void DestroyMenuItem(const Menu &menu, MenuAddress &menu_item) {
    if (menu_item == nullptr) {
        return;

    }
    for (MenuAddress curr = menu.list; curr != nullptr; curr = curr->next) {
        if (curr == menu_item) {
            throw std::runtime_error("[DestroyMenuItem]: Cannot destroy item while still in menu!");
        }
    }

    delete menu_item;
    menu_item = nullptr;
}

MenuAddress SearchMenuItem(const Menu &menu, std::string_view id) {
    MenuAddress menu_iteration = menu.list;
    while (menu_iteration != nullptr && menu_iteration->info.id != id) {
        menu_iteration = menu_iteration->next;
    }
    return menu_iteration;
}

bool IsMenuItemExist(const Menu &menu, std::string_view id) {
    return SearchMenuItem(menu, id) != nullptr;
}

void AddMenuItem(Menu &menu, MenuAddress menu_item) {
    if (menu_item == nullptr) {
        throw std::invalid_argument("[AddMenuItem]: Menu item cannot be nullptr!");
    }

    if (IsMenuItemExist(menu, menu_item->info.id)) {
        throw std::runtime_error("[AddMenuItem]: Menu item with ID '" + menu_item->info.id + "' already exists!");
    }

    if (IsMenuEmpty(menu)) {
        menu.list = menu_item;
    } else {
        MenuAddress curr = menu.list;
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = menu_item;
    }
}

void DisplayMenu(const Menu &menu) {
    if (IsMenuEmpty(menu)) {
        std::cout << "(Menu is empty)\n";
        return;
    }

    MenuAddress curr = menu.list;
    while (curr != nullptr) {
        std::cout << "[" << curr->info.id << "] " << curr->info.label << '\n';
        curr = curr->next;
    }
}

void SelectMenuItem(const Menu &menu, std::string_view id) {
    MenuAddress item = SearchMenuItem(menu, id);
    if (item == nullptr) {
        throw std::runtime_error("[SelectMenuItem]: Invalid menu option '" + std::string(id) + "'!");
    }

    if (item->info.action) {
        item->info.action();
    }
}
