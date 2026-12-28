#include "user.h"

void createUserList(UserList &user_list)
{
    user_list.first = nullptr;
    user_list.last = nullptr;
}

bool isUserListEmpty(UserList user_list)
{
    return (user_list.first == nullptr) && (user_list.last == nullptr);
}

UserAddress createUserElement(std::string username, std::string name)
{
    UserAddress user = new UserElement;
    
    user->info.username = username;
    user->info.name = name;

    user->next = nullptr;
    user->prev = nullptr;

    createSongBinTree(user->playlist);

    return user;
}

UserAddress findUser(UserList user_list, std::string username)
{
    UserAddress curr;

    curr = user_list.first;

    while (curr != nullptr && curr->info.username != username)
    {
        curr = curr->next;
    }

    return curr;
}

bool isUserExist(UserList user_list, std::string username)
{
    return findUser(user_list, username) != nullptr;
}

void addUserFirst(UserList &user_list, UserAddress user)
{
    if (isUserListEmpty(user_list))
    {
        user_list.first = user;
        user_list.last = user;
    }

    else
    {
        user->next = user_list.first;
        user_list.first->prev = user;
        user_list.first = user;
    }
}

void addUserLast(UserList &user_list, UserAddress user)
{
    if (isUserListEmpty(user_list))
    {
        user_list.first = user;
        user_list.last = user;
    }
    else
    {
        user->prev = user_list.last;
        user_list.last->next = user;
        user_list.last = user;
    }
}

void addUserAfter(UserAddress &prec, UserAddress user)
{
    user->prev = prec;
    user->next = prec->next;

    prec->next->prev = user;
    prec->next = user;
}

void removeFirstUser(UserList &user_list, UserAddress &out)
{
    out = user_list.first;
        
    user_list.first = user_list.first->next;
    user_list.first->prev = nullptr;

    out->next = nullptr;

    if (user_list.first == nullptr)
    {
        user_list.last = nullptr;
    }
}

void removeLastUser(UserList &user_list, UserAddress &out)
{
    out = user_list.last;

    user_list.last = user_list.last->prev;
    user_list.last->next = nullptr;

    out->prev = nullptr;

    if (user_list.last == nullptr)
    {
        user_list.first = nullptr;
    }
}

void removeAfterUser(UserAddress &prec, UserAddress &out)
{
    out = prec->next;

    prec->next = prec->next->next;
    prec->next->prev = prec;

    out->next = nullptr;
    out->prev = nullptr;
}

void printUserList(UserList user_list)
{
    UserAddress curr;

    curr = user_list.first;

    printf("┌──────────────────────┬────────────────────────────┐\n");
    printf("│ %-20s │ %-26s │\n", "Username", "Name");
    printf("├──────────────────────┼────────────────────────────┤\n");

    while (curr != nullptr)
    {
        printf("│ %-20s │ %-26s │\n", curr->info.username.c_str(), curr->info.name.c_str());
        curr = curr->next;
    }

    printf("└──────────────────────┴────────────────────────────┘\n");
}