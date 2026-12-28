#ifndef USER_H
#define USER_H

#include "song.h"

#include <string>

typedef struct PlaylistElement *PlaylistAddress;

struct PlaylistElement
{
    std::string song_id;
    PlaylistAddress next;
};

struct PlaylistList
{
    PlaylistAddress first;
};

typedef struct UserElement *UserAddress;

struct UserInfotype
{
    std::string username;
    std::string name;
};

struct UserElement
{
    UserInfotype info;
    PlaylistList playlist;
    UserAddress next;
    UserAddress prev;
};

struct UserList
{
    UserAddress first;
    UserAddress last;
};

void createUserList(UserList &user_list);

bool isUserListEmpty(UserList user_list);

UserAddress createUserElement(std::string username, std::string name);

UserAddress findUser(UserList user_list, std::string username);

bool isUserExist(UserList user_list, std::string username);

void addUserFirst(UserList &user_list, UserAddress user);

void addUserLast(UserList &user_list, UserAddress user);

void addUserAfter(UserAddress &prec, UserAddress user);

void removeFirstUser(UserList &user_list, UserAddress &out);

void removeLastUser(UserList &user_list, UserAddress &out);

void removeAfterUser(UserAddress &prec, UserAddress &out);

void printUserList(UserList user_list);

void createPlaylist(PlaylistList &playlist);

PlaylistAddress findPlaylistSong(PlaylistList playlist, std::string song_id);

void addPlaylistSong(PlaylistList &playlist, std::string song_id);

void removePlaylistSong(PlaylistList &playlist, std::string song_id);

void printPlaylist(PlaylistList playlist, SongBinTree song_root);

int getPlaylistDuration(PlaylistList playlist, SongBinTree song_root);

#endif // USER_H
