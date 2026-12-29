#include "menu.h"
#include "user.h"

#include <iostream>

#ifdef _WIN32
#include <windows.h>
#endif

std::string inputText(std::string label)
{
    std::string text;

   std::cout << label;
    std::getline(std::cin, text);

    if (text.empty())
    {
        std::getline(std::cin, text);
    }

    return text;
}

UserAddress inputUser(UserList user_list)
{
    UserAddress user;

    user = findUser(user_list, inputText("Username: "));

    if (user == nullptr)
    {
        std::cout << "User not found!" << std::endl;
    }

    return user;
}

SongAddress inputSong(SongBinTree song_root)
{
    SongAddress song;

    song = findSong(song_root, inputText("Song ID: "));

    if (song == nullptr)
    {
        std::cout << "Song not found!" << std::endl;
    }

    return song;
}

void addUser(UserList &user_list)
{
    std::string username, name;

    username = inputText("Username: ");

    if (isUserExist(user_list, username))
    {
        std::cout << "Username already exists!" << std::endl;
    }
    else
    {
        name = inputText("Name: ");
        addUserLast(user_list, createUserElement(username, name));
        std::cout << "User added!" << std::endl;
    }
}

void searchUser(UserList user_list)
{
    UserAddress user;

    user = inputUser(user_list);

    if (user != nullptr)
    {
        std::cout << "Username: " << user->info.username << std::endl;
        std::cout << "Name: " << user->info.name << std::endl;
    }
}

void removeUser(UserList &user_list)
{
    UserAddress user, prec, out;

    user = inputUser(user_list);

    if (user != nullptr)
    {
        if (user == user_list.first)
        {
            removeFirstUser(user_list, out);
        }
        else if (user == user_list.last)
        {
            removeLastUser(user_list, out);
        }
        else
        {
            prec = user->prev;
            removeAfterUser(prec, out);
        }

        while (out->playlist.first != nullptr)
        {
            removePlaylistSong(out->playlist, out->playlist.first->song_id);
        }

        delete out;
        std::cout << "User removed!" << std::endl;
    }
}

void showPlaylist(UserList user_list, SongBinTree song_root)
{
    UserAddress user;

    user = inputUser(user_list);

    if (user != nullptr)
    {
        printPlaylist(user->playlist, song_root);
    }
}

void showDuration(UserList user_list, SongBinTree song_root)
{
    UserAddress user;
    int total;

    user = inputUser(user_list);

    if (user != nullptr)
    {
        total = getPlaylistDuration(user->playlist, song_root);
        std::cout << "Listening duration: " << total / 60 << " minutes " << total % 60 << " seconds" << std::endl;
    }
}

void addToPlaylist(UserList user_list, SongBinTree song_root)
{
    UserAddress user;
    SongAddress song;

    user = inputUser(user_list);

    if (user != nullptr)
    {
        song = inputSong(song_root);

        if (song != nullptr)
        {
            if (findPlaylistSong(user->playlist, song->info.id) != nullptr)
            {
                std::cout << "Song already in playlist!" << std::endl;
            }
            else
            {
                addPlaylistSong(user->playlist, song->info.id);
                std::cout << "Song added to playlist!" << std::endl;
            }
        }
    }
}

void removeFromPlaylist(UserList user_list)
{
    UserAddress user;
    std::string id;

    user = inputUser(user_list);

    if (user != nullptr)
    {
        id = inputText("Song ID: ");

        if (findPlaylistSong(user->playlist, id) == nullptr)
        {
            std::cout << "Song not in playlist!" << std::endl;
        }
        else
        {
            removePlaylistSong(user->playlist, id);
            std::cout << "Song removed from playlist!" << std::endl;
        }
    }
}

void addSong(SongBinTree &song_root)
{
    std::string id, title, artist;
    int duration;

    id = inputText("Song ID: ");

    if (findSong(song_root, id) != nullptr)
    {
        std::cout << "Song ID already exists!" << std::endl;
    }
    else
    {
        title = inputText("Title: ");
        artist = inputText("Artist: ");
        std::cout << "Duration (seconds): ";
        std::cin >> duration;
        insertSong(song_root, createSongNode(id, title, artist, duration));
        std::cout << "Song added!" << std::endl;
    }
}

void searchSong(SongBinTree song_root)
{
    SongAddress song;

    song = inputSong(song_root);

    if (song != nullptr)
    {
        std::cout << "ID: " << song->info.id << std::endl;
        std::cout << "Title: " << song->info.title << std::endl;
        std::cout << "Artist: " << song->info.artist << std::endl;
        std::cout << "Duration: " << song->info.duration << " seconds" << std::endl;
    }
}

