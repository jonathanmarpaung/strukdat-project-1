#include "app.h"
#include "user.h"
#include "song.h"
#include "genre.h"
#include "player.h"
#include "stack.h"
#include "menu.h"

#include <exception>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <stdexcept>

Menu menu;
UserList user_list;
GenreList genre_list;
SongAddress song_root = nullptr;
bool running = false;

std::string readInput(const std::string &prompt) {
    std::string input;

    std::cout << prompt;

    if (!std::getline(std::cin, input)) {
        running = false;
        return "";
    }

    return input;
}

int readPositiveInt(const std::string &prompt) {
    std::string input = readInput(prompt);

    if (!running) {
        return 0;
    }

    std::size_t position = 0;
    int value = 0;

    try {
        value = std::stoi(input, &position);
    } catch (...) {
        throw std::runtime_error("Masukkan angka yang valid.");
    }

    if (position != input.length() || value <= 0) {
        throw std::runtime_error("Angka harus lebih besar dari 0.");
    }

    return value;
}

std::string durationText(int seconds) {
    std::ostringstream output;

    output << std::setfill('0')
           << std::setw(2) << seconds / 60
           << ':'
           << std::setw(2) << seconds % 60;

    return output.str();
}

void printSong(SongAddress song) {
    if (song == nullptr) {
        return;
    }

    SongAddress original_song = SearchSong(song_root, song->info.id);

    SongAddress genre_source =
        original_song != nullptr ? original_song : song;

    std::cout << '[' << song->info.id << "] "
              << song->info.title << " - "
              << song->info.artist << " ("
              << durationText(song->info.duration) << ")\n";

    std::cout << "    Genre: ";

    GenreAddress genre = genre_source->genres.first;

    if (genre == nullptr) {
        std::cout << "-";
    }

    while (genre != nullptr) {
        std::cout << genre->info.name;

        genre = genre->next;

        if (genre != nullptr) {
            std::cout << ", ";
        }
    }

    std::cout << '\n';
}

void printSongTree(SongAddress root) {
    if (root == nullptr) {
        return;
    }

    printSongTree(root->left);
    printSong(root);
    printSongTree(root->right);
}

bool songIsUsedByPlayer(SongAddress song) {
    UserAddress user = user_list.first;

    while (user != nullptr) {
        PlayerAddress queued = user->player.queue.first;

        while (queued != nullptr) {
            if (queued->song == song) {
                return true;
            }

            queued = queued->next;
        }

        StackAddress history = user->player.history.top;

        while (history != nullptr) {
            if (static_cast<SongAddress>(history->info) == song) {
                return true;
            }

            history = history->next;
        }

        user = user->next;
    }

    return false;
}

// SONG

void showSongs() {
    std::cout << "\n=== KATALOG LAGU ===\n";

    if (song_root == nullptr) {
        std::cout << "Katalog masih kosong.\n";
        return;
    }

    printSongTree(song_root);
}

void addSong() {
    std::cout << "\n=== TAMBAH LAGU ===\n";

    std::string id = readInput("ID lagu: ");
    if (!running) return;

    std::string title = readInput("Judul: ");
    if (!running) return;

    std::string artist = readInput("Artis: ");
    if (!running) return;

    int duration = readPositiveInt("Durasi (detik): ");
    if (!running) return;

    if (IsSongExist(song_root, id)) {
        throw std::runtime_error("ID lagu sudah digunakan.");
    }

    InsertSong(
        song_root,
        CreateSongNode({id, title, artist, duration})
    );

    std::cout << "Lagu berhasil ditambahkan.\n";
}

void removeSong() {
    std::cout << "\n=== HAPUS LAGU ===\n";

    std::string id = readInput("ID lagu: ");
    if (!running) return;

    SongAddress song = SearchSong(song_root, id);

    if (song == nullptr) {
        throw std::runtime_error("Lagu tidak ditemukan.");
    }

    if (songIsUsedByPlayer(song)) {
        throw std::runtime_error(
            "Lagu masih digunakan dalam antrean atau riwayat pemutaran."
        );
    }

    SongAddress removed_song = nullptr;

    RemoveSong(song_root, removed_song, id);
    DestroySongNode(song_root, removed_song);

    std::cout << "Lagu berhasil dihapus.\n";
}

