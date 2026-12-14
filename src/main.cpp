#include "menu.h"
#include "song.h"
#include "user.h"

#include <iostream>
#include <string>

Menu menu;
UserList user_list;
SongList song_list;

void addUser();
void showUser();

int main() {
  initializeMenu(menu);
  initializeUserList(user_list);
  initializeSongList(song_list);

  addMenuItem(menu, "Menambahkan user", addUser);
  addMenuItem(menu, "Tampilkan users", showUser);
  executeMenu(menu);

  destroySongList(song_list);
  destroyUserList(user_list);
  return 0;
}

void addUser() {
  std::string name, username;
  bool result, invalid, first;

  // Form
  std::cout << "Form user register" << std::endl;

  invalid = true;
  first = true;

  while (invalid) {
    // Avoid double enter
    if(first) {
      std::cin.get();
      first = false;
    }

    std::cout << "Masukkan username         : ";
    std::getline(std::cin, username);

    std::cout << "Masukan nama panjang anda : ";
    std::getline(std::cin, name);

    std::cout << std::endl;
    registerUser(user_list, result, username, name);
    invalid = !result;
  }
}

void showUser() {
  if (isUserListEmpty(user_list)) {
    std::cout << "Belum ada user pada list" << std::endl;
    std::cout << std::endl;
  } else {
    dumpUserList(user_list);
  }
}