#ifndef PLAYLISTMANAGER_H
#define PLAYLISTMANAGER_H

#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <fstream>
#include <windows.h>
#include <conio.h>

using namespace std;

struct Surah {
    string name;
    string filePath;
    Surah* next;
    Surah* prev;

    Surah(string n, string path) : name(n), filePath(path), next(nullptr), prev(nullptr) {}
};

struct Playlist {
    string name;
    Surah* head;
    Surah* tail;

    Playlist(string n) : name(n), head(nullptr), tail(nullptr) {}
};

class PlaylistManager {
private:
    vector<Playlist> playlists;

public:
    void addPlaylist(string name);
    void addSurahToPlaylist(string playlistName, string surahName, string filePath);
    void removeSurahFromPlaylist(string playlistName, string surahName);
    void displayAllPlaylists();
    void displaySurahInPlaylist(string playlistName);
    void updatePlaylistOrder(string playlistName);
    void playSurah(Surah* surah);
    void savePlaylistToFile(string playlistName, string fileName);
    void loadPlaylistFromFile(string fileName);
    void removePlaylist(string playlistName);

    vector<Playlist>& getPlaylists();
};

void displayMenu();

#endif // PLAYLISTMANAGER_H
