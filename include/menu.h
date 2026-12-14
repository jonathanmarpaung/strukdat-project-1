#ifndef CORE_INCLUDE_MENU_H_
#define CORE_INCLUDE_MENU_H_

#include <string>
#include <functional>

typedef std::function<void()> MenuCallback;

struct MenuItem {
  std::string label;
  MenuCallback callback;
};

struct Menu {
  bool running;
  std::vector<MenuItem> items;
};

/**
 * Menginisialisasi menu
 * I.S : sebuah menu
 * F.S : elemen running pada menu akan diset menjadi false
 */
void initializeMenu(Menu& menu);

/**
 * Menambahkan item pada menu
 * I.S : menu, label, dan fungsi callback
 * F.S : items pada menu akan bertambah
 */
void addMenuItem(Menu& menu, std::string label, MenuCallback callback);

/**
 * Menjalankan fungsi menu
 * I.S : sebuah menu
 * F.S : menampilkan menu dan memanggil fungsi callback sesuai 
 *       dengan pilihan item
 */
void executeMenu(Menu& menu);

#endif // CORE_INCLUDE_MENU_H_
