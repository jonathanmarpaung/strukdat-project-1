#include "app.h"
#include "user.h"
#include "song.h"
#include "genre.h"
#include "player.h"
#include "queue.h"
#include "exception.h"
#include "utils.h"

#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>

UserList user_list;
GenreList genre_list;
SongAddress song_root = nullptr;
ExceptionStack exception_stack;
bool running = false;

std::string readInput(const std::string &prompt)
{
    std::string input;

    std::cout << prompt;

    if (!std::getline(std::cin, input))
    {
        running = false;
        return "";
    }

    return TrimText(input);
}

std::string readRequiredInput(const std::string &prompt, const std::string &source)
{
    std::string input = readInput(prompt);

    if (!running)
    {
        return "";
    }

    if (input.empty())
    {
        ThrowException(source, "Input tidak boleh kosong.");
    }

    return input;
}

int readPositiveInt(const std::string &prompt)
{
    std::string input = readInput(prompt);

    if (!running)
    {
        return 0;
    }

    int value = 0;

    if (!StringToInt(input, value))
    {
        ThrowException("readPositiveInt", "Masukkan bilangan bulat yang valid.");
    }

    if (value <= 0)
    {
        ThrowException("readPositiveInt", "Angka harus lebih besar dari 0.");
    }

    return value;
}

std::string durationText(int seconds)
{
    std::ostringstream output;

    output << std::setfill('0')
           << std::setw(2) << seconds / 60
           << ':'
           << std::setw(2) << seconds % 60;

    return output.str();
}

void printSong(SongAddress song)
{
    if (song == nullptr)
    {
        return;
    }

    SongAddress original_song = SearchSong(song_root, song->info.id);
    SongAddress genre_source = original_song != nullptr ? original_song : song;

    std::cout << '[' << song->info.id << "] "
              << song->info.title << " - "
              << song->info.artist << " ("
              << durationText(song->info.duration) << ")\n";
    std::cout << "    Genre: ";

    GenreAddress genre = genre_source->genres.first;

    if (genre == nullptr)
    {
        std::cout << '-';
    }

    while (genre != nullptr)
    {
        std::cout << genre->info.name;
        genre = genre->next;

        if (genre != nullptr)
        {
            std::cout << ", ";
        }
    }

    std::cout << '\n';
}

bool songIsUsedByPlayer(SongAddress song)
{
    UserAddress user = user_list.first;

    while (user != nullptr)
    {
        PlayerAddress queued_song = user->player.queue.first;

        while (queued_song != nullptr)
        {
            if (queued_song->song == song)
            {
                return true;
            }

            queued_song = queued_song->next;
        }

        StackAddress history = user->player.history.top;

        while (history != nullptr)
        {
            if (static_cast<SongAddress>(history->info) == song)
            {
                return true;
            }

            history = history->next;
        }

        user = user->next;
    }

    return false;
}

bool genreIsUsedInSongTree(SongAddress root, std::string_view genre_id)
{
    if (root == nullptr)
    {
        return false;
    }

    if (IsGenreExist(root->genres, genre_id))
    {
        return true;
    }

    return genreIsUsedInSongTree(root->left, genre_id)
        || genreIsUsedInSongTree(root->right, genre_id);
}

void printMenuBox(const std::string &title, const std::string options[], int option_count)
{
    const int width = 68;

    std::cout << '\n' << "╔";
    for (int index = 0; index < width; index++)
    {
        std::cout << "═";
    }
    std::cout << "╗\n";

    std::cout << "║  " << title;
    int title_padding = width - static_cast<int>(title.size()) - 2;
    for (int index = 0; index < title_padding; index++)
    {
        std::cout << ' ';
    }
    std::cout << "║\n";

    std::cout << "╠";
    for (int index = 0; index < width; index++)
    {
        std::cout << "═";
    }
    std::cout << "╣\n";

    for (int index = 0; index < option_count; index++)
    {
        const std::string &option = options[index];
        std::cout << "║  " << option;

        int padding = width - static_cast<int>(option.size()) - 2;
        for (int space = 0; space < padding; space++)
        {
            std::cout << ' ';
        }
        std::cout << "║\n";
    }

    std::cout << "╚";
    for (int index = 0; index < width; index++)
    {
        std::cout << "═";
    }
    std::cout << "╝\n";
}

