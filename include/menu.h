#ifndef MENU_H
#define MENU_H

#include <string>
#include <functional>

typedef struct MenuItem *MenuAddress;

struct MenuInfotype {
    std::string id;
    std::string label;
    std::function<void()> action;
};

struct MenuItem {
    MenuInfotype info;
    MenuAddress next;
};

struct Menu {
    MenuAddress list;
};

/**
 * Initializes an empty menu list.
 * I.S : menu is uninitialized or contains an arbitrary pointer.
 * F.S : menu is empty (menu.list == nullptr).
 */
void CreateMenu(Menu &menu);

/**
 * Removes and deallocates all items in the menu.
 * I.S : menu may be empty or contain one or more items.
 * F.S : All menu items are deallocated and menu is empty (menu.list == nullptr).
 */
void DestroyMenu(Menu &menu);

/**
 * Checks whether the menu contains any items.
 */
bool IsMenuEmpty(const Menu &menu);

/**
 * Allocates and returns a new MenuItem initialized with the given info,
 * with next set to nullptr.
 */
MenuAddress CreateMenuItem(MenuInfotype info);

/**
 * Deallocates a detached MenuItem and resets its pointer to nullptr.
 * I.S : menu_item is a valid detached item (not present in menu) or nullptr.
 * F.S : Memory allocated for menu_item is freed and menu_item is set to nullptr.
 */
void DestroyMenuItem(const Menu &menu, MenuAddress &menu_item);

/**
 * Searches the menu for an item matching the given id and returns its address,
 * or nullptr if not found.
 */
MenuAddress SearchMenuItem(const Menu &menu, std::string_view id);

/**
 * Checks whether a menu item with the given id exists in the menu.
 */
bool IsMenuItemExist(const Menu &menu, std::string_view id);

/**
 * Appends a new menu item to the end of the menu list.
 * I.S : menu is a valid Menu and menu_item is a valid allocated item with a unique id.
 * F.S : menu_item is added to the end of menu.list.
 */
void AddMenuItem(Menu &menu, MenuAddress menu_item);

/**
 * Prints all menu items to standard output in order.
 * I.S : menu is a valid Menu (may be empty).
 * F.S : Each menu item's id and label are displayed on the console.
 */
void DisplayMenu(const Menu &menu);

/**
 * Finds the menu item matching the given id and executes its action callback.
 * I.S : menu is a valid Menu and an item with the given id exists in menu.
 * F.S : The matching menu item's action callback is executed.
 */
void SelectMenuItem(const Menu &menu, std::string_view id);

#endif // MENU_H
