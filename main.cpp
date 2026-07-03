#include "PlaylistManager.h"
int main() {
    PlaylistManager manager;
    int choice;

    while (true) {
        displayMenu();
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 11) {
            cout << "Exiting program." << endl;
            break;
        }

        switch (choice) {
            case 1: {
                cout << "Enter playlist name: ";
                string name;
                cin.ignore();
                getline(cin, name);
                manager.addPlaylist(name);
                cout << "Playlist added." << endl;
                break;
            }
            case 2: {
                cout << "Enter playlist name: ";
                string playlistName;
                cin.ignore();
                getline(cin, playlistName);

                cout << "Enter Surah name: ";
                string surahName;
                getline(cin, surahName);

                cout << "Enter file path: ";
                string filePath;
                getline(cin, filePath);

                manager.addSurahToPlaylist(playlistName, surahName, filePath);
                break;
            }
            case 3: {
                cout << "Enter playlist name: ";
                string playlistName;
                cin.ignore();
                getline(cin, playlistName);

                cout << "Enter Surah name: ";
                string surahName;
                getline(cin, surahName);

                manager.removeSurahFromPlaylist(playlistName, surahName);
                break;
            }
            case 4: {
                manager.displayAllPlaylists();
                break;
            }
            case 5: {
                cout << "Enter playlist name: ";
                string playlistName;
                cin.ignore();
                getline(cin, playlistName);
                manager.displaySurahInPlaylist(playlistName);
                break;
            }
            case 6: {
                cout << "Enter playlist name: ";
                string playlistName;
                cin.ignore();
                getline(cin, playlistName);
                manager.updatePlaylistOrder(playlistName);
                break;
            }
            case 7: {
                cout << "Enter playlist name: ";
                string playlistName;
                cin.ignore();
                getline(cin, playlistName);

                cout << "Enter Surah name: ";
                string surahName;
                getline(cin, surahName);

                for (const auto& playlist : manager.getPlaylists()) {
                    if (playlist.name == playlistName) {
                        Surah* current = playlist.head;
                        while (current) {
                            if (current->name == surahName) {
                                manager.playSurah(current);
                                break;
                            }
                            current = current->next;
                        }
                        break;
                    }
                }
                break;
            }
            case 8: {
                cout << "Enter playlist name: ";
                string playlistName;
                cin.ignore();
                getline(cin, playlistName);

                cout << "Enter file name to save: ";
                string fileName;
                getline(cin, fileName);

                manager.savePlaylistToFile(playlistName, fileName);
                break;
            }
            case 9: {
                cout << "Enter file name to load: ";
                string fileName;
                cin.ignore();
                getline(cin, fileName);

                manager.loadPlaylistFromFile(fileName);
                break;
            }
            case 10: {
                cout << "Enter playlist name: ";
                string playlistName;
                cin.ignore();
                getline(cin, playlistName);

                manager.removePlaylist(playlistName);
                break;
            }
            default: {
                cout << "Invalid choice! Please try again." << endl;
                break;
            }
        }
    }

    return 0;
}
