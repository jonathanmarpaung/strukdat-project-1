#include "song.h"

#include <utility>
#include <stdexcept>

void CreateSongTree(SongAddress &root) {
    root = nullptr;
}

void DestroySongTree(SongAddress &root) {
    if (root == nullptr) {
        return;
    }

    DestroySongTree(root->left);
    DestroySongTree(root->right);

    SongAddress node = root;
    root = nullptr;
    
    delete node;
}

SongAddress CreateSongNode(SongInfotype info) {
    SongAddress new_song = new SongNode;

    new_song->info = std::move(info);
    new_song->left = nullptr;
    new_song->right = nullptr;

    return new_song;
}

void DestroySongNode(SongAddress root, SongAddress &node) {
    if (node == nullptr) {
        return;
    }

    if (IsSongExist(root, node->info.id)) {
        throw std::runtime_error("[DestroySongNode]: Cannot destroy node while still in tree!");
    }

    delete node;
    node = nullptr;
}

SongAddress SearchSong(SongAddress root, std::string_view id) {
    if (root == nullptr) {
        return nullptr;
    }

    if (id == root->info.id) {
        return root;
    } else if (id < root->info.id) {
        return SearchSong(root->left, id);
    } else {
        return SearchSong(root->right, id);
    }
}

bool IsSongExist(SongAddress root, std::string_view id) {
    return SearchSong(root, id) != nullptr;
}

void InsertSong(SongAddress &root, SongAddress song) {
    if (song == nullptr) {
        throw std::invalid_argument("[InsertSong]: Song node cannot be nullptr!");
    }

    if (root == nullptr) {
        root = song;
        return;
    }

    if (song->info.id == root->info.id) {
        throw std::runtime_error("[InsertSong]: Song with this ID already exists!");
    } else if (song->info.id < root->info.id) {
        InsertSong(root->left, song);
    } else {
        InsertSong(root->right, song);
    }
}

SongAddress &FindMinSongNode(SongAddress &root) {
    if (root != nullptr && root->left != nullptr) {
        return FindMinSongNode(root->left);
    }
    return root;
}

void RemoveCaseOne(SongAddress &root, SongAddress &removed_song) {
    removed_song = root;
    root = nullptr;
}

void RemoveCaseTwo(SongAddress &root, SongAddress &removed_song) {
    removed_song = root;
    root = root->left;

    // clear connection to other node
    removed_song->left = nullptr;
}

void RemoveCaseThree(SongAddress &root, SongAddress &removed_song) {
    removed_song = root;
    root = root->right;

    // clear connection to other node
    removed_song->right = nullptr;
}

void RemoveCaseFour(SongAddress &root, SongAddress &removed_song) {
    SongAddress &min_ref = FindMinSongNode(root->right);
    SongAddress successor;

    // detach successor from its old position (it has no left child)
    if (removed_song->right == nullptr) {
        RemoveCaseOne(min_ref, successor);
    } else {
        RemoveCaseThree(min_ref, successor);
    }

    // replace root with successor
    removed_song = root;    
    root->left = removed_song->left;
    root->right = removed_song->right;
    root = successor;

    // clear connections to other nodes
    removed_song->left = nullptr;
    removed_song->right = nullptr;

}

void RemoveSong(SongAddress &root, SongAddress &removed_song, std::string_view id) {
    if (root == nullptr) {
        throw std::runtime_error("[RemoveSong]: Song with this ID '" + std::string(id) + "' was not found!");
    }

    if (root == nullptr) {
        return;
    }

    if (id < root->info.id) {
        return RemoveSong(root->left, removed_song, id);
    } else if (id > root->info.id) {
        return RemoveSong(root->right, removed_song, id);
    }

    if (root->left == nullptr && root->right == nullptr) {
        RemoveCaseOne(root, removed_song);
    } else if (root->right == nullptr) {
        RemoveCaseTwo(root, removed_song);
    } else if (root->left == nullptr) {
        RemoveCaseThree(root, removed_song);
    } else {
        RemoveCaseFour(root, removed_song);
    }
}

void AddSongGenre(SongAddress song_root, const GenreList &genre_list, std::string_view song_id, std::string_view genre_id) {
    SongAddress song = SearchSong(song_root, song_id);
    if (song == nullptr) {
        throw std::runtime_error(
            "[AddSongGenre]: Song ID '" + std::string(song_id) + "' does not exist!"
        );
    }

    GenreAddress genre = SearchGenre(genre_list, genre_id);
    if (genre == nullptr) {
        throw std::runtime_error(
            "[AddSongGenre]: Genre ID '" + std::string(genre_id) + "' does not exist!"
        );
    }

    if (IsGenreExist(song->genres, genre_id)) {
        throw std::runtime_error(
            "[AddSongGenre]: Genre ID '" + std::string(genre_id) + "' is already assigned to this song!"
        );
    }

    GenreAddress song_genre = CreateGenreElement(genre->info);
    InsertGenreLast(song->genres, song_genre);
}

void RemoveSongGenre(SongAddress song_root, std::string_view song_id, std::string_view genre_id) {
    SongAddress song = SearchSong(song_root, song_id);
    if (song == nullptr) {
        throw std::runtime_error(
            "[RemoveSongGenre]: Song ID '" + std::string(song_id) + "' does not exist!"
        );
    }

    GenreAddress prev_genre = nullptr;
    GenreAddress target_genre = song->genres.first;

    while (target_genre != nullptr && target_genre->info.id != genre_id) {
        prev_genre = target_genre;
        target_genre = target_genre->next;
    }

    if (target_genre == nullptr) {
        throw std::runtime_error(
            "[RemoveSongGenre]: Genre ID '" + std::string(genre_id) + "' does not exist in this song!"
        );
    }

    GenreAddress removed_genre = nullptr;
    if (prev_genre == nullptr) {
        RemoveGenreFirst(song->genres, removed_genre);
    } else {
        RemoveGenreAfter(song->genres, prev_genre, removed_genre);
    }

    DestroyGenreElement(song->genres, removed_genre);
}

void LoadSongTreeToStack(SongAddress root, Stack &stack) {
    if (root == nullptr) {
        return;
    }

    LoadSongTreeToStack(root->left, stack);
    PushStack(
        stack,
        CreateStackElement(static_cast<StackInfotype>(root))
    );
    LoadSongTreeToStack(root->right, stack);
}