void showSongs()
{
    Queue songs;
    CreateQueue(songs);
    LoadSongTreeToQueue(song_root, songs);

    std::cout << "\nKATALOG LAGU\n";

    if (IsQueueEmpty(songs))
    {
        std::cout << "Katalog masih kosong.\n";
        return;
    }

    int number = 1;
    QueueInfotype item = nullptr;

    while (!IsQueueEmpty(songs))
    {
        Dequeue(songs, item);
        std::cout << number++ << ". ";
        printSong(static_cast<SongAddress>(item));
    }
}

void searchSongs()
{
    std::string keyword = readRequiredInput("Kata kunci ID/judul/artis: ", "searchSongs");
    if (!running)
    {
        return;
    }

    Queue songs;
    CreateQueue(songs);
    LoadSongTreeToQueue(song_root, songs);

    int found = 0;
    QueueInfotype item = nullptr;

    while (!IsQueueEmpty(songs))
    {
        Dequeue(songs, item);
        SongAddress song = static_cast<SongAddress>(item);

        if (ContainsTextInsensitive(song->info.id, keyword)
            || ContainsTextInsensitive(song->info.title, keyword)
            || ContainsTextInsensitive(song->info.artist, keyword))
        {
            printSong(song);
            found++;
        }
    }

    if (found == 0)
    {
        std::cout << "Lagu yang cocok tidak ditemukan.\n";
    }
    else
    {
        std::cout << "Jumlah hasil: " << found << '\n';
    }
}

void addSong()
{
    std::cout << "\nTAMBAH LAGU\n";

    std::string id = readRequiredInput("ID lagu: ", "addSong");
    if (!running)
    {
        return;
    }

    std::string title = readRequiredInput("Judul: ", "addSong");
    if (!running)
    {
        return;
    }

    std::string artist = readRequiredInput("Artis: ", "addSong");
    if (!running)
    {
        return;
    }

    int duration = readPositiveInt("Durasi (detik): ");
    if (!running)
    {
        return;
    }

    if (IsSongExist(song_root, id))
    {
        ThrowException("addSong", "ID lagu sudah digunakan.");
    }

    InsertSong(song_root, CreateSongNode({id, title, artist, duration}));
    std::cout << "Lagu berhasil ditambahkan.\n";
}

void removeSong()
{
    std::string id = readRequiredInput("ID lagu yang akan dihapus: ", "removeSong");
    if (!running)
    {
        return;
    }

    SongAddress song = SearchSong(song_root, id);

    if (song == nullptr)
    {
        ThrowException("removeSong", "Lagu tidak ditemukan.");
    }

    if (songIsUsedByPlayer(song))
    {
        ThrowException("removeSong", "Lagu masih digunakan dalam antrean atau riwayat pemutaran.");
    }

    SongAddress removed_song = nullptr;
    RemoveSong(song_root, removed_song, id);
    DestroySongNode(song_root, removed_song);

    std::cout << "Lagu berhasil dihapus.\n";
}

void showGenres()
{
    Queue genres;
    CreateQueue(genres);
    LoadGenreListToQueue(genre_list, genres);

    std::cout << "\nDAFTAR GENRE\n";

    if (IsQueueEmpty(genres))
    {
        std::cout << "Belum ada genre.\n";
        return;
    }

    int number = 1;
    QueueInfotype item = nullptr;

    while (!IsQueueEmpty(genres))
    {
        Dequeue(genres, item);
        GenreAddress genre = static_cast<GenreAddress>(item);

        std::cout << number++ << ". [" << genre->info.id << "] "
                  << genre->info.name << '\n';
    }
}

void searchGenres()
{
    std::string keyword = readRequiredInput("Kata kunci ID/nama genre: ", "searchGenres");
    if (!running)
    {
        return;
    }

    Queue genres;
    CreateQueue(genres);
    LoadGenreListToQueue(genre_list, genres);

    int found = 0;
    QueueInfotype item = nullptr;

    while (!IsQueueEmpty(genres))
    {
        Dequeue(genres, item);
        GenreAddress genre = static_cast<GenreAddress>(item);

        if (ContainsTextInsensitive(genre->info.id, keyword)
            || ContainsTextInsensitive(genre->info.name, keyword))
        {
            std::cout << '[' << genre->info.id << "] " << genre->info.name << '\n';
            found++;
        }
    }

    if (found == 0)
    {
        std::cout << "Genre yang cocok tidak ditemukan.\n";
    }
}

