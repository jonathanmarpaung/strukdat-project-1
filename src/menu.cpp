#include "menu.h"
#include "core.h"
#include <string>
#include <iostream>

void addUserMenu(UserList& Users){
  std::string UserName, Name;
  std::cout << "Please Add Username\n";

  std::cout << "Username : ";
  std::cin >> UserName;
  std::cout << "\n";

  std::cout << "Name : ";
  std::cin >> Name;
  std::cout << "\n";

  registerUser(Users, UserName, Name);
}

void addSongMenu(UserList& Users){
  std::string Id, Title, Artist, UserName;
  int Duration;

  std::cout << "Please Sign your Username\n";
  std::cin >> UserName;
  UserAddress User = searchUser(Users, UserName);

  if (!doesUserExist(Users, UserName)) {
    std::cout << "User not found!\n";
      return;
  }

  std::cout << "Add your Song\n";
  std::cout << "Song ID : ";
  std::cin >> Id;
  std::cout << "\n";

  std::cout << "Title : ";
  std::cin >> Title;
  std::cout << "\n";

  std::cout << "Artist : ";
  std::cin >> Artist;
  std::cout << "\n";

  std::cout << "Time : ";
  std::cin >> Duration;
  std::cout << "\n";

  addSongToUserPlaylist(Users, UserName, Id, Title, Artist, Duration);
}

void addGenreMenu(UserList& Users) {
  std::string UserName, Id, Genre;

  std::cout << "Add your Favorite Genre!\n";

  std::cout << "Username : ";
  std::cin >> UserName;

  UserAddress User = searchUser(Users, UserName);
  if (User == nullptr) {
    std::cout << "User not found!\n";
    return;
  }

  std::cout << "Enter your Song ID\n";
  std::cin >> Id;

  if (!doesSongExist(User -> playlist, Id)) {
    std::cout << "This Song doesn't exist!\n";
    return;
  }

  std::cout << "Genre Song : ";
  std::cin >> Genre;

  addGenreToSong(User -> playlist, Id, Genre);
}

void addQueueMenu(UserList& Users, Queue& MusicQueue) {
  std::string UserName, Id;

  std::cout << "Add your Song to queue\n";

  std::cout << "Username : ";
  std::cin >> UserName;
  UserAddress User = searchUser(Users, UserName);

  if (User == nullptr) {
    std::cout << "User not found!\n";
    return;
  }

  std::cout << "Song ID : ";
  std::cin >> Id;

  SongAddress song = searchSong(User -> playlist, Id);
  
  if (song == nullptr) {
    std::cout << "Song not found!\n";
    return;
  }

  QueueAddress newQueue = createQueueElement(song);
  enqueue(MusicQueue, newQueue);

  std::cout << "Congratulation!\n";
  std::cout << "Music added to queue!\n";
  std::cout << "Queue size : " << sizeQueue(MusicQueue) << "\n";
}

