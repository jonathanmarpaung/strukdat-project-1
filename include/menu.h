#ifndef CORE_INCLUDE_MENU_H_
#define CORE_INCLUDE_MENU_H_

// NOTE: Implementasi Tampilan untuk User menggunkan kode yang sudah ada

#include "core.h"

/**
 * Menambahkan user melalui menu
 * I.S : Sebuah UserList tersedia
 * F.S : Data user baru ditambahkan ke dalam List
 */
void addUserMenu(UserList &users);

/**
 * Menambahkan lagu melalui menu
 * I.S : UserList tersedia
 * F.S : Data lagu baru ditambahkan ke dalam playlist User
 */
void addSongMenu(UserList &users);

/**
 * Menambahkan genre melalui menu
 * I.S : UserList tersedia
 * F.S : Genre baru ditambahkan ke dalam lagu
 */
void addGenreMenu(UserList &users);

/**
 * Menambahkan lagu ke dalam queue
 * I.S : Queue dan UserList sudah siap
 * F.S : Lagu yang dipilih ditambahkan ke dalam queue musik
 */
void addQueueMenu(UserList &users, Queue &music_queue);

/**
 * Menampilkan semua lagu yang ada di dalam queue
 * I.S : Queue tersedia
 * F.S : Daftar lagu pada queue ditampilkan sesuai urutan antrian
 */
void showQueueMenu(Queue &music_queue);

/**
 * Memutar lagu terdepan pada queue
 * I.S : Queue tersedia
 * F.S : Lagu terdepan ditampilkan dan dikeluarkan dari queue
 */
void playNextMenu(Queue &music_queue);

#endif // CORE_INCLUDE_MENU_H_
