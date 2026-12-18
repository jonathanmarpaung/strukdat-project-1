#ifndef GENRE_H
#define GENRE_H

#include "stack.h"

#include <string>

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

/**
 * Initializes an empty singly-linked genre list.
 * I.S : list is uninitialized or contains an arbitrary pointer.
 * F.S : list is empty (list.first == nullptr).
 */
void CreateGenreList(GenreList &list);

/**
 * Removes and deallocates all elements in the genre list.
 * I.S : list may be empty or contain one or more elements.
 * F.S : All elements are deallocated and list is empty (list.first == nullptr).
 */
void DestroyGenreList(GenreList &list);

/**
 * Checks whether the genre list contains any elements.
 */
bool IsGenreListEmpty(GenreList list);

/**
 * Allocates and returns a new GenreElement initialized with the given genre info,
 * with the next pointer set to nullptr.
 */
GenreAddress CreateGenreElement(GenreInfotype info);

/**
 * Deallocates a detached GenreElement and resets its pointer to nullptr.
 * I.S : genre is a valid detached element (not present in list) or nullptr.
 * F.S : Memory allocated for genre is freed and genre is set to nullptr.
 */
void DestroyGenreElement(GenreList &list, GenreAddress &genre);

/**
 * Searches the list for a genre matching the given id and returns its address,
 * or nullptr if not found.
 */
GenreAddress SearchGenre(GenreList list, std::string_view id);

/**
 * Checks whether a genre with the given id exists in the list.
 */
bool IsGenreExist(GenreList list, std::string_view id);

/**
 * Inserts a genre element at the beginning of the list.
 * I.S : list may be empty or contain existing elements; genre is a valid allocated element.
 * F.S : genre becomes the first element of list (list.first == genre).
 */
void InsertGenreFirst(GenreList &list, GenreAddress genre);

/**
 * Inserts a genre element at the end of the list.
 * I.S : list may be empty or contain existing elements; genre is a valid allocated element.
 * F.S : genre becomes the last element of list.
*/
void InsertGenreLast(GenreList &list, GenreAddress genre);

/**
 * Inserts a genre element immediately after target_genre in the list.
 * I.S : list is non-empty, target_genre exists in list, and genre is a valid allocated element.
 * F.S : genre is linked right after target_genre.
 */
void InserGenreAfter(GenreList &list, GenreAddress &target_genre, GenreAddress genre);

/**
 * Removes the first element from the list and stores its address in removed_genre.
 * I.S : list is non-empty.
 * F.S : The former first element is detached with next set to nullptr and assigned to removed_genre;
 *       list.first points to the next element (or nullptr if list becomes empty).
 */
void RemoveGenreFirst(GenreList &list, GenreAddress &removed_genre);

/**
 * Removes the last element from the list and stores its address in removed_genre.
 * I.S : list is non-empty.
 * F.S : The former last element is detached and assigned to removed_genre;
 *       the preceding element's next becomes nullptr (or list.first becomes nullptr if list becomes empty).
 */
void RemoveGenreLast(GenreList &list, GenreAddress &removed_genre);

/**
 * Removes the element immediately following target_genre and stores its address in removed_genre.
 * I.S : list is non-empty, target_genre exists in list, and target_genre->next is not nullptr.
 * F.S : The element after target_genre is detached with next set to nullptr and assigned to removed_genre.
*/
void RemoveGenreAfter(GenreList &list, GenreAddress &target_genre, GenreAddress &removed_genre);

/**
 * Pushes all genre element addresses from the genre list onto the stack in list order.
 * I.S : list is a valid GenreList (may be empty) and stack is a valid Stack.
 * F.S : All genre element addresses from list are pushed onto stack, with the last genre
 *       in list placed at the top of stack; list remains unchanged.
 */
void LoadGenreListToStack(const GenreList &list, Stack &stack);

#endif // GENRE_H
