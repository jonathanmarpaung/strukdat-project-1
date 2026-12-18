#ifndef SONG_H
#define SONG_H

#include "genre.h"
#include "stack.h"

#include <string>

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

/**
 * Initializes an empty binary search tree for songs.
 * I.S : root is uninitialized or contains an arbitrary pointer.
 * F.S : root is set to nullptr (tree is empty).
 */
void CreateSongTree(SongAddress &root);

/**
 * Recursively deallocates all nodes in the song binary search tree and sets root to nullptr.
 * I.S : root is a valid BST (may be empty).
 * F.S : All nodes in the tree are deallocated and root is set to nullptr.
 */
void DestroySongTree(SongAddress &root);

/**
 * Allocates and returns a new SongNode initialized with the given song info,
 * with left and right child pointers set to nullptr.
 */
SongAddress CreateSongNode(SongInfotype info);

/**
 * Deallocates a detached SongNode and resets its pointer to nullptr.
 * I.S : node is a valid detached node (not present in root) or nullptr.
 * F.S : Memory allocated for node is freed and node is set to nullptr.
 */
void DestroySongNode(SongAddress root, SongAddress &node);

/**
 * Searches the song tree for a node matching the given id and returns its address,
 * or nullptr if not found.
 */
SongAddress SearchSong(SongAddress root, std::string_view id);

/**
 * Checks whether a song with the given id exists in the tree.
 */
bool IsSongExist(SongAddress root, std::string_view id);

/**
 * Inserts a new song node into the binary search tree ordered by song id.
 * I.S : root may be nullptr or point to a valid BST; song is a valid allocated node with a unique id.
 * F.S : song is inserted at its proper BST position maintaining the binary search tree property.
 */
void InsertSong(SongAddress &root, SongAddress song);

/**
 * Searches for a song node with the given id, detaches it from the binary search tree,
 * and stores its address in removed_song while maintaining the BST property.
 * I.S : root is a valid BST (may be empty) and a song node with the given id exists in the tree.
 * F.S : The matching node is detached from the tree with left and right set to nullptr,
 *       assigned to removed_song, and root remains a valid BST (or becomes nullptr if the tree becomes empty).
 */
void RemoveSong(SongAddress &root, SongAddress &removed_song, std::string_view id);

/**
 * Searches for a song by song_id and a genre by genre_id, then inserts a copy of the genre
 * into the song's genre list.
 * I.S : song_root is a valid SongTree, genre_list is a valid GenreList, song with song_id exists in song_root,
 *       genre with genre_id exists in genre_list, and the genre is not already assigned to the song.
 * F.S : A new GenreElement containing the matching genre's info is inserted into song->genres.
 */
void AddSongGenre(SongAddress song_root, const GenreList &genre_list, std::string_view song_id, std::string_view genre_id);
/**
 * Searches for a song by song_id, removes the genre matching genre_id from the song's genre list,
 * and deallocates the removed genre element.
 * I.S : song_root is a valid SongTree, song with song_id exists in song_root,
 *       and a genre with genre_id exists in song->genres.
 * F.S : The matching genre element is removed from song->genres and deallocated.
*/
void RemoveSongGenre(SongAddress song_root, std::string_view song_id, std::string_view genre_id);

/**
 * Pushes all song node addresses from the binary search tree onto the stack using in-order traversal.
 * I.S : root is a valid SongTree (may be empty) and stack is a valid Stack.
 * F.S : All song node addresses from root are pushed onto stack in ascending ID order;
 *       root remains unchanged.
 */
void LoadSongTreeToStack(SongAddress root, Stack &stack);

#endif // SONG_H
