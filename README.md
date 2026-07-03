# Quran Playlist Manager

A console-based playlist manager for Quran recitations (Surahs), built in C++ using a custom doubly linked list implementation as the core data structure — no STL containers used for the playlist itself.

## Features
- Create and manage multiple playlists
- Add/remove Surahs from a playlist
- Reorder Surahs within a playlist
- Play audio files directly from the console (Windows `PlaySoundW` API)
- Save/load playlists to and from text files
- Display all playlists and their contents

## Data Structures
The core of this project is a **manually implemented doubly linked list**:
- Each `Surah` node holds `next`/`prev` pointers, allowing O(1) insertion at the tail and O(1) removal given a node reference.
- Each `Playlist` tracks its own `head` and `tail` pointers.
- Memory is manually managed (`new`/`delete`) with proper pointer re-linking on removal to avoid dangling references.

This was built as a hands-on exercise in linked list mechanics rather than relying on `std::list`.

## Build Instructions
This project uses the Windows API (`PlaySoundW`, `GetAsyncKeyState`) for audio playback, so it currently targets **Windows only**.

Using MinGW:
```bash
g++ main.cpp PlaylistManager.cpp -o PlaylistManager.exe -lwinmm
```

Using MSVC (Developer Command Prompt):
```bash
cl main.cpp PlaylistManager.cpp winmm.lib
```

Run the resulting executable and follow the on-screen menu.

## Usage
On launch, you'll see a menu:
```
1. Add Playlist
2. Add Surah
3. Remove Surah
4. Display Playlists
5. Display Surahs
6. Update Order
7. Play Surah
8. Save
9. Load
10. Remove Playlist
11. Exit
```
Provide a valid local audio file path (e.g. `.mp3` or `.wav`) when adding a Surah to enable playback.

## Notes
This was one of my early C++ projects, built while studying Data Structures. It's Windows-only and uses console I/O rather than a GUI — future improvements could include cross-platform audio support and a more efficient reorder operation.