void deleteSong(SongBinTree &song_root, UserList user_list)
{
    SongAddress song;
    UserAddress user;
    std::string id;

    song = inputSong(song_root);

    if (song != nullptr)
    {
        id = song->info.id;
        user = user_list.first;

        while (user != nullptr)
        {
            removePlaylistSong(user->playlist, id);
            user = user->next;
        }

        removeSong(song_root, id);
        std::cout << "Song removed!" << std::endl;
    }
}

void showSongSavers(UserList user_list, SongBinTree song_root)
{
    SongAddress song;
    UserAddress user;
    int total;

    song = inputSong(song_root);

    if (song != nullptr)
    {
        total = 0;
        user = user_list.first;

        while (user != nullptr)
        {
            if (findPlaylistSong(user->playlist, song->info.id) != nullptr)
            {
                std::cout << "- " << user->info.username << " (" << user->info.name << ")" << std::endl;
                total = total + 1;
            }

            user = user->next;
        }

        std::cout << "Total users: " << total << std::endl;
    }
}

void runUserMenu(UserList &user_list, SongBinTree song_root)
{
    MenuList menu_list;
    int menu_selected;
    bool running;

    createMenu(menu_list);

    addMenuLast(menu_list, createMenuElement(1, "Add User"));
    addMenuLast(menu_list, createMenuElement(2, "Find User"));
    addMenuLast(menu_list, createMenuElement(3, "Remove User"));
    addMenuLast(menu_list, createMenuElement(4, "Show Users"));
    addMenuLast(menu_list, createMenuElement(5, "Show Playlist"));
    addMenuLast(menu_list, createMenuElement(6, "Listening Duration"));
    addMenuLast(menu_list, createMenuElement(7, "Add Song to Playlist"));
    addMenuLast(menu_list, createMenuElement(8, "Remove from Playlist"));
    addMenuLast(menu_list, createMenuElement(0, "Back"));

    running = true;

    while (running)
    {
        menu_selected = getMenuResult(menu_list);

        if (menu_selected == 1) addUser(user_list);
        else if (menu_selected == 2) searchUser(user_list);
        else if (menu_selected == 3) removeUser(user_list);
        else if (menu_selected == 4) printUserList(user_list);
        else if (menu_selected == 5) showPlaylist(user_list, song_root);
        else if (menu_selected == 6) showDuration(user_list, song_root);
        else if (menu_selected == 7) addToPlaylist(user_list, song_root);
        else if (menu_selected == 8) removeFromPlaylist(user_list);
        else running = false;
    }
}

void runSongMenu(SongBinTree &song_root, UserList user_list)
{
    MenuList menu_list;
    int menu_selected;
    bool running;

    createMenu(menu_list);

    addMenuLast(menu_list, createMenuElement(1, "Add Song"));
    addMenuLast(menu_list, createMenuElement(2, "Find Song"));
    addMenuLast(menu_list, createMenuElement(3, "Remove Song"));
    addMenuLast(menu_list, createMenuElement(4, "Show Songs"));
    addMenuLast(menu_list, createMenuElement(5, "Show Who Saved Song"));
    addMenuLast(menu_list, createMenuElement(0, "Back"));

    running = true;

    while (running)
    {
        menu_selected = getMenuResult(menu_list);

        if (menu_selected == 1) addSong(song_root);
        else if (menu_selected == 2) searchSong(song_root);
        else if (menu_selected == 3) deleteSong(song_root, user_list);
        else if (menu_selected == 4) printSongBinTree(song_root);
        else if (menu_selected == 5) showSongSavers(user_list, song_root);
        else running = false;
    }
}

int main(void)
{
    MenuList menu_list;
    UserList user_list;
    SongBinTree song_root;
    int menu_selected;
    bool running;

#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    createMenu(menu_list);
    createUserList(user_list);
    createSongBinTree(song_root);

    addMenuLast(menu_list, createMenuElement(1, "User"));
    addMenuLast(menu_list, createMenuElement(2, "Song"));
    addMenuLast(menu_list, createMenuElement(0, "Exit"));

    running = true;

    while (running)
    {
        menu_selected = getMenuResult(menu_list);

        if (menu_selected == 1) runUserMenu(user_list, song_root);
        else if (menu_selected == 2) runSongMenu(song_root, user_list);
        else running = false;
    }

    return 0;
}
