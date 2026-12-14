#include "menu.h"
#include "song.h"
#include "user.h"

#include <iostream>
#include <string>

Menu menu;
UserList user_list;
SongList song_list;

void showUser();
void addUser();
void removeUser();

int main() {
  initializeMenu(menu);
  initializeUserList(user_list);
  initializeSongList(song_list);

  addMenuItem(menu, "Tampilkan users", showUser);
  addMenuItem(menu, "Tambah user", addUser);
  addMenuItem(menu, "Hapus user", removeUser);
  executeMenu(menu);

  destroySongList(song_list);
  destroyUserList(user_list);
  return 0;
}

void showUser() {
  if (isUserListEmpty(user_list)) {
    std::cout << "Belum ada user pada list" << std::endl;
    std::cout << std::endl;
  } else {
    dumpUserList(user_list);
  }
}

void addUser() {
  std::string name, username;

  std::cout << "Form user register" << std::endl;
  std::cout << "Masukkan username         : ";
  std::getline(std::cin, username);

  std::cout << "Masukan nama panjang anda : ";
  std::getline(std::cin, name);

  std::cout << std::endl;
  registerUser(user_list, username, name);
}

void removeUser() {
  std::string username;

  std::cout << "Form deactivate user" << std::endl;
  std::cout << "Masukkan username         : ";
  std::getline(std::cin, username);


  std::cout << std::endl;
  deactivateUser(user_list, username);
}