void addGenre()
{
    std::string id = readRequiredInput("ID genre: ", "addGenre");
    if (!running)
    {
        return;
    }

    std::string name = readRequiredInput("Nama genre: ", "addGenre");
    if (!running)
    {
        return;
    }

    if (IsGenreExist(genre_list, id))
    {
        ThrowException("addGenre", "ID genre sudah digunakan.");
    }

    InsertGenreLast(genre_list, CreateGenreElement({id, name}));
    std::cout << "Genre berhasil ditambahkan.\n";
}

void removeGenre()
{
    std::string id = readRequiredInput("ID genre yang akan dihapus: ", "removeGenre");
    if (!running)
    {
        return;
    }

    GenreAddress target = SearchGenre(genre_list, id);

    if (target == nullptr)
    {
        ThrowException("removeGenre", "Genre tidak ditemukan.");
    }

    if (genreIsUsedInSongTree(song_root, id))
    {
        ThrowException("removeGenre", "Lepaskan genre dari seluruh lagu sebelum menghapusnya dari katalog.");
    }

    GenreAddress removed_genre = nullptr;

    if (target == genre_list.first)
    {
        RemoveGenreFirst(genre_list, removed_genre);
    }
    else
    {
        GenreAddress previous = genre_list.first;

        while (previous != nullptr && previous->next != target)
        {
            previous = previous->next;
        }

        RemoveGenreAfter(genre_list, previous, removed_genre);
    }

    DestroyGenreElement(genre_list, removed_genre);
    std::cout << "Genre berhasil dihapus.\n";
}

void addGenreToSong()
{
    std::string song_id = readRequiredInput("ID lagu: ", "addGenreToSong");
    if (!running)
    {
        return;
    }

    std::string genre_id = readRequiredInput("ID genre: ", "addGenreToSong");
    if (!running)
    {
        return;
    }

    AddSongGenre(song_root, genre_list, song_id, genre_id);
    std::cout << "Genre berhasil dihubungkan ke lagu.\n";
}

void removeGenreFromSong()
{
    std::string song_id = readRequiredInput("ID lagu: ", "removeGenreFromSong");
    if (!running)
    {
        return;
    }

    std::string genre_id = readRequiredInput("ID genre: ", "removeGenreFromSong");
    if (!running)
    {
        return;
    }

    RemoveSongGenre(song_root, song_id, genre_id);
    std::cout << "Genre berhasil dilepaskan dari lagu.\n";
}

void showUsers()
{
    Queue users;
    CreateQueue(users);
    LoadUserListToQueue(user_list, users);

    std::cout << "\nDAFTAR PENGGUNA\n";

    if (IsQueueEmpty(users))
    {
        std::cout << "Belum ada pengguna.\n";
        return;
    }

    int number = 1;
    QueueInfotype item = nullptr;

    while (!IsQueueEmpty(users))
    {
        Dequeue(users, item);
        UserAddress user = static_cast<UserAddress>(item);

        std::cout << number++ << ". " << user->info.username
                  << " - " << user->info.fullname << '\n';
    }
}

void searchUsers()
{
    std::string keyword = readRequiredInput("Kata kunci username/nama: ", "searchUsers");
    if (!running)
    {
        return;
    }

    Queue users;
    CreateQueue(users);
    LoadUserListToQueue(user_list, users);

    int found = 0;
    QueueInfotype item = nullptr;

    while (!IsQueueEmpty(users))
    {
        Dequeue(users, item);
        UserAddress user = static_cast<UserAddress>(item);

        if (ContainsTextInsensitive(user->info.username, keyword)
            || ContainsTextInsensitive(user->info.fullname, keyword))
        {
            std::cout << user->info.username << " - " << user->info.fullname << '\n';
            found++;
        }
    }

    if (found == 0)
    {
        std::cout << "Pengguna yang cocok tidak ditemukan.\n";
    }
}

void addUser()
{
    std::string username = readRequiredInput("Username: ", "addUser");
    if (!running)
    {
        return;
    }

    std::string fullname = readRequiredInput("Nama lengkap: ", "addUser");
    if (!running)
    {
        return;
    }

    if (IsUserExist(user_list, username))
    {
        ThrowException("addUser", "Username sudah digunakan.");
    }

    InsertUserLast(user_list, CreateUserElement({username, fullname}));
    std::cout << "Pengguna berhasil ditambahkan.\n";
}

