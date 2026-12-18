#include "player.h"

#include <stdexcept>

void CreatePlayer(Player &player) {
    CreatePlayerQueue(player.queue);
    CreateStack(player.history);
}

void DestroyPlayer(Player &player) {
    DestroyPlayerQueue(player.queue);
    DestroyStack(player.history);
}

void CreatePlayerQueue(PlayerQueue &queue) {
    queue.first = nullptr;
    queue.last = nullptr;
}

void DestroyPlayerQueue(PlayerQueue &queue) {
    PlayerAddress temp_element = nullptr;
    while (queue.first != nullptr) {
        temp_element = queue.first;
        queue.first = queue.first->next;
        DestroyPlayerElement(temp_element);
    }
    queue.last = nullptr;
}

PlayerAddress CreatePlayerElement(SongAddress song) {
    if (song == nullptr) {
        throw std::invalid_argument("[CreatePlayerElement]: Song cannot be nullptr!");
    }

    PlayerAddress new_element = new PlayerElement;

    new_element->song = song;
    new_element->next = nullptr;
    new_element->prev = nullptr;
    
    return new_element;
}

void DestroyPlayerElement(PlayerAddress &player_element) {
    delete player_element;
    player_element = nullptr;
}

bool IsPlayerQueueEmpty(Player &player) {
    return player.queue.first == nullptr && player.queue.last == nullptr;
}

PlayerAddress TopPlayerQueue(Player &player) {
    if (IsPlayerQueueEmpty(player)) {
        throw std::runtime_error("[TopPlayerQueue]: Cannot get top from an empty player queue!");
    }
    return player.queue.first;
}

void PushPlayerQueue(Player &player, SongAddress song) {
    if (song == nullptr) {
        throw std::invalid_argument("[PushPlayerQueue]: Song cannot be nullptr!");
    }
    PlayerAddress new_element = CreatePlayerElement(song);
    if (IsPlayerQueueEmpty(player)) {
        player.queue.first = new_element;
        player.queue.last = new_element;
    } else {
        player.queue.last->next = new_element;
        new_element->prev = player.queue.last;
        player.queue.last = new_element;
    }
}

void PlayPlayerQueue(Player &player) {
    if (IsPlayerQueueEmpty(player)) {
        throw std::runtime_error("[PlayPlayerQueue]: Cannot play from an empty player queue!");
    }
    
    PlayerAddress played_element = player.queue.first;
    SongAddress played_song = played_element->song;
    
    player.queue.first = player.queue.first->next;
    if (player.queue.first == nullptr) {
        player.queue.last = nullptr;
    } else {
        player.queue.first->prev = nullptr;
    }

    DestroyPlayerElement(played_element);
    PushStack(
        player.history, 
        CreateStackElement(static_cast<StackInfotype>(played_song))
    );
}

void LoadPlayerHistoryToStack(Player &player, Stack &dest_stack) {
    Stack temp_stack;
    CreateStack(temp_stack);
    
    StackAddress curr = player.history.top;
    while (curr != nullptr) {
        PushStack(temp_stack, CreateStackElement(curr->info));
        curr = curr->next;
    }
    
    while (!IsStackEmpty(temp_stack)) {
        StackInfotype song_info = TopStack(temp_stack);
        PushStack(dest_stack, CreateStackElement(song_info));
        PopStack(temp_stack);
    }

    DestroyStack(temp_stack);
}

int CountDurationPlayer(Player &player) {
    int total_duration = 0;
    PlayerAddress curr = player.queue.first;

    while (curr != nullptr) {
        if (curr->song != nullptr) {
            total_duration += curr->song->info.duration;
        }
        curr = curr->next;
    }

    return total_duration;
}
