#ifndef PLAYER_H
#define PLAYER_H

#include "song.h"
#include "stack.h"
#include "queue.h"

#include <string_view>

typedef struct PlayerElement *PlayerAddress;

struct PlayerElement {
    SongAddress song;
    PlayerAddress next;
    PlayerAddress prev;
};

struct PlayerQueue {
    PlayerAddress first;
    PlayerAddress last;
};

struct Player {
    PlayerQueue queue;
    Stack history;
};

// Membuat pemutar dengan antrean dan riwayat kosong.
void CreatePlayer(Player &player);

// Menghapus seluruh data antrean dan riwayat pemutar.
void DestroyPlayer(Player &player);

// Membuat antrean pemutar dalam keadaan kosong.
void CreatePlayerQueue(PlayerQueue &queue);

// Menghapus seluruh elemen antrean pemutar.
void DestroyPlayerQueue(PlayerQueue &queue);

// Membuat elemen antrean yang menunjuk ke lagu.
PlayerAddress CreatePlayerElement(SongAddress song);

// Menghapus elemen antrean yang sudah dilepaskan.
void DestroyPlayerElement(PlayerAddress &player_element);

// Memeriksa apakah antrean pemutar kosong.
bool IsPlayerQueueEmpty(Player &player);

// Mengambil alamat lagu paling depan tanpa menghapusnya.
PlayerAddress TopPlayerQueue(Player &player);

// Menambahkan lagu ke bagian belakang antrean pemutar.
void PushPlayerQueue(Player &player, SongAddress song);

// Memutar lagu paling depan dan menyimpannya ke riwayat.
void PlayPlayerQueue(Player &player);

// Menghapus satu lagu dari antrean berdasarkan ID.
void RemovePlayerQueue(Player &player, std::string_view song_id);

// Menyalin alamat lagu pada riwayat ke antrean tanpa mengubah riwayat.
void LoadPlayerHistoryToQueue(const Player &player, Queue &queue);

// Menghapus seluruh riwayat pemutaran.
void ClearPlayerHistory(Player &player);

// Menghitung total durasi lagu dalam antrean.
int CountDurationPlayer(Player &player);

#endif
