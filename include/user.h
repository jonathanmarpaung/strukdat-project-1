#ifndef USER_H
#define USER_H

#include "song.h"
#include "stack.h"
#include "player.h"

#include <string>

typedef struct UserElement *UserAddress;

struct UserInfotype {
    std::string username;
    std::string fullname;
};

struct UserElement {
    UserInfotype info;
    SongAddress playlist;
    Player player;
    UserAddress next;
    UserAddress prev;
};

struct UserList {
    UserAddress first;
    UserAddress last;
};

/**
 * Initializes an empty doubly-linked user list.
 * I.S : list is uninitialized or contains arbitrary pointers.
 * F.S : list is empty (list.first == nullptr and list.last == nullptr).
 */
void CreateUserList(UserList &list);

/**
 * Removes and deallocates all elements in the user list.
 * I.S : list may be empty or contain one or more elements.
 * F.S : All elements are deallocated and list is empty (list.first == nullptr and list.last == nullptr).
 */
void DestroyUserList(UserList &list);

/**
 * Checks whether the user list contains any elements.
 */
bool IsUserListEmpty(UserList list);

/**
 * Allocates and returns a new UserElement initialized with the given user info,
 * with next and prev pointers set to nullptr.
 */
UserAddress CreateUserElement(UserInfotype info);

/**
 * Deallocates a detached UserElement and resets its pointer to nullptr.
 * I.S : user is a valid detached element (not present in list) or nullptr.
 * F.S : Memory allocated for user is freed and user is set to nullptr.
 */
void DestroyUserElement(UserList list, UserAddress &user);

/**
 * Searches the list for a user matching the given username and returns its address,
 * or nullptr if not found.
 */
UserAddress SearchUser(UserList list, std::string_view username);

/**
 * Checks whether a user with the given username exists in the list.
 */
bool IsUserExist(UserList list, std::string_view username);

/**
 * Inserts a user element at the beginning of the list.
 * I.S : list may be empty or contain existing elements; user is a valid allocated element.
 * F.S : user becomes the first element of list (list.first == user).
 */
void InsertUserFirst(UserList &list, UserAddress user);

/**
 * Inserts a user element at the end of the list.
 * I.S : list may be empty or contain existing elements; user is a valid allocated element.
 * F.S : user becomes the last element of list (list.last == user).
 */
void InsertUserLast(UserList &list, UserAddress user);

/**
 * Inserts a user element immediately after target_user in the list.
 * I.S : list is non-empty, target_user exists in list, and user is a valid allocated element.
 * F.S : user is linked right after target_user; 
 *       list.last is updated if target_user was the last element.
 */
void InsertUserAfter(UserList &list, UserAddress &target_user, UserAddress user);

/**
 * Removes the first element from the list and stores its address in removed_user.
 * I.S : list is non-empty.
 * F.S : The former first element is detached and assigned to removed_user; 
 *       list.first points to the next element (or nullptr if list becomes empty).
 */
void RemoveUserFirst(UserList &list, UserAddress &removed_user);

/**
 * Removes the last element from the list and stores its address in removed_user.
 * I.S : list is non-empty.
 * F.S : The former last element is detached and assigned to removed_user; 
 *       list.last points to the previous element (or nullptr if list becomes empty).
 */
void RemoveUserLast(UserList &list, UserAddress &removed_user);

/**
 * Removes the element immediately following target_user and stores its address in removed_user.
 * I.S : list is non-empty, target_user exists in list, and target_user->next is not nullptr.
 * F.S : The element after target_user is detached and assigned to removed_user; 
 *       list.last is updated if the removed element was the last element.
*/
void RemoveUserAfter(UserList &list, UserAddress &target_user, UserAddress &removed_user);

/**
 * Searches for a user by username and a song by id, then inserts a copy of the song
 * into the user's playlist tree.
 * I.S : list is a valid UserList, song_root is a valid SongTree, user with username exists in list,
 *       song with id exists in song_root, and the song is not already in the user's playlist.
 * F.S : A new SongNode containing the matching song's info is inserted into user->playlist.
 */
void AddUserPlaylist(UserList &list, SongAddress song_root, std::string_view username, std::string_view id);

/**
 * Searches for a user by username, removes the song matching id from the user's playlist tree,
 * and deallocates the removed song node.
 * I.S : list is a valid UserList, user with username exists in list,
 *       and a song with the given id exists in user->playlist.
 * F.S : The matching song node is removed from user->playlist and deallocated.
 */
void RemoveUserPlaylist(UserList &list, std::string_view username, std::string_view id);

/**
 * Pushes all user element addresses from the user list onto the stack in list order.
 * I.S : list is a valid UserList (may be empty) and stack is a valid Stack.
 * F.S : All user element addresses from list are pushed onto stack, with the last user
 *       in list placed at the top of stack; list remains unchanged.
 */
void LoadUserListToStack(UserList list, Stack &stack);

/**
 * Searches for a user by username and returns a reference to their Player instance.
 * I.S : list is a valid UserList and a user with the given username exists in list.
 * F.S : Returns a direct reference to user->player without copying its internal queue or history.
 */
Player &GetUserPlayer(const UserList &list, std::string_view username);

#endif // USER_H