void removeUser()
{
    std::string username = readRequiredInput("Username yang akan dihapus: ", "removeUser");
    if (!running)
    {
        return;
    }

    UserAddress target = SearchUser(user_list, username);

    if (target == nullptr)
    {
        ThrowException("removeUser", "Pengguna tidak ditemukan.");
    }

    UserAddress removed_user = nullptr;

    if (target == user_list.first)
    {
        RemoveUserFirst(user_list, removed_user);
    }
    else if (target == user_list.last)
    {
        RemoveUserLast(user_list, removed_user);
    }
    else
    {
        UserAddress previous = user_list.first;

        while (previous != nullptr && previous->next != target)
        {
            previous = previous->next;
        }

        RemoveUserAfter(user_list, previous, removed_user);
    }

    DestroyPlayer(removed_user->player);
    DestroySongTree(removed_user->playlist);
    DestroyUserElement(user_list, removed_user);

    std::cout << "Pengguna berhasil dihapus.\n";
}

UserAddress readExistingUser(const std::string &source)
{
    std::string username = readRequiredInput("Username: ", source);

    if (!running)
    {
        return nullptr;
    }

    UserAddress user = SearchUser(user_list, username);

    if (user == nullptr)
    {
        ThrowException(source, "Pengguna tidak ditemukan.");
    }

    return user;
}

void showPlaylist()
{
    UserAddress user = readExistingUser("showPlaylist");
    if (!running || user == nullptr)
    {
        return;
    }

    Queue playlist;
    CreateQueue(playlist);
    LoadSongTreeToQueue(user->playlist, playlist);

    std::cout << "\nPLAYLIST: " << user->info.fullname << '\n';

    if (IsQueueEmpty(playlist))
    {
        std::cout << "Playlist masih kosong.\n";
        return;
    }

    int number = 1;
    QueueInfotype item = nullptr;

    while (!IsQueueEmpty(playlist))
    {
        Dequeue(playlist, item);
        std::cout << number++ << ". ";
        printSong(static_cast<SongAddress>(item));
    }
}

void searchPlaylist()
{
    UserAddress user = readExistingUser("searchPlaylist");
    if (!running || user == nullptr)
    {
        return;
    }

    std::string keyword = readRequiredInput("Kata kunci ID/judul/artis: ", "searchPlaylist");
    if (!running)
    {
        return;
    }

    Queue playlist;
    CreateQueue(playlist);
    LoadSongTreeToQueue(user->playlist, playlist);

    int found = 0;
    QueueInfotype item = nullptr;

    while (!IsQueueEmpty(playlist))
    {
        Dequeue(playlist, item);
        SongAddress song = static_cast<SongAddress>(item);

        if (ContainsTextInsensitive(song->info.id, keyword)
            || ContainsTextInsensitive(song->info.title, keyword)
            || ContainsTextInsensitive(song->info.artist, keyword))
        {
            printSong(song);
            found++;
        }
    }

    if (found == 0)
    {
        std::cout << "Lagu tidak ditemukan di playlist pengguna.\n";
    }
}

void addSongToPlaylist()
{
    std::string username = readRequiredInput("Username: ", "addSongToPlaylist");
    if (!running)
    {
        return;
    }

    std::string song_id = readRequiredInput("ID lagu: ", "addSongToPlaylist");
    if (!running)
    {
        return;
    }

    AddUserPlaylist(user_list, song_root, username, song_id);
    std::cout << "Lagu berhasil dimasukkan ke playlist.\n";
}

void removeSongFromPlaylist()
{
    std::string username = readRequiredInput("Username: ", "removeSongFromPlaylist");
    if (!running)
    {
        return;
    }

    std::string song_id = readRequiredInput("ID lagu: ", "removeSongFromPlaylist");
    if (!running)
    {
        return;
    }

    RemoveUserPlaylist(user_list, username, song_id);
    std::cout << "Lagu berhasil dihapus dari playlist.\n";
}

void addSongToQueue()
{
    std::string username = readRequiredInput("Username: ", "addSongToQueue");
    if (!running)
    {
        return;
    }

    std::string song_id = readRequiredInput("ID lagu: ", "addSongToQueue");
    if (!running)
    {
        return;
    }

    UserAddress user = SearchUser(user_list, username);

    if (user == nullptr)
    {
        ThrowException("addSongToQueue", "Pengguna tidak ditemukan.");
    }

    SongAddress song = SearchSong(song_root, song_id);

    if (song == nullptr)
    {
        ThrowException("addSongToQueue", "Lagu tidak ditemukan.");
    }

    PushPlayerQueue(user->player, song);
    std::cout << "Lagu berhasil dimasukkan ke antrean.\n";
}

