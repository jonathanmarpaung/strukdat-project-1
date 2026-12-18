#include "genre.h"

#include <utility>
#include <stdexcept>

void CreateGenreList(GenreList &list) {
    list.first = nullptr;
}

void DestroyGenreList(GenreList &list) {
    GenreAddress temp_genre;

    while (!IsGenreListEmpty(list)) {
        RemoveGenreFirst(list, temp_genre);
        DestroyGenreElement(list, temp_genre);
    }
}

bool IsGenreListEmpty(GenreList list) {
    return list.first == nullptr;
}

GenreAddress CreateGenreElement(GenreInfotype info) {
    GenreAddress new_genre = new GenreElement;

    new_genre->info = std::move(info);
    new_genre->next = nullptr;

    return new_genre;
}

void DestroyGenreElement(GenreList &list, GenreAddress &genre) {
    if (genre == nullptr) {
        return;
    }

    if (IsGenreExist(list, genre->info.id)) {
        throw std::runtime_error("[DestroyGenreElement]: Cannot destroy genre while still in list!");
    }

    delete genre;
    genre = nullptr;
}

GenreAddress SearchGenre(GenreList list, std::string_view id) {
    GenreAddress genre_iteration = list.first;

    while (genre_iteration != nullptr && genre_iteration->info.id != id) {
        genre_iteration = genre_iteration->next;
    }

    return genre_iteration;
}

bool IsGenreExist(GenreList list, std::string_view id) {
    return SearchGenre(list, id) != nullptr;
}

void InsertGenreFirst(GenreList &list, GenreAddress genre) {
    if (genre == nullptr) {
        throw std::invalid_argument("[InsertGenreFirst]: Genre cannot be nullptr!");
    }

    if (IsGenreListEmpty(list)) {
        list.first = genre;
    } else {
        genre->next = list.first;
        list.first = genre;
    }
}

void InsertGenreLast(GenreList &list, GenreAddress genre) {
    if (genre == nullptr) {
        throw std::invalid_argument("[InsertGenreLast]: Genre cannot be nullptr!");
    }

    if (IsGenreListEmpty(list)) {
        list.first = genre;
    } else {
        GenreAddress genre_iteration = list.first;

        while (genre_iteration->next != nullptr) {
            genre_iteration = genre_iteration->next;
        }
        
        genre_iteration->next = genre;
    }
}

void InserGenreAfter(GenreList &list, GenreAddress &target_genre, GenreAddress genre) {
    if (target_genre == nullptr) {
        throw std::invalid_argument("[InserGenreAfter]: Target cannot be nullptr!");
    }

    if (!IsGenreExist(list, target_genre->info.id)) {
        throw std::runtime_error("[InserGenreAfter]: Target genre does not belong to this list!");
    }

    if (genre == nullptr) {
        throw std::invalid_argument("[InserGenreAfter]: Genre cannot be nullptr!");
    }

    genre->next = target_genre->next;
    target_genre->next = genre;
}

void RemoveGenreFirst(GenreList &list, GenreAddress &removed_genre) {
    if (IsGenreListEmpty(list)) {
        throw std::runtime_error("[RemoveGenreFirst]: Cannot remove genre from an empty list!");
    }

    removed_genre = list.first;
    list.first = list.first->next;
    removed_genre->next = nullptr;
}

void RemoveGenreLast(GenreList &list, GenreAddress &removed_genre) {
    if (IsGenreListEmpty(list)) {
        throw std::runtime_error("[RemoveGenreLast]: Cannot remove genre from an empty list!");
    }

    GenreAddress genre_iteration = list.first;
    GenreAddress prev_genre_iteration = nullptr;

    while (genre_iteration->next != nullptr) {
        prev_genre_iteration = genre_iteration;
        genre_iteration = genre_iteration->next;
    }

    removed_genre = genre_iteration;
    removed_genre->next = nullptr;

    if (prev_genre_iteration == nullptr) {
        list.first = nullptr;
    } else {
        prev_genre_iteration->next = nullptr;
    }
}

void RemoveGenreAfter(GenreList &list, GenreAddress &target_genre, GenreAddress &removed_genre) {
    if (IsGenreListEmpty(list)) {
        throw std::runtime_error("[RemovedGenreAfter]: Cannot remove genre from an empty list!");
    }

    if (target_genre == nullptr) {
        throw std::invalid_argument("[RemovedGenreAfter]: Target cannot be nullptr!");
    }

    if (!IsGenreExist(list, target_genre->info.id)) {
        throw std::runtime_error("[RemovedGenreAfter]: Target genre does not belong to this list!");
    }

    if (target_genre->next == nullptr) {
        throw std::runtime_error("[RemovedGenreAfter]: Target genre has no next element");
    }

    removed_genre = target_genre->next;
    target_genre->next = removed_genre->next;
    removed_genre->next = nullptr;
}

void LoadGenreListToStack(GenreList &list, Stack &stack) {
    GenreAddress genre_iteration = list.first;

    while (genre_iteration != nullptr) {
        PushStack(
            stack,
            CreateStackElement(static_cast<StackInfotype>(genre_iteration))
        );
        genre_iteration = genre_iteration->next;
    }
}
