#include "genre.h"
#include "exception.h"

#include <utility>

void CreateGenreList(GenreList &list)
{
    list.first = nullptr;
}

void DestroyGenreList(GenreList &list)
{
    GenreAddress removed_genre = nullptr;

    while (!IsGenreListEmpty(list))
    {
        RemoveGenreFirst(list, removed_genre);
        DestroyGenreElement(list, removed_genre);
    }
}

bool IsGenreListEmpty(GenreList list)
{
    return list.first == nullptr;
}

GenreAddress CreateGenreElement(GenreInfotype info)
{
    GenreAddress new_genre = new GenreElement;
    new_genre->info = std::move(info);
    new_genre->next = nullptr;

    return new_genre;
}

void DestroyGenreElement(GenreList &list, GenreAddress &genre)
{
    if (genre == nullptr)
    {
        return;
    }

    if (IsGenreExist(list, genre->info.id))
    {
        ThrowException("DestroyGenreElement", "Genre masih berada di dalam daftar.");
    }

    delete genre;
    genre = nullptr;
}

GenreAddress SearchGenre(GenreList list, std::string_view id)
{
    GenreAddress current = list.first;

    while (current != nullptr && current->info.id != id)
    {
        current = current->next;
    }

    return current;
}

bool IsGenreExist(GenreList list, std::string_view id)
{
    return SearchGenre(list, id) != nullptr;
}

void InsertGenreFirst(GenreList &list, GenreAddress genre)
{
    if (genre == nullptr)
    {
        ThrowException("InsertGenreFirst", "Elemen genre tidak boleh kosong.");
    }

    genre->next = list.first;
    list.first = genre;
}

void InsertGenreLast(GenreList &list, GenreAddress genre)
{
    if (genre == nullptr)
    {
        ThrowException("InsertGenreLast", "Elemen genre tidak boleh kosong.");
    }

    genre->next = nullptr;

    if (IsGenreListEmpty(list))
    {
        list.first = genre;
        return;
    }

    GenreAddress current = list.first;

    while (current->next != nullptr)
    {
        current = current->next;
    }

    current->next = genre;
}

void InserGenreAfter(GenreList &list, GenreAddress &target_genre, GenreAddress genre)
{
    if (target_genre == nullptr)
    {
        ThrowException("InserGenreAfter", "Elemen target tidak boleh kosong.");
    }

    if (!IsGenreExist(list, target_genre->info.id))
    {
        ThrowException("InserGenreAfter", "Elemen target bukan bagian dari daftar genre.");
    }

    if (genre == nullptr)
    {
        ThrowException("InserGenreAfter", "Elemen genre baru tidak boleh kosong.");
    }

    genre->next = target_genre->next;
    target_genre->next = genre;
}

void RemoveGenreFirst(GenreList &list, GenreAddress &removed_genre)
{
    if (IsGenreListEmpty(list))
    {
        ThrowException("RemoveGenreFirst", "Tidak dapat menghapus genre dari daftar kosong.");
    }

    removed_genre = list.first;
    list.first = list.first->next;
    removed_genre->next = nullptr;
}

void RemoveGenreLast(GenreList &list, GenreAddress &removed_genre)
{
    if (IsGenreListEmpty(list))
    {
        ThrowException("RemoveGenreLast", "Tidak dapat menghapus genre dari daftar kosong.");
    }

    GenreAddress current = list.first;
    GenreAddress previous = nullptr;

    while (current->next != nullptr)
    {
        previous = current;
        current = current->next;
    }

    removed_genre = current;
    removed_genre->next = nullptr;

    if (previous == nullptr)
    {
        list.first = nullptr;
    }
    else
    {
        previous->next = nullptr;
    }
}

void RemoveGenreAfter(GenreList &list, GenreAddress &target_genre, GenreAddress &removed_genre)
{
    if (IsGenreListEmpty(list))
    {
        ThrowException("RemoveGenreAfter", "Daftar genre masih kosong.");
    }

    if (target_genre == nullptr)
    {
        ThrowException("RemoveGenreAfter", "Elemen target tidak boleh kosong.");
    }

    if (!IsGenreExist(list, target_genre->info.id))
    {
        ThrowException("RemoveGenreAfter", "Elemen target bukan bagian dari daftar genre.");
    }

    if (target_genre->next == nullptr)
    {
        ThrowException("RemoveGenreAfter", "Elemen target tidak memiliki elemen setelahnya.");
    }

    removed_genre = target_genre->next;
    target_genre->next = removed_genre->next;
    removed_genre->next = nullptr;
}

void LoadGenreListToQueue(const GenreList &list, Queue &queue)
{
    GenreAddress current = list.first;

    while (current != nullptr)
    {
        Enqueue(queue, CreateQueueElement(static_cast<QueueInfotype>(current)));
        current = current->next;
    }
}
