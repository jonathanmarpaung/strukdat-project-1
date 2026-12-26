#ifndef SONG_H
#define SONG_H

#include "genre.h"
#include "queue.h"

#include <string>
#include <string_view>

typedef struct SongNode *SongAddress;

struct SongInfotype {
    std::string id;
    std::string title;
    std::string artist;
    int duration;
};

struct SongNode {
    SongInfotype info;
    GenreList genres;
    SongAddress left;
    SongAddress right;
};

// Membuat pohon lagu dalam keadaan kosong.
void CreateSongTree(SongAddress &root);

// Menghapus seluruh simpul pada pohon lagu.
void DestroySongTree(SongAddress &root);

// Membuat simpul lagu baru.
SongAddress CreateSongNode(SongInfotype info);

// Menghapus simpul lagu yang sudah dilepaskan dari pohon.
void DestroySongNode(SongAddress root, SongAddress &node);

// Mencari lagu berdasarkan ID.
SongAddress SearchSong(SongAddress root, std::string_view id);

// Memeriksa keberadaan lagu berdasarkan ID.
bool IsSongExist(SongAddress root, std::string_view id);

// Menambahkan lagu ke pohon pencarian berdasarkan ID.
void InsertSong(SongAddress &root, SongAddress song);

// Mencari, melepaskan, dan mengembalikan simpul lagu berdasarkan ID.
void RemoveSong(SongAddress &root, SongAddress &removed_song, std::string_view id);

// Menghubungkan salinan genre ke lagu yang dipilih.
void AddSongGenre(SongAddress song_root, const GenreList &genre_list, std::string_view song_id, std::string_view genre_id);

// Melepaskan genre dari lagu yang dipilih.
void RemoveSongGenre(SongAddress song_root, std::string_view song_id, std::string_view genre_id);

// Menyalin alamat simpul lagu ke antrean dengan urutan traversal inorder.
void LoadSongTreeToQueue(SongAddress root, Queue &queue);

#endif