void showQueue()
{
    UserAddress user = readExistingUser("showQueue");
    if (!running || user == nullptr)
    {
        return;
    }

    std::cout << "\nANTREAN PEMUTAR: " << user->info.fullname << '\n';

    PlayerAddress item = user->player.queue.first;

    if (item == nullptr)
    {
        std::cout << "Antrean masih kosong.\n";
        return;
    }

    int number = 1;

    while (item != nullptr)
    {
        std::cout << number++ << ". ";
        printSong(item->song);
        item = item->next;
    }

    std::cout << "Total durasi: "
              << durationText(CountDurationPlayer(user->player)) << '\n';
}

void searchQueue()
{
    UserAddress user = readExistingUser("searchQueue");
    if (!running || user == nullptr)
    {
        return;
    }

    std::string keyword = readRequiredInput("Kata kunci ID/judul/artis: ", "searchQueue");
    if (!running)
    {
        return;
    }

    PlayerAddress item = user->player.queue.first;
    int found = 0;

    while (item != nullptr)
    {
        SongAddress song = item->song;

        if (ContainsTextInsensitive(song->info.id, keyword)
            || ContainsTextInsensitive(song->info.title, keyword)
            || ContainsTextInsensitive(song->info.artist, keyword))
        {
            printSong(song);
            found++;
        }

        item = item->next;
    }

    if (found == 0)
    {
        std::cout << "Lagu tidak ditemukan di antrean.\n";
    }
}

void removeSongFromQueue()
{
    UserAddress user = readExistingUser("removeSongFromQueue");
    if (!running || user == nullptr)
    {
        return;
    }

    std::string song_id = readRequiredInput("ID lagu yang akan dikeluarkan: ", "removeSongFromQueue");
    if (!running)
    {
        return;
    }

    RemovePlayerQueue(user->player, song_id);
    std::cout << "Lagu berhasil dikeluarkan dari antrean.\n";
}

void playNextSong()
{
    UserAddress user = readExistingUser("playNextSong");
    if (!running || user == nullptr)
    {
        return;
    }

    if (IsPlayerQueueEmpty(user->player))
    {
        std::cout << "Antrean masih kosong.\n";
        return;
    }

    SongAddress song = TopPlayerQueue(user->player)->song;
    PlayPlayerQueue(user->player);

    std::cout << "Sedang diputar: " << song->info.title
              << " - " << song->info.artist << '\n';
}

void showHistory()
{
    UserAddress user = readExistingUser("showHistory");
    if (!running || user == nullptr)
    {
        return;
    }

    Queue history;
    CreateQueue(history);
    LoadPlayerHistoryToQueue(user->player, history);

    std::cout << "\nRIWAYAT PEMUTARAN: " << user->info.fullname << '\n';

    if (IsQueueEmpty(history))
    {
        std::cout << "Belum ada riwayat pemutaran.\n";
        return;
    }

    int number = 1;
    QueueInfotype item = nullptr;

    while (!IsQueueEmpty(history))
    {
        Dequeue(history, item);
        std::cout << number++ << ". ";
        printSong(static_cast<SongAddress>(item));
    }
}

void searchHistory()
{
    UserAddress user = readExistingUser("searchHistory");
    if (!running || user == nullptr)
    {
        return;
    }

    std::string keyword = readRequiredInput("Kata kunci ID/judul/artis: ", "searchHistory");
    if (!running)
    {
        return;
    }

    Queue history;
    CreateQueue(history);
    LoadPlayerHistoryToQueue(user->player, history);

    int found = 0;
    QueueInfotype item = nullptr;

    while (!IsQueueEmpty(history))
    {
        Dequeue(history, item);
        SongAddress song = static_cast<SongAddress>(item);

        if (ContainsTextInsensitive(song->info.id, keyword)
            || ContainsTextInsensitive(song->info.title, keyword)
            || ContainsTextInsensitive(song->info.artist, keyword))
        {
            printSong(song);
            found++;
        }
    }

    if (found == 0)
    {
        std::cout << "Lagu tidak ditemukan di riwayat pemutaran.\n";
    }
}

void showQueueDuration()
{
    UserAddress user = readExistingUser("showQueueDuration");
    if (!running || user == nullptr)
    {
        return;
    }

    std::cout << "Total durasi antrean: "
              << durationText(CountDurationPlayer(user->player)) << '\n';
}

void showExceptionHistory()
{
    std::cout << "\nRIWAYAT KESALAHAN\n";
    DisplayExceptionStack(exception_stack);
}

