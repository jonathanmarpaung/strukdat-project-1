#include "app.h"
#include "user.h"
#include "song.h"
#include "genre.h"
#include "stack.h"
#include "menu.h"

#include <exception>
#include <iostream>
#include <stdexcept>

Menu menu;
UserList user_list;
GenreList genre_list;
SongAddress song_root;

bool running;

void AppInit() {
    CreateMenu(menu);
    CreateUserList(user_list);
    CreateSongTree(song_root);
    CreateGenreList(genre_list);
}

void AppSetup() {
    running = true;

    AddMenuItem(menu, CreateMenuItem({"1", "Insert user", [&]() {
        std::string username, fullname;

        std::cout << "\nForm Insert User" << std::endl;

        std::cout << "Enter username: ";
        std::getline(std::cin >> std::ws, username);

        std::cout << "Enter fullname: ";
        std::getline(std::cin >> std::ws, fullname);

        if (IsUserExist(user_list, username)) {
            throw std::runtime_error("Username '" + username + "' has been used!");
        }

        InsertUserLast(user_list, CreateUserElement({
            .username = std::move(username),
            .fullname = std::move(fullname)
        }));
    }}));

    AddMenuItem(menu, CreateMenuItem({"2", "Show users", [&]() {
        Stack stack;
        CreateStack(stack);
        LoadUserListToStack(user_list, stack);

        std::cout << "\nShowing Users" << std::endl;

        while (!IsStackEmpty(stack)) {
            UserAddress user = static_cast<UserAddress>(TopStack(stack));
            PopStack(stack);

            std::cout << "Username: " << user->info.username << std::endl;
            std::cout << "Fullname: " << user->info.fullname << std::endl;

            if (!IsStackEmpty(stack)) {
                std::cout << std::endl;
            }
        }

        DestroyStack(stack);
    }}));

    AddMenuItem(menu, CreateMenuItem({"3", "exit", [&]() {
        running = false;
    }}));
}

void AppRun() {
    while (running) {
        try {
            DisplayMenu(menu);

            std::string choice;
            std::cout << "Choose menu: ";
            std::getline(std::cin >> std::ws, choice);

            SelectMenuItem(menu, choice);
        } catch (std::exception &e) {
            std::cerr << e.what() << std::endl;
        }

        std::cout << std::endl;
    }
}

void AppQuit() {
    DestroyGenreList(genre_list);
    DestroySongTree(song_root);
    DestroyUserList(user_list);
    DestroyMenu(menu);
}