// GENRE

void showGenres() {
    std::cout << "\n=== DAFTAR GENRE ===\n";

    if (IsGenreListEmpty(genre_list)) {
        std::cout << "Belum ada genre.\n";
        return;
    }

    int number = 1;

    GenreAddress genre = genre_list.first;

    while (genre != nullptr) {
        std::cout << number++ << ". ["
                  << genre->info.id << "] "
                  << genre->info.name << '\n';

        genre = genre->next;
    }
}

void addGenre() {
    std::cout << "\n=== TAMBAH GENRE ===\n";

    std::string id = readInput("ID genre: ");
    if (!running) return;

    std::string name = readInput("Nama genre: ");
    if (!running) return;

    if (IsGenreExist(genre_list, id)) {
        throw std::runtime_error("ID genre sudah digunakan.");
    }

    InsertGenreLast(
        genre_list,
        CreateGenreElement({id, name})
    );

    std::cout << "Genre berhasil ditambahkan.\n";
}

void addGenreToSong() {
    std::cout << "\n=== HUBUNGKAN GENRE KE LAGU ===\n";

    std::string song_id = readInput("ID lagu: ");
    if (!running) return;

    std::string genre_id = readInput("ID genre: ");
    if (!running) return;

    AddSongGenre(
        song_root,
        genre_list,
        song_id,
        genre_id
    );

    std::cout << "Genre berhasil dihubungkan.\n";
}

void removeGenreFromSong() {
    std::cout << "\n=== LEPASKAN GENRE DARI LAGU ===\n";

    std::string song_id = readInput("ID lagu: ");
    if (!running) return;

    std::string genre_id = readInput("ID genre: ");
    if (!running) return;

    RemoveSongGenre(
        song_root,
        song_id,
        genre_id
    );

    std::cout << "Genre berhasil dilepaskan.\n";
}

// USER

void showUsers() {
    std::cout << "\n=== DAFTAR PENGGUNA ===\n";

    if (IsUserListEmpty(user_list)) {
        std::cout << "Belum ada pengguna.\n";
        return;
    }

    int number = 1;

    UserAddress user = user_list.first;

    while (user != nullptr) {
        std::cout << number++ << ". "
                  << user->info.username << " - "
                  << user->info.fullname << '\n';

        user = user->next;
    }
}

void addUser() {
    std::cout << "\n=== TAMBAH PENGGUNA ===\n";

    std::string username = readInput("Username: ");
    if (!running) return;

    std::string fullname = readInput("Nama lengkap: ");
    if (!running) return;

    if (IsUserExist(user_list, username)) {
        throw std::runtime_error("Username sudah digunakan.");
    }

    InsertUserLast(
        user_list,
        CreateUserElement({username, fullname})
    );

    std::cout << "Pengguna berhasil ditambahkan.\n";
}

void removeUser() {
    std::cout << "\n=== HAPUS PENGGUNA ===\n";

    std::string username = readInput("Username: ");
    if (!running) return;

    UserAddress target = SearchUser(user_list, username);

    if (target == nullptr) {
        throw std::runtime_error("Pengguna tidak ditemukan.");
    }

    UserAddress removed_user = nullptr;

    if (target == user_list.first) {
        RemoveUserFirst(user_list, removed_user);
    } else if (target == user_list.last) {
        RemoveUserLast(user_list, removed_user);
    } else {
        UserAddress previous = user_list.first;

        while (previous != nullptr && previous->next != target) {
            previous = previous->next;
        }

        RemoveUserAfter(user_list, previous, removed_user);
    }

    DestroyPlayer(removed_user->player);
    DestroySongTree(removed_user->playlist);
    DestroyUserElement(user_list, removed_user);

    std::cout << "Pengguna berhasil dihapus.\n";
}

// PLAYLIST

void addSongToPlaylist() {
    std::cout << "\n=== TAMBAH LAGU KE PLAYLIST ===\n";

    std::string username = readInput("Username: ");
    if (!running) return;

    std::string song_id = readInput("ID lagu: ");
    if (!running) return;

    AddUserPlaylist(
        user_list,
        song_root,
        username,
        song_id
    );

    std::cout << "Lagu berhasil dimasukkan ke playlist.\n";
}

