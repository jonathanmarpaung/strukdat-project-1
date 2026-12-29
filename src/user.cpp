#include "user.h"

#include <stdio.h>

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

    createPlaylist(user->playlist);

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

    out->next = nullptr;

    if (user_list.first == nullptr)
    {
        user_list.last = nullptr;
    }
    else
    {
        user_list.first->prev = nullptr;
    }
}

void removeLastUser(UserList &user_list, UserAddress &out)
{
    out = user_list.last;

    user_list.last = user_list.last->prev;

    out->prev = nullptr;

    if (user_list.last == nullptr)
    {
        user_list.first = nullptr;
    }
    else
    {
        user_list.last->next = nullptr;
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

void createPlaylist(PlaylistList &playlist)
{
    playlist.first = nullptr;
}

PlaylistAddress findPlaylistSong(PlaylistList playlist, std::string song_id)
{
    PlaylistAddress curr;

    curr = playlist.first;

    while (curr != nullptr && curr->song_id != song_id)
    {
        curr = curr->next;
    }

    return curr;
}

void addPlaylistSong(PlaylistList &playlist, std::string song_id)
{
    PlaylistAddress element, curr;

    element = new PlaylistElement;
    element->song_id = song_id;
    element->next = nullptr;

    if (playlist.first == nullptr)
    {
        playlist.first = element;
    }
    else
    {
        curr = playlist.first;

        while (curr->next != nullptr)
        {
            curr = curr->next;
        }

        curr->next = element;
    }
}

void removePlaylistSong(PlaylistList &playlist, std::string song_id)
{
    PlaylistAddress prev, curr;

    prev = nullptr;
    curr = playlist.first;

    while (curr != nullptr && curr->song_id != song_id)
    {
        prev = curr;
        curr = curr->next;
    }

    if (curr != nullptr)
    {
        if (prev == nullptr)
        {
            playlist.first = curr->next;
        }
        else
        {
            prev->next = curr->next;
        }

        delete curr;
    }
}

void printPlaylist(PlaylistList playlist, SongBinTree song_root)
{
    PlaylistAddress curr;
    SongAddress song;
    int minutes, seconds;

    curr = playlist.first;

    printf("┌──────────┬──────────────────────────┬──────────────────────┬───────────────────────┐\n");
    printf("│ %-8s │ %-24s │ %-20s │ %-21s │\n", "ID", "Title", "Artist", "Duration");
    printf("├──────────┼──────────────────────────┼──────────────────────┼───────────────────────┤\n");

    while (curr != nullptr)
    {
        song = findSong(song_root, curr->song_id);

        if (song != nullptr)
        {
            printf("│ %-8s │ %-24s │ %-20s │ ", 
                   song->info.id.c_str(), 
                   song->info.title.c_str(), 
                   song->info.artist.c_str());

            minutes = song->info.duration / 60;
            seconds = song->info.duration % 60;

            printf("%-2d minutes %-2d seconds │\n", minutes, seconds);
        }

        curr = curr->next;
    }

    printf("└──────────┴──────────────────────────┴──────────────────────┴───────────────────────┘\n");
}

int getPlaylistDuration(PlaylistList playlist, SongBinTree song_root)
{
    PlaylistAddress curr;
    SongAddress song;
    int total;

    total = 0;
    curr = playlist.first;

    while (curr != nullptr)
    {
        song = findSong(song_root, curr->song_id);

        if (song != nullptr)
        {
            total = total + song->info.duration;
        }

        curr = curr->next;
    }

    return total;
}
