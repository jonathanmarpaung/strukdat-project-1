#ifndef GENRE_H
#define GENRE_H

#include "queue.h"

#include <string>
#include <string_view>

typedef struct GenreElement *GenreAddress;

struct GenreInfotype {
    std::string id;
    std::string name;
};

struct GenreElement {
    GenreInfotype info;
    GenreAddress next;
};

struct GenreList {
    GenreAddress first;
};

// Membuat daftar genre dalam keadaan kosong.
void CreateGenreList(GenreList &list);

// Menghapus seluruh elemen genre dan mengosongkan daftar.
void DestroyGenreList(GenreList &list);

// Memeriksa apakah daftar genre kosong.
bool IsGenreListEmpty(GenreList list);

// Membuat elemen genre baru.
GenreAddress CreateGenreElement(GenreInfotype info);

// Menghapus elemen genre yang sudah dilepaskan dari daftar.
void DestroyGenreElement(GenreList &list, GenreAddress &genre);

// Mencari genre berdasarkan ID.
GenreAddress SearchGenre(GenreList list, std::string_view id);

// Memeriksa keberadaan genre berdasarkan ID.
bool IsGenreExist(GenreList list, std::string_view id);

// Menambahkan genre di awal daftar.
void InsertGenreFirst(GenreList &list, GenreAddress genre);

// Menambahkan genre di akhir daftar.
void InsertGenreLast(GenreList &list, GenreAddress genre);

// Menambahkan genre tepat setelah elemen target.
void InserGenreAfter(GenreList &list, GenreAddress &target_genre, GenreAddress genre);

// Mengambil dan melepaskan genre pertama dari daftar.
void RemoveGenreFirst(GenreList &list, GenreAddress &removed_genre);

// Mengambil dan melepaskan genre terakhir dari daftar.
void RemoveGenreLast(GenreList &list, GenreAddress &removed_genre);

// Mengambil dan melepaskan genre setelah elemen target.
void RemoveGenreAfter(GenreList &list, GenreAddress &target_genre, GenreAddress &removed_genre);

// Menyalin alamat seluruh elemen genre ke antrean sesuai urutan daftar.
void LoadGenreListToQueue(const GenreList &list, Queue &queue);

#endif
