#ifndef PLAYER_H
#define PLAYER_H

#include "song.h"
#include "stack.h"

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

/**
 * Initializes the music player with an empty queue and an empty play history stack.
 * I.S : player is uninitialized.
 * F.S : player.queue and player.history are initialized as empty.
 */
void CreatePlayer(Player &player);

/**
 * Deallocates all elements in the player's queue and play history stack.
 * I.S : player is a valid Player (queue and history may be empty or populated).
 * F.S : All queue elements and history stack elements are deallocated.
 */
void DestroyPlayer(Player &player);

/**
 * Initializes an empty doubly-linked player queue.
 * I.S : queue is uninitialized or contains arbitrary pointers.
 * F.S : queue is empty (queue.first == nullptr and queue.last == nullptr).
 */
void CreatePlayerQueue(PlayerQueue &queue);

/**
 * Removes and deallocates all elements in the player queue.
 * I.S : queue may be empty or contain one or more elements.
 * F.S : All elements are deallocated and queue is empty (queue.first == nullptr and queue.last == nullptr).
 */
void DestroyPlayerQueue(PlayerQueue &queue);

/**
 * Allocates and returns a new PlayerElement referencing the given song,
 * with next and prev pointers set to nullptr.
 */
PlayerAddress CreatePlayerElement(SongAddress song);

/**
 * Deallocates a detached PlayerElement and resets its pointer to nullptr.
 * I.S : player_element is a valid detached element or nullptr.
 * F.S : Memory allocated for player_element is freed and player_element is set to nullptr.
 */
void DestroyPlayerElement(PlayerAddress &player_element);

/**
 * Checks whether the player's queue contains any songs.
 */
bool IsPlayerQueueEmpty(Player &player);

/**
 * Returns the first element (currently up next) in the player queue without removing it.
 */
PlayerAddress TopPlayerQueue(Player &player);

/**
 * Enqueues a song to the end of the player queue.
 * I.S : player is a valid Player and song is a valid SongNode pointer.
 * F.S : A new PlayerElement referencing song is added to the end of player.queue.
 */
void PushPlayerQueue(Player &player, SongAddress song);

/**
 * Plays the first song in the queue by removing it from the front of player.queue
 * and recording its SongAddress into player.history.
 * I.S : player.queue is non-empty.
 * F.S : The front song is removed from player.queue and pushed onto player.history.
 */
void PlayPlayerQueue(Player &player);

/**
 * Copies all song node addresses from the player's immutable play history into dest_stack
 * while preserving the original stack order (most recently played song on top).
 * I.S : player is a valid Player and dest_stack is an initialized Stack.
 * F.S : All song addresses from player.history are pushed into dest_stack in the same order;
 *       player.history remains completely unchanged.
 */
void LoadPlayerHistoryToStack(Player &player, Stack &dest_stack);

/**
 * Calculates and returns the total duration of all songs currently in the player queue.
 */
int CountDurationPlayer(Player &player);

#endif // PLAYER_H
