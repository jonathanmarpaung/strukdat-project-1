#include "menu.h"
#include "user.h"
#include "song.h"

#include <iostream>

Menu menu;
UserList user_list;
SongList song_list;

void addUser() {
  std::cout << "Menambahkan user" << std::endl;
}

int main() {
  initializeMenu(menu);
  initializeUserList(user_list);
  initializeSongList(song_list);

  addMenuItem(menu, "Menambahkan user", addUser);
  executeMenu(menu);

  destroySongList(song_list);
  destroyUserList(user_list);
  return 0;
}
