# Audio Library & Playlist Manager

A Windows C++17 console project for managing local audio and HTTP(S) media links. Categories are free text, so a library can mix songs, Naats, podcasts, lectures and other recordings. The application uses custom data structures, character arrays and standard stream I/O.

## Build and run

Use Windows 10 or 11, Visual Studio Community or Build Tools with **Desktop development with C++** and a Windows SDK. For playback, install **64-bit VLC 3** at `C:\Program Files\VideoLAN\VLC`. The program loads `libvlc.dll` at runtime. Library editing works without VLC.

Open PowerShell **in the repository root**. The working directory determines which `data` folder the program uses.

```powershell
.\build.cmd
.\build\MusicLibrary.exe
```

The script locates x64 MSVC with `vswhere`. In VS Code, Ctrl+Shift+B builds the full project. With GNU Make installed, `make`, `make run` and `make test` call the same Windows build. No raylib installation is needed.

## First run

If `data/AudioList.csv` is missing or blank, the C++ app scans `data/songs` and `data/naats` recursively. It saves relative paths, assigns the Song and Naat categories and skips empty files and unfinished downloads. No scripts are required.

Choose **3** to browse by category or **1** to see every track. Enter a track ID and choose **1** to play it. Later launches use the saved CSV so that deleted entries stay removed, even after you remove the last track. To pick up new downloads, rescan the folder with **5**. Matching paths are skipped.

```text
Choice > 5
Folder > data\naats
Category for this batch [Uncategorized] > Naat
```

## Menus

| Choice | Action |
| --- | --- |
| 1 | List all tracks. Enter an ID to see its path, play it, queue it or add it to a playlist. |
| 2 | Use live title suggestions or find text anywhere in a title, artist or category. |
| 3 | Pick an exact category from the current library. |
| 4 | Add an existing local file or HTTP(S) media URL. Enter accepts each suggested field. |
| 5 | Scan a folder and its subfolders using Win32. Enter one category for the batch. |
| 6 | Edit the path, title, artist, category or duration. Enter keeps the current value. |
| 7 | Confirm removal from the library, playlists and pending queue. The file stays on disk. |
| 8 | Choose a playlist or enter 0 to create one. Add by ID, remove or move by position, play, queue all, rename or delete. |
| 9 | Add, remove, reverse or clear pending tracks, or start the next track. |
| 10 | Play by ID, pause/resume, stop, go back, skip, set volume from 0 to 100, toggle shuffle or repeat the current track. Select 9 to refresh status. |
| 11 | View this session's history, newest first. |
| 12 | Show up to ten played tracks ranked by saved play count. |
| 0 | Exit at the main menu. |

### Search and play

Choose **2 → 1** and type `ha`. Up and Down highlight a suggestion, Tab fills in the title, Enter opens the track and Escape cancels. The live display shows five rows at a time in Windows Terminal. Choose **2 → 3** and enter `qizil` to find the two example tracks by artist. Matching ignores ASCII letter case.

### Make a playlist

1. Choose **8 → 0**, then type `Study`.
2. Choose **1** and enter a track ID. Repeat for a second track.
3. Choose **3**, then enter `2` and `1` to move the second track to the top.
4. Choose **4** to replace the queue and start the playlist, or **5** to append it to the queue. Option 10 controls playback.

The queue holds a copy of the chosen order. Playback continues as you use the interactive menus. Shuffle chooses from the remaining queue. Repeat replays the current track when it finishes. Stop leaves pending tracks in the queue. Play counts increase when VLC reports that playback has started.

## Files and formats

- `data/AudioList.csv` loads on startup and saves after library changes or a recorded play. Batch import saves once. The header is `ID,Title,Artist,Path,Duration,Plays,Category`.
- The previous `Title,Artist,Path,time,plays` format migrates on load. Legacy imports get the default category `Uncategorized`.
- `data/Playlists.csv` is created on the first playlist change. Its rows contain `Name,TrackID` in playlist order. An empty ID preserves an empty playlist. Queue, history and player settings last for one session.
- The CSV reader accepts single-line UTF-8 fields, quoted commas and doubled quotes. Limits in UTF-8 bytes are 511 each for title and artist, 127 for category and playlist name, 4095 for paths and 31 for duration. Each save writes a temporary file before replacing its CSV. Run one instance per library and close spreadsheet editors before saving.
- Local files are selected by extension. Supported extensions are MP3, WAV, FLAC, OGG, Opus, AAC, M4A, M4B, WMA, MP4, AIF, AIFF, OGA and AMR. Playback depends on the file's actual codec and audio stream. Video is disabled. Folder scans skip reparse points and use filenames as titles. Artist and duration can be entered manually. VLC fills a missing duration when available at playback start.

## Project structure

| Path | Purpose |
| --- | --- |
| `cpp/` | Original DSA exercises, kept separate from the build |
| `src/main.cpp` | Numbered menus and track actions |
| `src/models/Playlist.h` | Track and playlist records |
| `src/data_structures/` | Dynamic array, hash map, queue, stack, linked list and heaps |
| `src/algorithms/search.cpp` | Prefix and substring matching |
| `src/utils/` | Library operations, Win32 scan, CSV storage, console and VLC controls |
| `tests/` | DSA demo and isolated integration tests |
| `build/` | Executables, test data and logs |
| `libs/`, `docs/` | Earlier GUI dependencies and teaching materials, outside the CLI build |

## Tests

```powershell
.\build.cmd test
```

This runs the DSA demo and checks array growth, queue and heap behavior, playlist links, CSV migration, quoted fields, search, import, deletion and playback. The integration test creates a fresh directory under `build` and uses generated silent WAV files with VLC's dummy audio output. To try an extra local format, run `.\build\library_test.exe "D:\Audio\example.mp4"` with an existing absolute path.

Read [refactoring.md](refactoring.md) for the original DSA sources, adaptations and design decisions.