void searchExceptionHistory()
{
    std::string keyword = readRequiredInput("Kata kunci sumber/pesan: ", "searchExceptionHistory");
    if (!running)
    {
        return;
    }

    ExceptionAddress current = exception_stack.top;
    int found = 0;

    while (current != nullptr)
    {
        if (ContainsTextInsensitive(current->info.source, keyword)
            || ContainsTextInsensitive(current->info.message, keyword))
        {
            std::cout << '[' << current->info.source << "] "
                      << current->info.message << '\n';
            found++;
        }

        current = current->next;
    }

    if (found == 0)
    {
        std::cout << "Catatan kesalahan yang cocok tidak ditemukan.\n";
    }
}

void loadInitialData()
{
    // Data awal genre.
    InsertGenreLast(genre_list, CreateGenreElement({"G01", "Pop"}));
    InsertGenreLast(genre_list, CreateGenreElement({"G02", "Rock"}));
    InsertGenreLast(genre_list, CreateGenreElement({"G03", "Indie"}));
    InsertGenreLast(genre_list, CreateGenreElement({"G04", "R&B"}));
    InsertGenreLast(genre_list, CreateGenreElement({"G05", "Soundtrack"}));

    // Data awal lagu.
    InsertSong(song_root, CreateSongNode({"S004", "Nanti Kita Seperti Ini", "Batas Senja", 223}));
    InsertSong(song_root, CreateSongNode({"S002", "Komang", "Raim Laode", 223}));
    InsertSong(song_root, CreateSongNode({"S006", "Bohemian Rhapsody", "Queen", 354}));
    InsertSong(song_root, CreateSongNode({"S001", "Hati-Hati di Jalan", "Tulus", 241}));
    InsertSong(song_root, CreateSongNode({"S003", "Laskar Pelangi", "Nidji", 237}));
    InsertSong(song_root, CreateSongNode({"S005", "Blinding Lights", "The Weeknd", 200}));
    InsertSong(song_root, CreateSongNode({"S007", "Levitating", "Dua Lipa", 203}));
    InsertSong(song_root, CreateSongNode({"S008", "Numb", "Linkin Park", 185}));

    // Hubungkan genre ke lagu katalog.
    AddSongGenre(song_root, genre_list, "S001", "G01");
    AddSongGenre(song_root, genre_list, "S001", "G03");
    AddSongGenre(song_root, genre_list, "S002", "G01");
    AddSongGenre(song_root, genre_list, "S002", "G03");
    AddSongGenre(song_root, genre_list, "S003", "G02");
    AddSongGenre(song_root, genre_list, "S003", "G05");
    AddSongGenre(song_root, genre_list, "S004", "G01");
    AddSongGenre(song_root, genre_list, "S004", "G03");
    AddSongGenre(song_root, genre_list, "S005", "G01");
    AddSongGenre(song_root, genre_list, "S005", "G04");
    AddSongGenre(song_root, genre_list, "S006", "G02");
    AddSongGenre(song_root, genre_list, "S007", "G01");
    AddSongGenre(song_root, genre_list, "S007", "G04");
    AddSongGenre(song_root, genre_list, "S008", "G02");

    // Data awal pengguna.
    InsertUserLast(user_list, CreateUserElement({"idhar", "Idhar Krisnayudha"}));
    InsertUserLast(user_list, CreateUserElement({"bumi", "R Bhumi Niscala"}));
    InsertUserLast(user_list, CreateUserElement({"jonathan", "Jonathan Gilbert Marpaung"}));

    // Data awal playlist.
    AddUserPlaylist(user_list, song_root, "idhar", "S001");
    AddUserPlaylist(user_list, song_root, "idhar", "S002");
    AddUserPlaylist(user_list, song_root, "idhar", "S005");
    AddUserPlaylist(user_list, song_root, "bumi", "S002");
    AddUserPlaylist(user_list, song_root, "bumi", "S004");
    AddUserPlaylist(user_list, song_root, "bumi", "S007");
    AddUserPlaylist(user_list, song_root, "jonathan", "S003");
    AddUserPlaylist(user_list, song_root, "jonathan", "S006");
    AddUserPlaylist(user_list, song_root, "jonathan", "S008");

    // Antrean awal pengguna Idhar.
    UserAddress idhar = SearchUser(user_list, "idhar");
    PushPlayerQueue(idhar->player, SearchSong(song_root, "S005"));
    PushPlayerQueue(idhar->player, SearchSong(song_root, "S007"));
}

