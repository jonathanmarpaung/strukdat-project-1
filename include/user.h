#ifndef USER_H
#define USER_H

#include "song.h"

#include <string>

typedef struct UserElement *UserAddress;

struct UserInfotype
{
    std::string username;
    std::string name;
};

struct UserElement
{
    UserInfotype info;
    SongAddress playlist;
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

#endif // USER_H
