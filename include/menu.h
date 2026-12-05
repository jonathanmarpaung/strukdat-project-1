#ifndef CORE_INCLUDE_MENU_H_
#define CORE_INCLUDE_MENU_H_
#include "core.h"

void addUserMenu(UserList& Users);
void addSongMenu(UserList& Users);
void addGenreMenu(UserList& Users);
void addQueueMenu(UserList& Users, Queue& MusicQueue);

#endif  // CORE_INCLUDE_MENU_H_