#include "menu.h"

#include <iostream>
#include <string>

void addUserMenu(UserList &users) {
  std::string username, name;

  std::cout << "\n--- Add User ---\n";

  std::cout << "Username :   ";
  std::cin >> username;

  std::cout << "Name :       ";
  std::cin >> name;

  if (doesUserExist(users, username)) {
    std::cout << "Username sudah digunakan!\n";
  } else {
    registerUser(users, username, name);
    std::cout << "User berhasil ditambahkan.\n";
  }

void addSongMenu(UserList &users) {
  std::string id, title, artist, username;
  int duration;
  userAddress user;

  sstd::cout << "\n--- Add Song ---\n";
  std::cout << "Username : ";
  std::cin >> username;

  user = searchUser(users, username);
  if (user == nullptr) {
    std::cout << "User tidak ditemukan!\n";
  } else {
    std::cout << "Song ID  : ";
    std::cin >> id;
    std::cout << "Title    : ";
    std::cin >> title;
    std::cout << "Artist   : ";
    std::cin >> artist;
    std::cout << "Duration : ";
    std::cin >> duration;

   if (doesSongExist(user->playlist, id)) {
      std::cout << "Song ID sudah digunakan!\n";
    } else {
      addSong(user->playlist, id, title, artist, duration);
      std::cout << "Lagu berhasil ditambahkan ke playlist.\n";
    }
  }
}

void addGenreMenu(UserList &users) {
  std::string username, id, genre;
  UserAddress user;
  SongAddress song;

  std::cout << "\n--- Add Genre ---\n";

  std::cout << "Username : ";
  std::cin >> username;

  user = searchUser(users, username);

  if (user == nullptr) {
    std::cout << "User not found!\n";
  } else {
    std::cout << "Song ID    : ";
    std::cin >> id;

    song = searchSong(user->playlist, id);
  }
 if (song == nullptr) {
      std::cout << "Lagu tidak ditemukan!\n";
    } else {
      std::cout << "Genre name : ";
      std::cin >> genre_name;
      if (doesGenreExist(song->genres, genre_name)) {
        std::cout << "Genre sudah ada pada lagu ini!\n";
      } else {
        addGenre(song->genres, genre_name);
        std::cout << "Genre berhasil ditambahkan.\n";
      }
    }
}

void addQueueMenu(UserList &users, Queue &music_queue) {
  std::string username, id;
  std::string username, id;
  UserAddress user;
  SongAddress song;
  QueueAddress new_queue;

  std::cout << "\n--- Add Song to Queue ---\n";

  std::cout << "Username : ";
  std::cin >> username;

  user = searchUser(users, username);

  if (user == nullptr) {
    std::cout << "User not found!\n";
  }  std::cout << "User tidak ditemukan!\n";
  } else if (isSongListEmpty(user->playlist)) {
    std::cout << "Playlist masih kosong, tambahkan lagu dulu!\n";
  } else {
    std::cout << "\nPlaylist " << username << ":\n";
    dumpSongList(user->playlist);

    std::cout << "Song ID  : ";
    std::cin >> id;

    song = searchSong(user->playlist, id);

    if (song == nullptr) {
      std::cout << "Lagu tidak ditemukan!\n";
    } else {
      new_queue = createQueueElement(song);
      enqueue(music_queue, new_queue);
      std::cout << "Lagu masuk ke queue.\n";
    }
  }
}

void showQueueMenu(Queue &music_queue) {
  QueueAddress current;
  int number;

  std::cout << "\n--- Queue ---\n";

  if (isQueueEmpty(music_queue)) {
    std::cout << "Queue kosong.\n";
  } else {
    number = 1;
    current = frontQueue(music_queue);
    while (current != nullptr) {
      std::cout << number << ". " << current->info.song->info.title << " - "
                << current->info.song->info.artist << std::endl;
      number = number + 1;
      current = current->next;
    }
  }
}

void playNextMenu(Queue &music_queue) {
  QueueAddress item;

  std::cout << "\n--- Play Next ---\n";

  if (isQueueEmpty(music_queue)) {
    std::cout << "Queue kosong, tidak ada lagu untuk diputar.\n";
  } else {
    item = dequeue(music_queue);
    std::cout << "Memutar: " << item->info.song->info.title << " - "
              << item->info.song->info.artist << std::endl;
    delete item;
  }
}