void removeSongFromPlaylist() {
    std::cout << "\n=== HAPUS LAGU DARI PLAYLIST ===\n";

    std::string username = readInput("Username: ");
    if (!running) return;

    std::string song_id = readInput("ID lagu: ");
    if (!running) return;

    RemoveUserPlaylist(
        user_list,
        username,
        song_id
    );

    std::cout << "Lagu berhasil dihapus dari playlist.\n";
}

void showPlaylist() {
    std::cout << "\n=== LIHAT PLAYLIST ===\n";

    std::string username = readInput("Username: ");
    if (!running) return;

    UserAddress user = SearchUser(user_list, username);

    if (user == nullptr) {
        throw std::runtime_error("Pengguna tidak ditemukan.");
    }

    std::cout << "Playlist milik "
              << user->info.fullname << ":\n";

    if (user->playlist == nullptr) {
        std::cout << "Playlist masih kosong.\n";
        return;
    }

    printSongTree(user->playlist);
}

// PLAYER

void addSongToQueue() {
    std::cout << "\n=== TAMBAH LAGU KE ANTREAN ===\n";

    std::string username = readInput("Username: ");
    if (!running) return;

    std::string song_id = readInput("ID lagu: ");
    if (!running) return;

    UserAddress user = SearchUser(user_list, username);

    if (user == nullptr) {
        throw std::runtime_error("Pengguna tidak ditemukan.");
    }

    SongAddress song = SearchSong(song_root, song_id);

    if (song == nullptr) {
        throw std::runtime_error("Lagu tidak ditemukan.");
    }

    PushPlayerQueue(user->player, song);

    std::cout << "Lagu berhasil dimasukkan ke antrean.\n";
}

void showQueue() {
    std::cout << "\n=== ANTREAN PEMUTAR ===\n";

    std::string username = readInput("Username: ");
    if (!running) return;

    UserAddress user = SearchUser(user_list, username);

    if (user == nullptr) {
        throw std::runtime_error("Pengguna tidak ditemukan.");
    }

    PlayerAddress item = user->player.queue.first;

    if (item == nullptr) {
        std::cout << "Antrean masih kosong.\n";
        return;
    }

    int number = 1;

    while (item != nullptr) {
        std::cout << number++ << ". ";

        printSong(item->song);

        item = item->next;
    }

    std::cout << "Total durasi: "
              << durationText(CountDurationPlayer(user->player))
              << '\n';
}

void playNextSong() {
    std::cout << "\n=== PUTAR LAGU BERIKUTNYA ===\n";

    std::string username = readInput("Username: ");
    if (!running) return;

    UserAddress user = SearchUser(user_list, username);

    if (user == nullptr) {
        throw std::runtime_error("Pengguna tidak ditemukan.");
    }

    if (IsPlayerQueueEmpty(user->player)) {
        std::cout << "Antrean masih kosong.\n";
        return;
    }

    SongAddress song = TopPlayerQueue(user->player)->song;

    PlayPlayerQueue(user->player);

    std::cout << "Sedang diputar: "
              << song->info.title << " - "
              << song->info.artist << '\n';
}

void showHistory() {
    std::cout << "\n=== RIWAYAT PEMUTARAN ===\n";

    std::string username = readInput("Username: ");
    if (!running) return;

    UserAddress user = SearchUser(user_list, username);

    if (user == nullptr) {
        throw std::runtime_error("Pengguna tidak ditemukan.");
    }

    StackAddress history = user->player.history.top;

    if (history == nullptr) {
        std::cout << "Belum ada riwayat pemutaran.\n";
        return;
    }

    int number = 1;

    while (history != nullptr) {
        std::cout << number++ << ". ";

        printSong(static_cast<SongAddress>(history->info));

        history = history->next;
    }
}

void showQueueDuration() {
    std::cout << "\n=== TOTAL DURASI ANTREAN ===\n";

    std::string username = readInput("Username: ");
    if (!running) return;

    UserAddress user = SearchUser(user_list, username);

    if (user == nullptr) {
        throw std::runtime_error("Pengguna tidak ditemukan.");
    }

    std::cout << "Total durasi antrean: "
              << durationText(CountDurationPlayer(user->player))
              << '\n';
}

