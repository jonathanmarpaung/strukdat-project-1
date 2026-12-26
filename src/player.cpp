#include "player.h"
#include "exception.h"

void CreatePlayer(Player &player)
{
    CreatePlayerQueue(player.queue);
    CreateStack(player.history);
}

void DestroyPlayer(Player &player)
{
    DestroyPlayerQueue(player.queue);
    DestroyStack(player.history);
}

void CreatePlayerQueue(PlayerQueue &queue)
{
    queue.first = nullptr;
    queue.last = nullptr;
}

void DestroyPlayerQueue(PlayerQueue &queue)
{
    PlayerAddress current = nullptr;

    while (queue.first != nullptr)
    {
        current = queue.first;
        queue.first = queue.first->next;
        DestroyPlayerElement(current);
    }

    queue.last = nullptr;
}

PlayerAddress CreatePlayerElement(SongAddress song)
{
    if (song == nullptr)
    {
        ThrowException("CreatePlayerElement", "Alamat lagu tidak boleh kosong.");
    }

    PlayerAddress new_element = new PlayerElement;
    new_element->song = song;
    new_element->next = nullptr;
    new_element->prev = nullptr;

    return new_element;
}

void DestroyPlayerElement(PlayerAddress &player_element)
{
    delete player_element;
    player_element = nullptr;
}

bool IsPlayerQueueEmpty(Player &player)
{
    return player.queue.first == nullptr && player.queue.last == nullptr;
}

PlayerAddress TopPlayerQueue(Player &player)
{
    if (IsPlayerQueueEmpty(player))
    {
        ThrowException("TopPlayerQueue", "Antrean pemutar masih kosong.");
    }

    return player.queue.first;
}

void PushPlayerQueue(Player &player, SongAddress song)
{
    PlayerAddress new_element = CreatePlayerElement(song);

    if (IsPlayerQueueEmpty(player))
    {
        player.queue.first = new_element;
        player.queue.last = new_element;
        return;
    }

    player.queue.last->next = new_element;
    new_element->prev = player.queue.last;
    player.queue.last = new_element;
}

void PlayPlayerQueue(Player &player)
{
    if (IsPlayerQueueEmpty(player))
    {
        ThrowException("PlayPlayerQueue", "Tidak ada lagu dalam antrean untuk diputar.");
    }

    PlayerAddress played_element = player.queue.first;
    SongAddress played_song = played_element->song;

    player.queue.first = player.queue.first->next;

    if (player.queue.first == nullptr)
    {
        player.queue.last = nullptr;
    }
    else
    {
        player.queue.first->prev = nullptr;
    }

    DestroyPlayerElement(played_element);
    PushStack(player.history, CreateStackElement(static_cast<StackInfotype>(played_song)));
}

void RemovePlayerQueue(Player &player, std::string_view song_id)
{
    PlayerAddress current = player.queue.first;

    while (current != nullptr && current->song->info.id != song_id)
    {
        current = current->next;
    }

    if (current == nullptr)
    {
        ThrowException("RemovePlayerQueue", "Lagu tidak ditemukan di dalam antrean.");
    }

    if (current->prev == nullptr)
    {
        player.queue.first = current->next;
    }
    else
    {
        current->prev->next = current->next;
    }

    if (current->next == nullptr)
    {
        player.queue.last = current->prev;
    }
    else
    {
        current->next->prev = current->prev;
    }

    current->next = nullptr;
    current->prev = nullptr;
    DestroyPlayerElement(current);
}

void LoadPlayerHistoryToQueue(const Player &player, Queue &queue)
{
    StackAddress current = player.history.top;

    while (current != nullptr)
    {
        Enqueue(queue, CreateQueueElement(current->info));
        current = current->next;
    }
}

void ClearPlayerHistory(Player &player)
{
    DestroyStack(player.history);
    CreateStack(player.history);
}

int CountDurationPlayer(Player &player)
{
    int total_duration = 0;
    PlayerAddress current = player.queue.first;

    while (current != nullptr)
    {
        if (current->song != nullptr)
        {
            total_duration += current->song->info.duration;
        }

        current = current->next;
    }

    return total_duration;
}
