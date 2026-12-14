
#include <iostream>

#include "menu.h"

int main() {
  int choice = 1;
  UserList users;
  Queue music_queue;
  QueueAddress item;

  initializeUserList(users);
  initializeQueue(music_queue);

  while (choice != 0) {
    std::cout << "\n----------============ Main Menu ============----------\n";
    std::cout << " [ 1 ] Add User\n";
    std::cout << " [ 2 ] Add Song\n";
    std::cout << " [ 3 ] Add Genre\n";
    std::cout << " [ 4 ] Add Song to Queue\n";
    std::cout << " [ 5 ] Show Queue\n";
    std::cout << " [ 6 ] Play Next\n";
    std::cout << " [ 5 ] Exit\n";
    std::cout << "Choose Above\n";
    std::cout << "Enter: ";

    std::cin >> choice;

    if (choice < 1 || choice > 5) {
      std::cout << "INVALID!\n";
      choice = 1;
    } else if (choice == 1) {
      addUserMenu(users);
    } else if (choice == 2) {
      addSongMenu(users);
    } else if (choice == 3) {
      addGenreMenu(users);
     addQueueMenu(users, music_queue);
    } else if (choice == 5) {
      showQueueMenu(music_queue);
    } else if (choice == 6) {
      playNextMenu(music_queue);
    } else if (choice == 7) {
      choice = 0;
    }
  }
   while (!isQueueEmpty(music_queue)) {
    item = dequeue(music_queue);
    delete item;
  }
  destroyUserList(users);
  
  return 0;
}
