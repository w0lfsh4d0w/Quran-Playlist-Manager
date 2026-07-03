#include "PlaylistManager.h"
#include <string>
#include <sstream>
#include <iostream>
#include <fstream>
#include <windows.h>
#include <mmsystem.h>

using namespace std;

vector<Playlist>& PlaylistManager::getPlaylists() {
    return playlists;
}

void PlaylistManager::addPlaylist(string name) {
    playlists.push_back(Playlist(name));
}

void PlaylistManager::addSurahToPlaylist(string playlistName, string surahName, string filePath) {
    for (auto& playlist : playlists) {
        if (playlist.name == playlistName) {
            Surah* newSurah = new Surah(surahName, filePath);
            if (!playlist.head) {
                playlist.head = newSurah;
                playlist.tail = newSurah;
            } else {
                playlist.tail->next = newSurah;
                newSurah->prev = playlist.tail;
                playlist.tail = newSurah;
            }
            return;
        }
    }
    cout << "Playlist not found!" << endl;
}

void PlaylistManager::removeSurahFromPlaylist(string playlistName, string surahName) {
    for (auto& playlist : playlists) {
        if (playlist.name == playlistName) {
            Surah* current = playlist.head;
            while (current) {
                if (current->name == surahName) {
                    if (current->prev) {
                        current->prev->next = current->next;
                    } else {
                        playlist.head = current->next;
                    }
                    if (current->next) {
                        current->next->prev = current->prev;
                    } else {
                        playlist.tail = current->prev;
                    }
                    delete current;
                    cout << "Surah removed from playlist." << endl;
                    return;
                }
                current = current->next;
            }
            cout << "Surah not found in playlist!" << endl;
            return;
        }
    }
    cout << "Playlist not found!" << endl;
}

void PlaylistManager::displayAllPlaylists() {
    for (const auto& playlist : playlists) {
        cout << "Playlist: " << playlist.name << endl;
        Surah* current = playlist.head;
        while (current) {
            cout << " - " << current->name << endl;
            current = current->next;
        }
    }
}

void PlaylistManager::displaySurahInPlaylist(string playlistName) {
    for (const auto& playlist : playlists) {
        if (playlist.name == playlistName) {
            cout << "Surahs in Playlist: " << playlist.name << endl;
            Surah* current = playlist.head;
            while (current) {
                cout << " - " << current->name << endl;
                current = current->next;
            }
            return;
        }
    }
    cout << "Playlist not found!" << endl;
}

void PlaylistManager::updatePlaylistOrder(string playlistName) {
    for (auto& playlist : playlists) {
        if (playlist.name == playlistName) {
            vector<Surah*> surahs;
            Surah* current = playlist.head;
            while (current) {
                surahs.push_back(current);
                current = current->next;
            }

            cout << "Enter new order (space-separated Surah names): ";
            cin.ignore();
            string newOrder;
            getline(cin, newOrder);

            stringstream ss(newOrder);
            string surahName;

            playlist.head = playlist.tail = nullptr;

            while (ss >> surahName) {
                for (auto* surah : surahs) {
                    if (surah->name == surahName) {
                        addSurahToPlaylist(playlistName, surah->name, surah->filePath);
                    }
                }
            }
            return;
        }
    }
    cout << "Playlist not found!" << endl;
}

void PlaylistManager::playSurah(Surah* surah) {
    // Convert string to wstring (for wide characters support)
    std::wstring wideFilePath(surah->filePath.begin(), surah->filePath.end());

    // Use PlaySoundW for wide character support (LPCWSTR)
    if (PlaySoundW(wideFilePath.c_str(), NULL, SND_FILENAME | SND_ASYNC)) {
        cout << "Playing: " << surah->name << endl;
        cout << "Press ESC to stop playback." << endl;

        while (true) {
            if (GetAsyncKeyState(VK_ESCAPE)) {
                PlaySoundW(NULL, NULL, 0); // Stop playback
                cout << "Playback stopped." << endl;
                break;
            }
        }
    } else {
        cout << "Error playing file: " << surah->filePath << endl;
    }
}

void PlaylistManager::savePlaylistToFile(string playlistName, string fileName) {
    ofstream outFile(fileName);
    for (const auto& playlist : playlists) {
        if (playlist.name == playlistName) {
            outFile << playlist.name << endl;
            Surah* current = playlist.head;
            while (current) {
                outFile << current->name << "," << current->filePath << endl;
                current = current->next;
            }
            cout << "Playlist saved." << endl;
            return;
        }
    }
    cout << "Playlist not found!" << endl;
}

void PlaylistManager::loadPlaylistFromFile(string fileName) {
    ifstream inFile(fileName);
    if (!inFile) {
        cout << "Unable to open file!" << endl;
        return;
    }

    string line, playlistName;
    if (getline(inFile, playlistName)) {
        addPlaylist(playlistName);
        while (getline(inFile, line)) {
            size_t pos = line.find(',');
            if (pos != string::npos) {
                addSurahToPlaylist(playlistName, line.substr(0, pos), line.substr(pos + 1));
            }
        }
    }
}

void PlaylistManager::removePlaylist(string playlistName) {
    for (auto it = playlists.begin(); it != playlists.end(); ++it) {
        if (it->name == playlistName) {
            Surah* current = it->head;
            while (current) {
                Surah* toDelete = current;
                current = current->next;
                delete toDelete;
            }
            playlists.erase(it);
            cout << "Playlist removed." << endl;
            return;
        }
    }
    cout << "Playlist not found!" << endl;
}

void displayMenu() {
    cout << "1. Add Playlist\n2. Add Surah\n3. Remove Surah\n4. Display Playlists\n5. Display Surahs\n6. Update Order\n7. Play Surah\n8. Save\n9. Load\n10. Remove Playlist\n11. Exit\n";
}

