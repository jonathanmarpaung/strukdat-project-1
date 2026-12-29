#include "menu.h"
#include "user.h"

#include <cstdlib>
#include <iostream>

#ifdef _WIN32
#include <windows.h>
#endif

void clearTerminal()
{
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}

std::string inputText(std::string label)
{
    std::string text;

    std::cout << label;
    std::getline(std::cin >> std::ws, text);

    return text;
}

UserAddress inputUser(UserList user_list)
{
    UserAddress user;

    printUserList(user_list);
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

    printSongBinTree(song_root);
    song = findSong(song_root, inputText("Song ID: "));

    if (song == nullptr)
    {
        std::cout << "Song not found!" << std::endl;
    }

    return song;
}

void printSingleUser(UserAddress user)
{
    if (user != nullptr)
    {
        printf("┌──────────────────────┬────────────────────────────────┐\n");
        printf("│ %-20s │ %-30s │\n", "Username", "Name");
        printf("├──────────────────────┼────────────────────────────────┤\n");
        printf("│ %-20s │ %-30s │\n", 
               user->info.username.c_str(), 
               user->info.name.c_str());
        printf("└──────────────────────┴────────────────────────────────┘\n");
    }
}

void printSingleSong(SongAddress song)
{
    int minutes, seconds;

    if (song != nullptr)
    {
        printf("┌──────────┬──────────────────────────┬──────────────────────┬───────────────────────┐\n");
        printf("│ %-8s │ %-24s │ %-20s │ %-21s │\n", "ID", "Title", "Artist", "Duration");
        printf("├──────────┼──────────────────────────┼──────────────────────┼───────────────────────┤\n");
        
        printf("│ %-8s │ %-24s │ %-20s │ ", 
               song->info.id.c_str(), 
               song->info.title.c_str(), 
               song->info.artist.c_str());
        
        minutes = song->info.duration / 60;
        seconds = song->info.duration % 60;
        
        printf("%-2d minutes %-2d seconds │\n", minutes, seconds);
        printf("└──────────┴──────────────────────────┴──────────────────────┴───────────────────────┘\n");
    }
}

void printSongSaversTable(UserList user_list, SongAddress song)
{
    UserAddress user;
    int total;

    if (song != nullptr)
    {
        total = 0;
        user = user_list.first;

        printf("┌──────────────────────────────────────────────────────────────┐\n");
        printf("│ Song   : %-51s │\n", song->info.title.c_str());
        printf("│ Artist : %-51s │\n", song->info.artist.c_str());
        printf("├──────┬──────────────────────┬────────────────────────────────┤\n");
        printf("│ %-4s │ %-20s │ %-30s │\n", "No.", "Username", "Name");
        printf("├──────┼──────────────────────┼────────────────────────────────┤\n");

        while (user != nullptr)
        {
            if (findPlaylistSong(user->playlist, song->info.id) != nullptr)
            {
                total = total + 1;
                printf("│ %-4d │ %-20s │ %-30s │\n", 
                       total, 
                       user->info.username.c_str(), 
                       user->info.name.c_str());
            }

            user = user->next;
        }

        printf("├──────┴──────────────────────┼────────────────────────────────┤\n");
        printf("│ %-27s │ %-30d │\n", "Total Users", total);
        printf("└─────────────────────────────┴────────────────────────────────┘\n");
    }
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
    UserAddress user = inputUser(user_list);

    if (user != nullptr)
    {
        clearTerminal();
        printSingleUser(user);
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
    UserAddress user = inputUser(user_list);

    if (user != nullptr)
    {
        clearTerminal();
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
        clearTerminal();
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

void removeFromPlaylist(UserList user_list, SongBinTree song_root)
{
    UserAddress user;
    std::string id;

    user = inputUser(user_list);

    if (user != nullptr)
    {
        clearTerminal();
        printPlaylist(user->playlist, song_root);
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
    SongAddress song = inputSong(song_root);

    if (song != nullptr)
    {
        clearTerminal();
        printSingleSong(song);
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
    SongAddress song = inputSong(song_root);

    if (song != nullptr)
    {
        clearTerminal();
        printSongSaversTable(user_list, song);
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

        clearTerminal();

        if (menu_selected == 1) addUser(user_list);
        else if (menu_selected == 2) searchUser(user_list);
        else if (menu_selected == 3) removeUser(user_list);
        else if (menu_selected == 4) printUserList(user_list);
        else if (menu_selected == 5) showPlaylist(user_list, song_root);
        else if (menu_selected == 6) showDuration(user_list, song_root);
        else if (menu_selected == 7) addToPlaylist(user_list, song_root);
        else if (menu_selected == 8) removeFromPlaylist(user_list, song_root);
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

        clearTerminal();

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

    clearTerminal();

    createMenu(menu_list);
    createUserList(user_list);
    createSongBinTree(song_root);

    addMenuLast(menu_list, createMenuElement(1, "User"));
    addMenuLast(menu_list, createMenuElement(2, "Song"));
    addMenuLast(menu_list, createMenuElement(0, "Exit"));

    // sample user
    addUserLast(user_list, createUserElement("jonathanmarp", "Jonathan Gilbert Marpaung"));
    addUserLast(user_list, createUserElement("idhar", "Idhar Krisnayudha"));
    addUserLast(user_list, createUserElement("bhumi", "R Bhumi Niscala Nirwasita"));

    // sample song
    insertSong(song_root, createSongNode("S001", "Eyes", "Bazzi", 162));
    insertSong(song_root, createSongNode("S002", "Cupid", "Fifty Fifty", 175));
    insertSong(song_root, createSongNode("S003", "2001x", "Adrian Khalif", 205));
    insertSong(song_root, createSongNode("S004", "Ghost", "Justin Bieber", 154));

    running = true;

    while (running)
    {
        menu_selected = getMenuResult(menu_list);

        clearTerminal();

        if (menu_selected == 1) runUserMenu(user_list, song_root);
        else if (menu_selected == 2) runSongMenu(song_root, user_list);
        else running = false;
    }

    return 0;
}