// DATA PERCOBAAN

void loadInitialData() {
    // GENRE

    InsertGenreLast(genre_list, CreateGenreElement({"G01", "Pop"}));
    InsertGenreLast(genre_list, CreateGenreElement({"G02", "Rock"}));
    InsertGenreLast(genre_list, CreateGenreElement({"G03", "Indie"}));
    InsertGenreLast(genre_list, CreateGenreElement({"G04", "R&B"}));
    InsertGenreLast(genre_list, CreateGenreElement({"G05", "Soundtrack"}));

    // LAGU

    InsertSong(song_root, CreateSongNode({
        "S004", "Nanti Kita Seperti Ini", "Batas Senja", 223
    }));

    InsertSong(song_root, CreateSongNode({
        "S002", "Komang", "Raim Laode", 223
    }));

    InsertSong(song_root, CreateSongNode({
        "S006", "Bohemian Rhapsody", "Queen", 354
    }));

    InsertSong(song_root, CreateSongNode({
        "S001", "Hati-Hati di Jalan", "Tulus", 241
    }));

    InsertSong(song_root, CreateSongNode({
        "S003", "Laskar Pelangi", "Nidji", 237
    }));

    InsertSong(song_root, CreateSongNode({
        "S005", "Blinding Lights", "The Weeknd", 200
    }));

    InsertSong(song_root, CreateSongNode({
        "S007", "Levitating", "Dua Lipa", 203
    }));

    InsertSong(song_root, CreateSongNode({
        "S008", "Numb", "Linkin Park", 185
    }));

    // HUBUNGKAN GENRE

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

    // USER

    InsertUserLast(user_list, CreateUserElement({
        "dimas", "Dimas Pratama"
    }));

    InsertUserLast(user_list, CreateUserElement({
        "alya", "Alya Putri"
    }));

    InsertUserLast(user_list, CreateUserElement({
        "bima", "Bima Saputra"
    }));

    // PLAYLIST

    AddUserPlaylist(user_list, song_root, "dimas", "S001");
    AddUserPlaylist(user_list, song_root, "dimas", "S002");
    AddUserPlaylist(user_list, song_root, "dimas", "S005");

    AddUserPlaylist(user_list, song_root, "alya", "S002");
    AddUserPlaylist(user_list, song_root, "alya", "S004");
    AddUserPlaylist(user_list, song_root, "alya", "S007");

    AddUserPlaylist(user_list, song_root, "bima", "S003");
    AddUserPlaylist(user_list, song_root, "bima", "S006");
    AddUserPlaylist(user_list, song_root, "bima", "S008");

    // ANTREAN AWAL DIMAS

    UserAddress dimas = SearchUser(user_list, "dimas");

    PushPlayerQueue(
        dimas->player,
        SearchSong(song_root, "S005")
    );

    PushPlayerQueue(
        dimas->player,
        SearchSong(song_root, "S007")
    );
}

// APPLICATION

bool running;

void AppInit() {
    CreateMenu(menu);
    CreateUserList(user_list);
    CreateSongTree(song_root);
    CreateGenreList(genre_list);
}

<<<<<<< HEAD
    loadInitialData();

    running = true;
=======
void AppSetup() {
    running = true;

    AddMenuItem(menu, CreateMenuItem({"1", "Insert user", [&]() {
        std::string username, fullname;

        std::cout << "\nForm Insert User" << std::endl;

        std::cout << "Enter username: ";
        std::getline(std::cin >> std::ws, username);

        std::cout << "Enter fullname: ";
        std::getline(std::cin >> std::ws, fullname);

        if (IsUserExist(user_list, username)) {
            throw std::runtime_error("Username '" + username + "' has been used!");
        }

        InsertUserLast(user_list, CreateUserElement({
            .username = std::move(username),
            .fullname = std::move(fullname)
        }));
    }}));

    AddMenuItem(menu, CreateMenuItem({"2", "Show users", [&]() {
        Stack stack;
        CreateStack(stack);
        LoadUserListToStack(user_list, stack);

        std::cout << "\nShowing Users" << std::endl;

        while (!IsStackEmpty(stack)) {
            UserAddress user = static_cast<UserAddress>(TopStack(stack));
            PopStack(stack);

            std::cout << "Username: " << user->info.username << std::endl;
            std::cout << "Fullname: " << user->info.fullname << std::endl;

            if (!IsStackEmpty(stack)) {
                std::cout << std::endl;
            }
        }

        DestroyStack(stack);
    }}));

    AddMenuItem(menu, CreateMenuItem({"3", "exit", [&]() {
        running = false;
    }}));
>>>>>>> a835d034ee3d5ac19ba5c5a411b0fea17a32916e
}

