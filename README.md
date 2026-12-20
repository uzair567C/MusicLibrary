# Audio Library & Playlist Manager

**CS 216L · Data Structures Lab · P29**<br>
Air University, Islamabad · Department of Computer Science<br>
**Student** Muhammad Uzair · 2501783<br>
**Instructor** Ms. Shamsa kanwal

[Project report](docs/Report.pdf) · [Terminal screenshots](docs/screenshots/) · [Source code](src/) · [GitHub repository](https://github.com/uzair567C/MusicLibrary)

A Windows C++17 console application for songs, Naats, podcasts, lectures and other recordings. Organize files or HTTP(S) media links, search by title, artist or category, and play individual tracks, a queue or a looping playlist.

## Build and run

Open PowerShell in the repository root. The working directory determines which `data` folder the program reads. Either compiler below builds the same application.

### MSVC x64

Install Visual Studio or Build Tools with **Desktop development with C++** and the Windows SDK. This is the tested option for playback with 64-bit VLC 3.

```powershell
.\build.cmd
.\build\MusicLibrary.exe
```

The script locates MSVC with `vswhere`. If GNU Make is installed, `make` and `make run` use the same Windows build script.

### MinGW g++ on Windows

```powershell
New-Item -ItemType Directory -Force build | Out-Null
g++ -std=c++17 -Wall -Wextra src/main.cpp src/algorithms/search.cpp src/utils/console.cpp src/utils/library.cpp src/utils/player.cpp src/utils/storage.cpp -o build/MusicLibrary-gcc.exe
.\build\MusicLibrary-gcc.exe
```

Both compilers built the app locally. The installed MinGW g++ 6.3 produces a 32-bit program. Check `g++ -dumpmachine` if you use another toolchain. The console and folder scanner rely on Windows APIs.

### Playback

VLC 3 supplies the decoder. The application loads it on the first playback request. The executable and VLC must have the same architecture.

| Executable | Expected VLC location |
|---|---|
| 64-bit | `C:\Program Files\VideoLAN\VLC\libvlc.dll` |
| 32-bit on 64-bit Windows | `C:\Program Files (x86)\VideoLAN\VLC\libvlc.dll` |

Library browsing and editing work without VLC. MP4 plays with video disabled. Network playback depends on a reachable media URL.

## First run and local files

The supplied [AudioList.csv](data/AudioList.csv) contains **431 records**. It stores metadata and paths. Audio files are excluded from Git. On another computer, place your own media at the listed paths, fix an entry with option 6, or use option 5 to import a folder.

If the track CSV is missing or blank and there are no conflicting playlist references, startup scans `data\songs` and `data\naats`. A header-only CSV preserves an intentionally empty library. Later starts load the saved rows. Use option 5 to find newly added files.

```text
Choice > 5
Folder > data\naats
Category for this batch [Uncategorized] > Naat
```

The scanner visits subfolders, skips duplicate paths, zero-byte files and reparse points, and uses filenames as titles. It stores paths under the project’s `data` folder as relative paths. Other folder imports use absolute paths. Option 4 accepts a single existing file or HTTP(S) link.

## Menu reference

| Choice | Action |
|---|---|
| 1 | View tracks. Enter an ID to play, queue or add to a playlist. |
| 2 | Search live title prefixes or find a fragment in a title, artist or category. |
| 3 | Choose a category and show its tracks. |
| 4 | Add a local file or media URL. Enter accepts a suggested value. |
| 5 | Import a folder recursively and assign a batch category. |
| 6 | Edit a track by ID. Blank input keeps the current value. |
| 7 | Confirm removal from the library, playlists and queue. The audio file stays on disk. |
| 8 | Manage playlists, play once, queue all, merge by title or start a loop. |
| 9 | Add IDs, remove by position, reverse, clear or play the next queued track. |
| 10 | Play an ID, pause, resume, stop, go back, skip, adjust volume, shuffle, repeat or refresh. |
| 11 | Show session history with the latest play first. |
| 12 | Show up to ten tracks with the highest positive play counts. |
| 0 | Exit from the main menu. |

### Search by title

Choose **2 → 1** and type `bar`. A skip list returns matching titles in alphabetical order. Use Up and Down to choose a match, Tab to complete, Enter to open or Escape to cancel. Choose **2 → 2** to find text anywhere in a title. Letter comparison ignores ASCII case.

### Build, merge and loop playlists

1. Choose **8 → 0** and name the playlist. Use **1** to append a track ID. Repeat as needed.
2. Use **3** to move items by their displayed positions, beginning at 1. **4** plays one pass and replaces the queue. **5** appends all IDs to the queue.
3. To combine lists, put each in A-Z title order. Open the first list, choose **8 Merge A-Z**, select the second and give the result a unique name. The merge retains duplicates and leaves both originals intact.
4. Choose **9 Loop playlist** inside a playlist to start a looping copy. Under main menu **10**, Previous and Next wrap around the ends of that copy. Stop exits the loop. Restart the loop to include later edits.

### Smart shuffle

In **10 Now playing**, choose **7**. The next automatic or queued selection skips a matching artist, ignoring ASCII case. When either artist is blank, the program can only exclude the same track ID. Fill in artist names with option 6 for reliable artist separation. If no eligible entry remains, playback stops advancing and pending entries stay available. Disable shuffle and press Next to continue. Repeat track and shuffle turn each other off.

## Storage and data structures

| Source | Responsibility |
|---|---|
| `src/main.cpp` | Menu, user actions and top-ten display |
| `src/models/Playlist.h` | Track fields, playlist records and bounded text copying |
| `src/data_structures/dynamicarray.h` and `hashmap.h` | Resizable records and ID-to-position lookup |
| `src/data_structures/skiplist.h` and `src/algorithms/search.cpp` | Title index and substring matching |
| `src/data_structures/doublylinkedlist.h` | Circular playlist nodes and one-based moves |
| `src/data_structures/queuesll.h` and `stacksll.h` | Pending IDs, history and previous-track navigation |
| `src/data_structures/heap.h` | Min-heap retaining the ten highest play counts |
| `src/utils/library.cpp` and `storage.cpp` | Import, validation, playlist merging and CSV persistence |
| `src/utils/console.cpp` and `player.cpp` | Windows keyboard handling and VLC integration |

`data/AudioList.csv` uses `ID,Title,Artist,Path,Duration,Plays,Category`. The old five-column format migrates on load. `data/Playlists.csv` uses `Name,TrackID` in playback order. An empty ID preserves an empty playlist. Keep these files together because saved playlist IDs must exist in the library.

CSV fields are single-line UTF-8. Quoted commas and doubled quotes are supported. Each save writes a temporary file before replacing its CSV. Play counts increase once VLC reports Playing. Queue, loop, history and playback settings reset on exit.

## Verification and limitations

Run `.\build.cmd test` for the standalone data structure demo and inspect `build\dsa_demo.log`. The [report](docs/Report.pdf) gives the inputs, expected results and observed outputs of 25 separate checks on pages 10–12. The demo command does not replay those 25 checks.

The provided 431-record dataset falls below the course target of 1,000. Most artist fields are empty. Local compiler checks do not establish compatibility with a particular lab PC or compliance with its header restrictions. See page 13 of the report for the remaining constraints.

[Data structure changes](refactoring.md) · [Structure overview](src/data_structures/readme.md)
