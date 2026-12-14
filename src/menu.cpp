#include "menu.h"

#include <iostream>
#include <utility>

void initializeMenu(Menu &menu) { 
  menu.running = false; 
}

void addMenuItem(Menu &menu, std::string label, MenuCallback callback) {
  menu.items.push_back(
      {.label = std::move(label), .callback = std::move(callback)});
}

void executeMenu(Menu &menu) {
  int input_menu, menu_size, i;

  menu.running = true;
  menu_size = static_cast<int>(menu.items.size());

  while (menu.running) {
    // menu section
    for (i = 1; i <= (menu_size + 1); i++) {
      if (i == (menu_size + 1))
        std::cout << i << ". Exit" << std::endl;
      else
        std::cout << i << ". " << menu.items[i - 1].label << std::endl;
    }

    // input section
    std::cout << "Pilih menu: ";
    std::cin >> input_menu;

    // execution section
    if (input_menu >= 1 && input_menu <= (menu_size + 1)) {
      // give space to process
      std::cout << std::endl;

      if (input_menu == (menu_size + 1))
        menu.running = false;
      else
        menu.items[input_menu - 1].callback();
    } else {
      std::cerr << "Inputan tidak valid!" << std::endl;
    }
  }
}