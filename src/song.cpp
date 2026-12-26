#include "song.h"
#include "exception.h"

#include <utility>

void CreateSongTree(SongAddress &root)
{
    root = nullptr;
}

void DestroySongTree(SongAddress &root)
{
    if (root == nullptr)
    {
        return;
    }

    DestroySongTree(root->left);
    DestroySongTree(root->right);
    DestroyGenreList(root->genres);

    SongAddress removed_song = root;
    root = nullptr;
    delete removed_song;
}

SongAddress CreateSongNode(SongInfotype info)
{
    SongAddress new_song = new SongNode;
    new_song->info = std::move(info);

    CreateGenreList(new_song->genres);

    new_song->left = nullptr;
    new_song->right = nullptr;

    return new_song;
}

void DestroySongNode(SongAddress root, SongAddress &node)
{
    if (node == nullptr)
    {
        return;
    }

    if (IsSongExist(root, node->info.id))
    {
        ThrowException("DestroySongNode", "Simpul lagu masih berada di dalam pohon.");
    }

    DestroyGenreList(node->genres);
    delete node;
    node = nullptr;
}

SongAddress SearchSong(SongAddress root, std::string_view id)
{
    if (root == nullptr)
    {
        return nullptr;
    }

    if (id == root->info.id)
    {
        return root;
    }

    if (id < root->info.id)
    {
        return SearchSong(root->left, id);
    }

    return SearchSong(root->right, id);
}

bool IsSongExist(SongAddress root, std::string_view id)
{
    return SearchSong(root, id) != nullptr;
}

void InsertSong(SongAddress &root, SongAddress song)
{
    if (song == nullptr)
    {
        ThrowException("InsertSong", "Simpul lagu tidak boleh kosong.");
    }

    if (root == nullptr)
    {
        root = song;
        return;
    }

    if (song->info.id == root->info.id)
    {
        ThrowException("InsertSong", "ID lagu sudah digunakan.");
    }

    if (song->info.id < root->info.id)
    {
        InsertSong(root->left, song);
    }
    else
    {
        InsertSong(root->right, song);
    }
}

SongAddress &FindMinSongNode(SongAddress &root)
{
    if (root != nullptr && root->left != nullptr)
    {
        return FindMinSongNode(root->left);
    }

    return root;
}

void RemoveCaseOne(SongAddress &root, SongAddress &removed_song)
{
    removed_song = root;
    root = nullptr;
}

void RemoveCaseTwo(SongAddress &root, SongAddress &removed_song)
{
    removed_song = root;
    root = root->left;
    removed_song->left = nullptr;
}

void RemoveCaseThree(SongAddress &root, SongAddress &removed_song)
{
    removed_song = root;
    root = root->right;
    removed_song->right = nullptr;
}

void RemoveCaseFour(SongAddress &root, SongAddress &removed_song)
{
    SongAddress &successor_reference = FindMinSongNode(root->right);
    SongAddress successor = successor_reference;

    successor_reference = successor->right;
    removed_song = root;

    successor->left = root->left;
    successor->right = root->right;
    root = successor;

    removed_song->left = nullptr;
    removed_song->right = nullptr;
}

void RemoveSong(SongAddress &root, SongAddress &removed_song, std::string_view id)
{
    if (root == nullptr)
    {
        ThrowException("RemoveSong", "Lagu dengan ID '" + std::string(id) + "' tidak ditemukan.");
    }

    if (id < root->info.id)
    {
        RemoveSong(root->left, removed_song, id);
    }
    else if (id > root->info.id)
    {
        RemoveSong(root->right, removed_song, id);
    }
    else if (root->left == nullptr && root->right == nullptr)
    {
        RemoveCaseOne(root, removed_song);
    }
    else if (root->right == nullptr)
    {
        RemoveCaseTwo(root, removed_song);
    }
    else if (root->left == nullptr)
    {
        RemoveCaseThree(root, removed_song);
    }
    else
    {
        RemoveCaseFour(root, removed_song);
    }
}

void AddSongGenre(SongAddress song_root, const GenreList &genre_list,
                  std::string_view song_id, std::string_view genre_id)
{
    SongAddress song = SearchSong(song_root, song_id);

    if (song == nullptr)
    {
        ThrowException("AddSongGenre", "Lagu dengan ID '" + std::string(song_id) + "' tidak ditemukan.");
    }

    GenreAddress genre = SearchGenre(genre_list, genre_id);

    if (genre == nullptr)
    {
        ThrowException("AddSongGenre", "Genre dengan ID '" + std::string(genre_id) + "' tidak ditemukan.");
    }

    if (IsGenreExist(song->genres, genre_id))
    {
        ThrowException("AddSongGenre", "Genre tersebut sudah terhubung ke lagu ini.");
    }

    GenreAddress song_genre = CreateGenreElement(genre->info);
    InsertGenreLast(song->genres, song_genre);
}

void RemoveSongGenre(SongAddress song_root, std::string_view song_id,
                     std::string_view genre_id)
{
    SongAddress song = SearchSong(song_root, song_id);

    if (song == nullptr)
    {
        ThrowException("RemoveSongGenre", "Lagu dengan ID '" + std::string(song_id) + "' tidak ditemukan.");
    }

    GenreAddress previous_genre = nullptr;
    GenreAddress target_genre = song->genres.first;

    while (target_genre != nullptr && target_genre->info.id != genre_id)
    {
        previous_genre = target_genre;
        target_genre = target_genre->next;
    }

    if (target_genre == nullptr)
    {
        ThrowException("RemoveSongGenre", "Genre tersebut tidak terhubung ke lagu ini.");
    }

    GenreAddress removed_genre = nullptr;

    if (previous_genre == nullptr)
    {
        RemoveGenreFirst(song->genres, removed_genre);
    }
    else
    {
        RemoveGenreAfter(song->genres, previous_genre, removed_genre);
    }

    DestroyGenreElement(song->genres, removed_genre);
}

void LoadSongTreeToQueue(SongAddress root, Queue &queue)
{
    if (root == nullptr)
    {
        return;
    }

    LoadSongTreeToQueue(root->left, queue);
    Enqueue(queue, CreateQueueElement(static_cast<QueueInfotype>(root)));
    LoadSongTreeToQueue(root->right, queue);
}