void runSongMenu()
{
    const std::string options[] = {
        "1. Lihat seluruh katalog lagu",
        "2. Cari lagu",
        "3. Tambah lagu",
        "4. Hapus lagu",
        "5. Hubungkan genre ke lagu",
        "6. Lepaskan genre dari lagu",
        "0. Kembali ke menu utama"
    };

    while (running)
    {
        printMenuBox("KELOLA KATALOG LAGU", options, 7);

        try
        {
            std::string choice = readInput("Pilih menu: ");
            if (!running || choice == "0")
            {
                return;
            }

            if (choice == "1")
            {
                showSongs();
            }
            else if (choice == "2")
            {
                searchSongs();
            }
            else if (choice == "3")
            {
                addSong();
            }
            else if (choice == "4")
            {
                removeSong();
            }
            else if (choice == "5")
            {
                addGenreToSong();
            }
            else if (choice == "6")
            {
                removeGenreFromSong();
            }
            else
            {
                ThrowException("runSongMenu", "Pilihan menu tidak tersedia.");
            }
        }
        catch (const ExceptionInfo &error)
        {
            HandleException(exception_stack, error);
        }
    }
}

void runGenreMenu()
{
    const std::string options[] = {
        "1. Lihat seluruh genre",
        "2. Cari genre",
        "3. Tambah genre",
        "4. Hapus genre",
        "0. Kembali ke menu utama"
    };

    while (running)
    {
        printMenuBox("KELOLA GENRE", options, 5);

        try
        {
            std::string choice = readInput("Pilih menu: ");
            if (!running || choice == "0")
            {
                return;
            }

            if (choice == "1")
            {
                showGenres();
            }
            else if (choice == "2")
            {
                searchGenres();
            }
            else if (choice == "3")
            {
                addGenre();
            }
            else if (choice == "4")
            {
                removeGenre();
            }
            else
            {
                ThrowException("runGenreMenu", "Pilihan menu tidak tersedia.");
            }
        }
        catch (const ExceptionInfo &error)
        {
            HandleException(exception_stack, error);
        }
    }
}

void runUserMenu()
{
    const std::string options[] = {
        "1. Lihat seluruh pengguna",
        "2. Cari pengguna",
        "3. Tambah pengguna",
        "4. Hapus pengguna",
        "0. Kembali ke menu utama"
    };

    while (running)
    {
        printMenuBox("KELOLA PENGGUNA", options, 5);

        try
        {
            std::string choice = readInput("Pilih menu: ");
            if (!running || choice == "0")
            {
                return;
            }

            if (choice == "1")
            {
                showUsers();
            }
            else if (choice == "2")
            {
                searchUsers();
            }
            else if (choice == "3")
            {
                addUser();
            }
            else if (choice == "4")
            {
                removeUser();
            }
            else
            {
                ThrowException("runUserMenu", "Pilihan menu tidak tersedia.");
            }
        }
        catch (const ExceptionInfo &error)
        {
            HandleException(exception_stack, error);
        }
    }
}

void runPlaylistMenu()
{
    const std::string options[] = {
        "1. Lihat playlist pengguna",
        "2. Cari lagu di playlist pengguna",
        "3. Tambah lagu ke playlist",
        "4. Hapus lagu dari playlist",
        "0. Kembali ke menu utama"
    };

    while (running)
    {
        printMenuBox("KELOLA PLAYLIST", options, 5);

        try
        {
            std::string choice = readInput("Pilih menu: ");
            if (!running || choice == "0")
            {
                return;
            }

            if (choice == "1")
            {
                showPlaylist();
            }
            else if (choice == "2")
            {
                searchPlaylist();
            }
            else if (choice == "3")
            {
                addSongToPlaylist();
            }
            else if (choice == "4")
            {
                removeSongFromPlaylist();
            }
            else
            {
                ThrowException("runPlaylistMenu", "Pilihan menu tidak tersedia.");
            }
        }
        catch (const ExceptionInfo &error)
        {
            HandleException(exception_stack, error);
        }
    }
}

