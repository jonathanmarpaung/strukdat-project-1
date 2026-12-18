#include "user.h"
#include "song.h"
#include "genre.h"

#include <iostream>
#include <stdexcept>

int main() {
    UserList user_list;
    SongAddress song_root;
    GenreList genre_list;

    GenreAddress temp_genre;
    
    CreateUserList(user_list);
    CreateSongTree(song_root);
    CreateGenreList(genre_list);

    try {
        RemoveGenreFirst(genre_list, temp_genre);
    } catch(const std::exception &e) {
        std::cerr << e.what() << std::endl;
    }

    DestroyGenreList(genre_list);
    DestroySongTree(song_root);
    DestroyUserList(user_list);
    return 0;
}