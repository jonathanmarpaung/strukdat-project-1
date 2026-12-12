#ifndef CORE_INCLUDE_MENU_H_
#define CORE_INCLUDE_MENU_H_
#include "core.h"

/** 
 * Menambahkan user melaui menu
 * I.S : sebuah UserList tersedia
 * F.S ; Data sebuah user baru ditambahkan ke List
*/
void addUserMenu(UserList& Users);

/**
 * Menambahkan lagu melalui menu
 * I.S : UserList tersedia
 * F.S : Data genre yang baru akan ditambahkan ke dalam UserList
 */
void addSongMenu(UserList& Users);

/**
 * Menambahkan genre melalui menu
 * I.S : UserList yang tersedia
 * F.S : Data genre yang baru akan ditambahkan ke dalam UserList
 */
void addGenreMenu(UserList& Users);

/**
 * Menambahkan lagu ke dalam queue
 * I.S : Queue dan UserList sudah siap
 * F.S : lagu yang dipilih akan ditambahkan ke dalam queue musik
 */
void addQueueMenu(UserList& Users, Queue& MusicQueue);

#endif  // CORE_INCLUDE_MENU_H_