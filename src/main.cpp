#include <iostream>

#include "core.h"

void addUserMenu(UserList& users);

void addSongMenu(UserList& users);

void addGenreMenu(UserList& users);

void addQueueMenu(UserList& users, Queue& musicQueue);

int main() {
  int i = 1; 
  UserList users;
  Queue musicQueue;

  initializeUserList(users);
  initializeQueue(musicQueue);

  while (i != 0) {
    std::cout << "\n----------============ Main Menu ============----------\n";
    std::cout << " [ 1 ] Add User\n";
    std::cout << " [ 2 ] Add Song\n";
    std::cout << " [ 3 ] Add Genre\n";
    std::cout << " [ 4 ] Add Music\n";
    std::cout << " [ 5 ] Exit\n";
    std::cout << "Choose Above\n";
    std::cout << "Enter: ";
    std::cin >> i;

    if (i < 1 || i > 5) {
      std::cout << "INVALID!\n";
      i = 1;
    }else if (i == 1) {
      addUserMenu(users);
    }else if(i == 2) {
      addSongMenu(users);
    }else if(i == 3) {
      addGenreMenu(users);
    }else if(i == 4) {
      addQueueMenu(users, musicQueue);
    }else if(i == 5) {
      i = 0;
    }

  }

}
