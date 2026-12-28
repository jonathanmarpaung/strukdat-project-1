#ifndef SONG_H
#define SONG_H

#include <string>

typedef struct SongNode *SongAddress;
typedef SongAddress SongBinTree;

struct SongInfotype
{
    std::string id;
    std::string title;
    std::string artist;
    int duration;
};

struct SongNode
{
    SongInfotype info;
    SongAddress left;
    SongAddress right;
};

void createSongBinTree(SongBinTree &song_root);

SongAddress createSongNode(std::string id, std::string title, std::string artist, int duration);

SongAddress findSong(SongBinTree song_root, std::string song_id);

void insertSong(SongBinTree &song_root, SongAddress song);

void removeSong(SongBinTree &song_root, std::string song_id);

void printSongNode(SongBinTree song_root);

void printSongBinTree(SongBinTree song_root);

#endif // SONG_H
