#include "user.h"
#include "exception.h"

#include <utility>

void CreateUserList(UserList &list)
{
    list.first = nullptr;
    list.last = nullptr;
}

void DestroyUserList(UserList &list)
{
    UserAddress removed_user = nullptr;

    while (!IsUserListEmpty(list))
    {
        RemoveUserFirst(list, removed_user);
        DestroyPlayer(removed_user->player);
        DestroySongTree(removed_user->playlist);
        DestroyUserElement(list, removed_user);
    }
}

bool IsUserListEmpty(UserList list)
{
    return list.first == nullptr && list.last == nullptr;
}

UserAddress CreateUserElement(UserInfotype info)
{
    UserAddress new_user = new UserElement;
    new_user->info = std::move(info);
    new_user->next = nullptr;
    new_user->prev = nullptr;

    CreateSongTree(new_user->playlist);
    CreatePlayer(new_user->player);

    return new_user;
}

void DestroyUserElement(UserList list, UserAddress &user)
{
    if (user == nullptr)
    {
        return;
    }

    if (IsUserExist(list, user->info.username))
    {
        ThrowException("DestroyUserElement", "Pengguna masih berada di dalam daftar.");
    }

    delete user;
    user = nullptr;
}

UserAddress SearchUser(UserList list, std::string_view username)
{
    UserAddress current = list.first;

    while (current != nullptr && current->info.username != username)
    {
        current = current->next;
    }

    return current;
}

bool IsUserExist(UserList list, std::string_view username)
{
    return SearchUser(list, username) != nullptr;
}

void InsertUserFirst(UserList &list, UserAddress user)
{
    if (user == nullptr)
    {
        ThrowException("InsertUserFirst", "Elemen pengguna tidak boleh kosong.");
    }

    user->prev = nullptr;
    user->next = list.first;

    if (list.first == nullptr)
    {
        list.last = user;
    }
    else
    {
        list.first->prev = user;
    }

    list.first = user;
}

void InsertUserLast(UserList &list, UserAddress user)
{
    if (user == nullptr)
    {
        ThrowException("InsertUserLast", "Elemen pengguna tidak boleh kosong.");
    }

    user->next = nullptr;
    user->prev = list.last;

    if (list.last == nullptr)
    {
        list.first = user;
    }
    else
    {
        list.last->next = user;
    }

    list.last = user;
}

void InsertUserAfter(UserList &list, UserAddress &target_user, UserAddress user)
{
    if (target_user == nullptr)
    {
        ThrowException("InsertUserAfter", "Elemen target tidak boleh kosong.");
    }

    if (!IsUserExist(list, target_user->info.username))
    {
        ThrowException("InsertUserAfter", "Elemen target bukan bagian dari daftar pengguna.");
    }

    if (user == nullptr)
    {
        ThrowException("InsertUserAfter", "Elemen pengguna baru tidak boleh kosong.");
    }

    user->prev = target_user;
    user->next = target_user->next;
    target_user->next = user;

    if (user->next == nullptr)
    {
        list.last = user;
    }
    else
    {
        user->next->prev = user;
    }
}

void RemoveUserFirst(UserList &list, UserAddress &removed_user)
{
    if (IsUserListEmpty(list))
    {
        ThrowException("RemoveUserFirst", "Tidak dapat menghapus pengguna dari daftar kosong.");
    }

    removed_user = list.first;
    list.first = list.first->next;
    removed_user->next = nullptr;

    if (list.first == nullptr)
    {
        list.last = nullptr;
    }
    else
    {
        list.first->prev = nullptr;
    }

    removed_user->prev = nullptr;
}

void RemoveUserLast(UserList &list, UserAddress &removed_user)
{
    if (IsUserListEmpty(list))
    {
        ThrowException("RemoveUserLast", "Tidak dapat menghapus pengguna dari daftar kosong.");
    }

    removed_user = list.last;
    list.last = list.last->prev;
    removed_user->prev = nullptr;

    if (list.last == nullptr)
    {
        list.first = nullptr;
    }
    else
    {
        list.last->next = nullptr;
    }

    removed_user->next = nullptr;
}

void RemoveUserAfter(UserList &list, UserAddress &target_user, UserAddress &removed_user)
{
    if (IsUserListEmpty(list))
    {
        ThrowException("RemoveUserAfter", "Daftar pengguna masih kosong.");
    }

    if (target_user == nullptr)
    {
        ThrowException("RemoveUserAfter", "Elemen target tidak boleh kosong.");
    }

    if (!IsUserExist(list, target_user->info.username))
    {
        ThrowException("RemoveUserAfter", "Elemen target bukan bagian dari daftar pengguna.");
    }

    if (target_user->next == nullptr)
    {
        ThrowException("RemoveUserAfter", "Elemen target tidak memiliki elemen setelahnya.");
    }

    removed_user = target_user->next;
    target_user->next = removed_user->next;

    if (target_user->next == nullptr)
    {
        list.last = target_user;
    }
    else
    {
        target_user->next->prev = target_user;
    }

    removed_user->next = nullptr;
    removed_user->prev = nullptr;
}

void AddUserPlaylist(UserList &list, SongAddress song_root,
                     std::string_view username, std::string_view id)
{
    UserAddress user = SearchUser(list, username);

    if (user == nullptr)
    {
        ThrowException("AddUserPlaylist", "Pengguna '" + std::string(username) + "' tidak ditemukan.");
    }

    SongAddress song = SearchSong(song_root, id);

    if (song == nullptr)
    {
        ThrowException("AddUserPlaylist", "Lagu dengan ID '" + std::string(id) + "' tidak ditemukan.");
    }

    if (IsSongExist(user->playlist, id))
    {
        ThrowException("AddUserPlaylist", "Lagu tersebut sudah ada di playlist pengguna.");
    }

    SongAddress playlist_song = CreateSongNode(song->info);
    InsertSong(user->playlist, playlist_song);
}

void RemoveUserPlaylist(UserList &list, std::string_view username, std::string_view id)
{
    UserAddress user = SearchUser(list, username);

    if (user == nullptr)
    {
        ThrowException("RemoveUserPlaylist", "Pengguna '" + std::string(username) + "' tidak ditemukan.");
    }

    if (!IsSongExist(user->playlist, id))
    {
        ThrowException("RemoveUserPlaylist", "Lagu tidak ditemukan di playlist pengguna.");
    }

    SongAddress removed_song = nullptr;
    RemoveSong(user->playlist, removed_song, id);
    DestroySongNode(user->playlist, removed_song);
}

void LoadUserListToQueue(const UserList &list, Queue &queue)
{
    UserAddress current = list.first;

    while (current != nullptr)
    {
        Enqueue(queue, CreateQueueElement(static_cast<QueueInfotype>(current)));
        current = current->next;
    }
}

Player &GetUserPlayer(const UserList &list, std::string_view username)
{
    UserAddress user = SearchUser(list, username);

    if (user == nullptr)
    {
        ThrowException("GetUserPlayer", "Pengguna '" + std::string(username) + "' tidak ditemukan.");
    }

    return user->player;
}
