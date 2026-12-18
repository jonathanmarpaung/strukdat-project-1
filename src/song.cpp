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
        throw std::runtime_error("[RemoveSong]: Song with this ID was not found!");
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
