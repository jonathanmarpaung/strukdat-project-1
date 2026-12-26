#ifndef USER_H
#define USER_H

#include "song.h"
#include "player.h"
#include "queue.h"

#include <string>
#include <string_view>

typedef struct UserElement *UserAddress;

struct UserInfotype {
    std::string username;
    std::string fullname;
};

struct UserElement {
    UserInfotype info;
    SongAddress playlist;
    Player player;
    UserAddress next;
    UserAddress prev;
};

struct UserList {
    UserAddress first;
    UserAddress last;
};

// Membuat daftar pengguna dalam keadaan kosong.
void CreateUserList(UserList &list);

// Menghapus seluruh pengguna beserta playlist dan data pemutarnya.
void DestroyUserList(UserList &list);

// Memeriksa apakah daftar pengguna kosong.
bool IsUserListEmpty(UserList list);

// Membuat elemen pengguna baru.
UserAddress CreateUserElement(UserInfotype info);

// Menghapus elemen pengguna yang sudah dilepaskan dari daftar.
void DestroyUserElement(UserList list, UserAddress &user);

// Mencari pengguna berdasarkan username.
UserAddress SearchUser(UserList list, std::string_view username);

// Memeriksa keberadaan pengguna berdasarkan username.
bool IsUserExist(UserList list, std::string_view username);

// Menambahkan pengguna di awal daftar.
void InsertUserFirst(UserList &list, UserAddress user);

// Menambahkan pengguna di akhir daftar.
void InsertUserLast(UserList &list, UserAddress user);

// Menambahkan pengguna tepat setelah elemen target.
void InsertUserAfter(UserList &list, UserAddress &target_user, UserAddress user);

// Mengambil dan melepaskan pengguna pertama dari daftar.
void RemoveUserFirst(UserList &list, UserAddress &removed_user);

// Mengambil dan melepaskan pengguna terakhir dari daftar.
void RemoveUserLast(UserList &list, UserAddress &removed_user);

// Mengambil dan melepaskan pengguna setelah elemen target.
void RemoveUserAfter(UserList &list, UserAddress &target_user, UserAddress &removed_user);

// Menyalin lagu katalog ke playlist pengguna.
void AddUserPlaylist(UserList &list, SongAddress song_root, std::string_view username, std::string_view id);

// Menghapus lagu dari playlist pengguna.
void RemoveUserPlaylist(UserList &list, std::string_view username, std::string_view id);

// Menyalin alamat pengguna ke antrean sesuai urutan daftar.
void LoadUserListToQueue(const UserList &list, Queue &queue);

// Mengambil referensi pemutar milik pengguna.
Player &GetUserPlayer(const UserList &list, std::string_view username);

#endif