void runPlayerMenu()
{
    const std::string options[] = {
        "1. Lihat antrean pemutar",
        "2. Cari lagu di antrean",
        "3. Tambah lagu ke antrean",
        "4. Hapus lagu dari antrean",
        "5. Putar lagu berikutnya",
        "6. Lihat riwayat pemutaran",
        "7. Cari lagu di riwayat",
        "8. Hapus riwayat terbaru",
        "9. Bersihkan seluruh riwayat",
        "10. Hitung durasi antrean",
        "0. Kembali ke menu utama"
    };

    while (running)
    {
        printMenuBox("PEMUTAR DAN ANTREAN", options, 11);

        try
        {
            std::string choice = readInput("Pilih menu: ");
            if (!running || choice == "0")
            {
                return;
            }

            if (choice == "1")
            {
                showQueue();
            }
            else if (choice == "2")
            {
                searchQueue();
            }
            else if (choice == "3")
            {
                addSongToQueue();
            }
            else if (choice == "4")
            {
                removeSongFromQueue();
            }
            else if (choice == "5")
            {
                playNextSong();
            }
            else if (choice == "6")
            {
                showHistory();
            }
            else if (choice == "7")
            {
                searchHistory();
            }
            else if (choice == "8")
            {
                UserAddress user = readExistingUser("runPlayerMenu");
                if (running && user != nullptr)
                {
                    if (IsStackEmpty(user->player.history))
                    {
                        std::cout << "Riwayat masih kosong.\n";
                    }
                    else
                    {
                        PopStack(user->player.history);
                        std::cout << "Riwayat terbaru berhasil dihapus.\n";
                    }
                }
            }
            else if (choice == "9")
            {
                UserAddress user = readExistingUser("runPlayerMenu");
                if (running && user != nullptr)
                {
                    ClearPlayerHistory(user->player);
                    std::cout << "Seluruh riwayat berhasil dibersihkan.\n";
                }
            }
            else if (choice == "10")
            {
                showQueueDuration();
            }
            else
            {
                ThrowException("runPlayerMenu", "Pilihan menu tidak tersedia.");
            }
        }
        catch (const ExceptionInfo &error)
        {
            HandleException(exception_stack, error);
        }
    }
}

void runExceptionMenu()
{
    const std::string options[] = {
        "1. Lihat seluruh riwayat kesalahan",
        "2. Cari riwayat kesalahan",
        "3. Bersihkan riwayat kesalahan",
        "0. Kembali ke menu utama"
    };

    while (running)
    {
        printMenuBox("EXCEPTION HANDLER", options, 4);

        try
        {
            std::string choice = readInput("Pilih menu: ");
            if (!running || choice == "0")
            {
                return;
            }

            if (choice == "1")
            {
                showExceptionHistory();
            }
            else if (choice == "2")
            {
                searchExceptionHistory();
            }
            else if (choice == "3")
            {
                ClearExceptionStack(exception_stack);
                std::cout << "Riwayat kesalahan berhasil dibersihkan.\n";
            }
            else
            {
                ThrowException("runExceptionMenu", "Pilihan menu tidak tersedia.");
            }
        }
        catch (const ExceptionInfo &error)
        {
            HandleException(exception_stack, error);
        }
    }
}

void AppInit()
{
    CreateUserList(user_list);
    CreateSongTree(song_root);
    CreateGenreList(genre_list);
    CreateExceptionStack(exception_stack);

    loadInitialData();
    running = true;
}

void AppRun()
{
    const std::string options[] = {
        "1. Katalog lagu",
        "2. Kelola genre",
        "3. Kelola pengguna",
        "4. Playlist pengguna",
        "5. Pemutar dan antrean",
        "6. Riwayat kesalahan (exception handler)",
        "0. Keluar"
    };

    while (running)
    {
        printMenuBox("MUSIC STREAMING PLAYLIST SYSTEM", options, 7);

        try
        {
            std::string choice = readInput("Pilih menu: ");

            if (!running || choice == "0")
            {
                running = false;
            }
            else if (choice == "1")
            {
                runSongMenu();
            }
            else if (choice == "2")
            {
                runGenreMenu();
            }
            else if (choice == "3")
            {
                runUserMenu();
            }
            else if (choice == "4")
            {
                runPlaylistMenu();
            }
            else if (choice == "5")
            {
                runPlayerMenu();
            }
            else if (choice == "6")
            {
                runExceptionMenu();
            }
            else
            {
                ThrowException("AppRun", "Pilihan menu tidak tersedia.");
            }
        }
        catch (const ExceptionInfo &error)
        {
            HandleException(exception_stack, error);
        }
    }
}

void AppQuit()
{
    DestroyUserList(user_list);
    DestroySongTree(song_root);
    DestroyGenreList(genre_list);
    DestroyExceptionStack(exception_stack);

    running = false;
}
