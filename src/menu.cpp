#include "menu.h"

#include <iostream>
#include <string>

void addUserMenu(UserList &users) {
  std::string user_name, name;

  std::cout << "Please Add Username\n";

  std::cout << "Username : ";
  std::cin >> user_name;
  std::cout << "\n";

  std::cout << "Name : ";
  std::cin >> name;
  std::cout << "\n";

  registerUser(users, user_name, name);
}

void addSongMenu(UserList &users) {
  std::string id, title, artist, user_name;
  int duration;

  std::cout << "Please Sign your Username\n";
  std::cin >> user_name;

  if (!doesUserExist(users, user_name)) {
    std::cout << "User not found!\n";
    return;
  }

  std::cout << "Add your Song\n";

  std::cout << "Song ID : ";
  std::cin >> id;
  std::cout << "\n";

  std::cout << "Title : ";
  std::cin >> title;
  std::cout << "\n";

  std::cout << "Artist : ";
  std::cin >> artist;
  std::cout << "\n";

  std::cout << "Time : ";
  std::cin >> duration;
  std::cout << "\n";

  addSongToUserPlaylist(users, user_name, id, title, artist, duration);
}

void addGenreMenu(UserList &users) {
  std::string user_name, id, genre;

  std::cout << "Add your Favorite Genre!\n";

  std::cout << "Username : ";
  std::cin >> user_name;

  UserAddress user = searchUser(users, user_name);

  if (user == nullptr) {
    std::cout << "User not found!\n";
    return;
  }

  std::cout << "Enter your Song ID\n";
  std::cin >> id;

  if (!doesSongExist(user->playlist, id)) {
    std::cout << "This Song doesn't exist!\n";
    return;
  }

  std::cout << "Genre Song : ";
  std::cin >> genre;

  addGenreToSong(user->playlist, id, genre);
}

void addQueueMenu(UserList &users, Queue &music_queue) {
  std::string user_name, id;

  std::cout << "Add your Song to queue\n";

  std::cout << "Username : ";
  std::cin >> user_name;

  UserAddress user = searchUser(users, user_name);

  if (user == nullptr) {
    std::cout << "User not found!\n";
    return;
  }

  std::cout << "Song ID : ";
  std::cin >> id;

  SongAddress song = searchSong(user->playlist, id);

  if (song == nullptr) {
    std::cout << "Song not found!\n";
    return;
  }

  QueueAddress new_queue = createQueueElement(song);
  enqueue(music_queue, new_queue);

  std::cout << "Congratulation!\n";
  std::cout << "Music added to queue!\n";
  std::cout << "Queue size : " << sizeQueue(music_queue) << "\n";
}
