#ifndef MENU_H
#define MENU_H

#include <string>
#include <string_view>

typedef struct MenuItem *MenuAddress;
typedef void (*MenuAction)();

struct MenuInfotype {
    std::string id;
    std::string label;
    MenuAction action;
};

struct MenuItem {
    MenuInfotype info;
    MenuAddress next;
};

struct Menu {
    MenuAddress list;
};

// Membuat daftar menu dalam keadaan kosong.
void CreateMenu(Menu &menu);

// Menghapus seluruh elemen menu.
void DestroyMenu(Menu &menu);

// Memeriksa apakah menu kosong.
bool IsMenuEmpty(const Menu &menu);

// Membuat elemen menu baru.
MenuAddress CreateMenuItem(MenuInfotype info);

// Menghapus elemen menu yang sudah dilepaskan dari daftar.
void DestroyMenuItem(const Menu &menu, MenuAddress &menu_item);

// Mencari elemen menu berdasarkan ID.
MenuAddress SearchMenuItem(const Menu &menu, std::string_view id);

// Memeriksa keberadaan elemen menu berdasarkan ID.
bool IsMenuItemExist(const Menu &menu, std::string_view id);

// Menambahkan elemen ke akhir daftar menu.
void AddMenuItem(Menu &menu, MenuAddress menu_item);

// Menampilkan seluruh elemen menu sesuai urutan.
void DisplayMenu(const Menu &menu);

// Mencari elemen menu berdasarkan ID lalu menjalankan aksinya.
void SelectMenuItem(const Menu &menu, std::string_view id);

#endif // AKHIR MENU_H
