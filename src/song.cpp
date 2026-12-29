#include "song.h"

void createSongBinTree(SongBinTree &song_root)
{
    song_root = nullptr;
}

SongAddress createSongNode(std::string id, std::string title, std::string artist, int duration)
{
    SongAddress song = new SongNode;
    
    song->info.id = id;
    song->info.title = title;
    song->info.artist = artist;
    song->info.duration = duration;

    song->left = nullptr;
    song->right = nullptr;

    return song;
}

SongAddress findSong(SongBinTree song_root, std::string song_id)
{
    SongAddress song;

    song = nullptr;

    if (song_root != nullptr)
    {
        if (song_id == song_root->info.id)
        {
            song = song_root;
        }
        else if (song_id < song_root->info.id)
        {
            song = findSong(song_root->left, song_id);
        }
        else
        {
            song = findSong(song_root->right, song_id);
        }
    }
    
    return song;
}

void insertSong(SongBinTree &song_root, SongAddress song)
{
    if (song_root == nullptr)
    {
        song_root = song;
    }
    else
    {
        if (song->info.id < song_root->info.id)
        {
            insertSong(song_root->left, song);
        }
        else if (song->info.id > song_root->info.id)
        {
            insertSong(song_root->right, song);
        }
    }
}

SongAddress findMinSongNode(SongBinTree song_root)
{
    SongAddress min_song;

    min_song = song_root;

    if (song_root->left != nullptr) {
        min_song = findMinSongNode(song_root->left);
    }

    return min_song;
}

void removeSong(SongBinTree &song_root, std::string song_id)
{
    SongAddress temp;

    if (song_root != nullptr)
    {
        if (song_id < song_root->info.id)
        {
            removeSong(song_root->left, song_id);
        }
        else if (song_id > song_root->info.id)
        {
            removeSong(song_root->right, song_id);
        }
        else
        {
            if (song_root->left == nullptr && song_root->right == nullptr)
            {
                delete song_root;
                song_root = nullptr;
            }
            else if (song_root->right == nullptr)
            {
                temp = song_root;
                song_root = song_root->left;
                delete temp;
            }
            else if (song_root->left == nullptr)
            {
                temp = song_root;
                song_root = song_root->right;
                delete temp;
            }
            else
            {
                temp = findMinSongNode(song_root->right);
                song_root->info = temp->info;
                removeSong(song_root->right, temp->info.id);
            }
        }
    }
}

void printSongNode(SongBinTree song_root)
{
    int minutes, seconds;

    if (song_root != nullptr)
    {
        printSongNode(song_root->left);
        printf("│ %-8s │ %-24s │ %-20s │ ", song_root->info.id.c_str(), song_root->info.title.c_str(), song_root->info.artist.c_str());
        
        minutes = song_root->info.duration / 60;
        seconds = song_root->info.duration % 60;
        
        printf("%-2d minutes %-2d seconds │\n", minutes, seconds);

        printSongNode(song_root->right);
    }
}

void printSongBinTree(SongBinTree song_root)
{
    printf("┌──────────┬──────────────────────────┬──────────────────────┬───────────────────────┐\n");
    printf("│ %-8s │ %-24s │ %-20s │ %-21s │\n", "ID", "Title", "Artist", "Duration");
    printf("├──────────┼──────────────────────────┼──────────────────────┼───────────────────────┤\n");

    printSongNode(song_root);

    printf("└──────────┴──────────────────────────┴──────────────────────┴───────────────────────┘\n");
}