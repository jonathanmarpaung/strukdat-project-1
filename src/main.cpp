#include "user.h"
#include "song.h"

#include <iostream>
#include <stdexcept>

int main() {
    UserList user_list;
    SongAddress song_root;

    SongAddress temp_node;
    
    CreateUserList(user_list);
    CreateSongTree(song_root);

    try {
        RemoveSong(song_root, temp_node, "1");
    } catch(const std::exception &e) {
        std::cerr << e.what() << std::endl;
    }

    DestroySongTree(song_root);
    DestroyUserList(user_list);
    return 0;
}