void AppRun() {
    while (running) {
<<<<<<< HEAD
        std::cout << "\n==========================================\n";
        std::cout << "     MUSIC STREAMING PLAYLIST SYSTEM\n";
        std::cout << "==========================================\n";

        std::cout << " 1. Tampilkan katalog lagu\n";
        std::cout << " 2. Tambah lagu\n";
        std::cout << " 3. Hapus lagu\n";
        std::cout << " 4. Tampilkan genre\n";
        std::cout << " 5. Tambah genre\n";
        std::cout << " 6. Hubungkan genre ke lagu\n";
        std::cout << " 7. Lepaskan genre dari lagu\n";
        std::cout << " 8. Tampilkan pengguna\n";
        std::cout << " 9. Tambah pengguna\n";
        std::cout << "10. Hapus pengguna\n";
        std::cout << "11. Tambah lagu ke playlist\n";
        std::cout << "12. Hapus lagu dari playlist\n";
        std::cout << "13. Tampilkan playlist pengguna\n";
        std::cout << "14. Tambah lagu ke antrean\n";
        std::cout << "15. Tampilkan antrean\n";
        std::cout << "16. Putar lagu berikutnya\n";
        std::cout << "17. Tampilkan riwayat pemutaran\n";
        std::cout << "18. Hitung durasi antrean\n";
        std::cout << " 0. Keluar\n";

        std::string choice = readInput("Pilih menu: ");

        if (!running) {
            break;
        }

        try {
            if (choice == "1") {
                showSongs();
            } else if (choice == "2") {
                addSong();
            } else if (choice == "3") {
                removeSong();
            } else if (choice == "4") {
                showGenres();
            } else if (choice == "5") {
                addGenre();
            } else if (choice == "6") {
                addGenreToSong();
            } else if (choice == "7") {
                removeGenreFromSong();
            } else if (choice == "8") {
                showUsers();
            } else if (choice == "9") {
                addUser();
            } else if (choice == "10") {
                removeUser();
            } else if (choice == "11") {
                addSongToPlaylist();
            } else if (choice == "12") {
                removeSongFromPlaylist();
            } else if (choice == "13") {
                showPlaylist();
            } else if (choice == "14") {
                addSongToQueue();
            } else if (choice == "15") {
                showQueue();
            } else if (choice == "16") {
                playNextSong();
            } else if (choice == "17") {
                showHistory();
            } else if (choice == "18") {
                showQueueDuration();
            } else if (choice == "0") {
                running = false;
            } else {
                std::cout << "Pilihan tidak tersedia.\n";
            }
        } catch (const std::exception &error) {
            std::cout << "[ERROR] " << error.what() << '\n';
        }
=======
        try {
            DisplayMenu(menu);

            std::string choice;
            std::cout << "Choose menu: ";
            std::getline(std::cin >> std::ws, choice);

            SelectMenuItem(menu, choice);
        } catch (std::exception &e) {
            std::cerr << e.what() << std::endl;
        }

        std::cout << std::endl;
>>>>>>> a835d034ee3d5ac19ba5c5a411b0fea17a32916e
    }
}

void AppQuit() {
    DestroyUserList(user_list);
<<<<<<< HEAD
    DestroySongTree(song_root);
    DestroyGenreList(genre_list);

    running = false;
}
=======
    DestroyMenu(menu);
}
>>>>>>> a835d034ee3d5ac19ba5c5a411b0fea17a32916e
