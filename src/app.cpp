#include "app.h"
#include "user.h"
#include "song.h"
#include "genre.h"
#include "stack.h"

#include <iostream>

UserList user_list;
GenreList genre_list;
SongAddress song_root;

void AppInit() {
    CreateUserList(user_list);
    CreateSongTree(song_root);
    CreateGenreList(genre_list);

    InsertUserLast(user_list, CreateUserElement({
        .username = "altersaber303",
        .fullname = "R Bhumi Niscala Nirwasita"
    }));

    InsertUserLast(user_list, CreateUserElement({
        .username = "vunyxxx",
        .fullname = "Idhar Krisnayudha"
    }));

    InsertUserLast(user_list, CreateUserElement({
        .username = "jonathanmarp",
        .fullname = "Jonathan Gilbert Marpaung"
    }));
}

void AppRun() {
    Stack user_stack;
    CreateStack(user_stack);

    LoadUserListToStack(user_list, user_stack);

    while (!IsStackEmpty(user_stack)) {
        UserAddress user = static_cast<UserAddress>(TopStack(user_stack));
        PopStack(user_stack);

        std::cout << "Username: " << user->info.username << std::endl;
        std::cout << "Fullname: " << user->info.fullname << std::endl;
        
        if (!IsStackEmpty(user_stack)) {
            std::cout << std::endl;
        }
    }

    DestroyStack(user_stack);
}

void AppQuit() {
    DestroyGenreList(genre_list);
    DestroySongTree(song_root);
    DestroyUserList(user_list);
}