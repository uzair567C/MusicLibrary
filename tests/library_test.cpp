#include "../src/utils/player.hpp"
#include "../src/data_structures/heap.h"
#include <windows.h>
#include <cassert>
#include <cstdio>
#include <fstream>

static void SilentWave(const char* path)
{
    // Two seconds of 8 kHz mono PCM.
    std::ofstream out(path, std::ios::binary);
    int bytes = 32000, size = bytes + 36;
    out.write("RIFF", 4);
    out.write((char*)&size, 4);
    out.write("WAVEfmt ", 8);
    int format[] = {16, 0x00010001, 8000, 16000, 0x00100002};
    out.write((char*)format, sizeof format);
    out.write("data", 4);
    out.write((char*)&bytes, 4);
    char silence[32000] = {};
    out.write(silence, bytes);
}

static void Structures()
{
    DynamicArray<int> a;
    for (int i = 0; i < 8; ++i)
        a.Add(i);
    a.Add(a[1]);
    assert(a[8] == 1 && !a.RemoveAt(-1));
    QueueSLL<int> q;
    q.EnQueue(2);
    q.EnQueue(3);
    q.Reverse();
    assert(q.Peek() == 3 && q.RemoveAt(2));
    q.EnQueue(4);
    q.DeQueue();
    assert(q.Peek() == 4);
    MaxHeap<int> heap(3);
    heap.insert(2, 7);
    heap.insert(5, 8);
    heap.insert(1, 9);
    assert(heap.ExtractMax() == 8 && heap.ExtractMax() == 7);
    DoublyLinkedList list;
    list.Append(2);
    list.Append(3);
    assert(list.Move(1, 2) && list.tail->id == 2 && list.tail->prev == list.head);
    list.Remove(list.head);
    list.Remove(list.head);
    assert(!list.head && !list.tail && list.size == 0);
}

static void FirstRun()
{
    assert(CreateDirectoryA("data\\songs", nullptr));
    assert(CreateDirectoryA("data\\naats", nullptr));
    SilentWave("data/songs/One, two.wav");
    SilentWave("data/naats/Three.wav");
    std::ofstream("data/naats/incomplete.mp3");
    std::ofstream("data/naats/download.part");
    MusicLibrary missing;
    assert(missing.Load() && missing.tracks.Size() == 2);

    std::ofstream("data/AudioList.csv"); // reproduce an existing zero-byte CSV
    MusicLibrary empty;
    assert(empty.Load() && empty.tracks.Size() == 2);
    assert(!strcmp(empty.Get(1)->category, "Song"));
    assert(!strcmp(empty.Get(2)->category, "Naat"));
    assert(!strcmp(empty.Get(1)->path, "data\\songs\\One, two.wav"));
    char folder[PathSize];
    int skipped = 0;
    assert(LocalPath("data/songs", folder, true));
    assert(empty.Import(folder, "Song", skipped) == 0 && skipped == 1);

    MusicLibrary reopened;
    assert(reopened.Load() && reopened.tracks.Size() == 2);
    assert(!strcmp(reopened.Get(1)->title, "One, two"));
    reopened.Remove(1);
    reopened.Remove(2);
    MusicLibrary cleared;
    assert(cleared.Load() && cleared.tracks.IsEmpty());
}

static void Storage()
{
    std::ofstream out("data/AudioList.csv");
    out << "Title , Artist , Path , time, plays\n"
        << "\"Alpha, \"\"mix\"\"\", Artist , /path/to/a.mp3 , 2:58 , 9\n"
        << "Beta,,https://example.org/music.wma,,0\n";
    out.close();
    MusicLibrary library;
    assert(library.Load());
    assert(library.Get(1)->plays == 9 && !strcmp(library.Get(1)->title, "Alpha, \"mix\""));
    assert(Matches(*library.Get(1), Artist, "TIS"));
    assert(Matches(*library.Get(1), Category, "categor"));
    DynamicArray<int> matches;
    Suggestions(library, "AL", matches);
    assert(matches.Size() == 1 && matches[0] == 1);
    char folder[PathSize];
    assert(LocalPath("media", folder, true));
    int skipped = 0;
    assert(library.Import(folder, "Podcast", skipped) == 2);
    assert(library.Import(folder, "Podcast", skipped) == 0 && skipped == 2);
    assert(library.Duplicate(library.Get(3)->path));
    Playlist* mix = new Playlist;
    Copy(mix->name, "Mix, one");
    library.lists.Add(mix);
    mix->tracks.Append(1);
    mix->tracks.Append(3);
    mix->tracks.Append(1);
    library.SaveLists();
    library.Remove(1);
    assert(library.Get(2) && !library.Get(1));
    assert(mix->tracks.size == 1 && mix->tracks.head->id == 3);
    Copy(library.Get(3)->artist, "A, \"guest\"");
    library.SaveTracks();
}

static void Playback()
{
    MusicLibrary library;
    assert(library.Load() && library.tracks.Size() == 3);
    assert(!strcmp(library.Get(3)->artist, "A, \"guest\""));
    assert(library.FindList("Mix, one")->tracks.head->id == 3);
    Player player(library);
    player.queue.EnQueue(3);
    player.queue.EnQueue(4);
    player.Next();
    for (int i = 0; i < 160 && player.history.GetSize() < 2; ++i)
    {
        player.Tick();
        Sleep(50);
    }
    assert(player.history.GetSize() == 2 && player.history.Top() == 4);
    assert(player.Current() == 4 && player.queue.IsEmpty());
    player.Pause();
    Sleep(150);
    assert(!strcmp(player.Status(), "Paused"));
    player.Pause();
    player.Previous();
    assert(player.Current() == 3);
    player.Forget(3);
    assert(player.Current() == 0);
    MusicLibrary saved;
    assert(saved.Load() && saved.Get(3)->plays == 1 && saved.Get(4)->plays == 1);
}

// Pass an optional absolute media path to check another codec with silent output.
static void CheckMedia(const char* path)
{
    MusicLibrary library;
    assert(library.Load());
    Track track;
    assert(LocalPath(path, track.path));
    Copy(track.title, "Format test");
    assert(library.Add(track));
    Player player(library);
    player.Play(library.tracks[library.tracks.Size() - 1].id);
    for (int i = 0; i < 100 && player.history.IsEmpty(); ++i)
    {
        player.Tick();
        Sleep(50);
    }
    assert(!player.history.IsEmpty());
    std::cout << "Playback started for " << path << '\n';
}

int main(int argc, char** argv)
{
    char folder[128];
    sprintf_s(folder, "build\\test-%lu-%llu", GetCurrentProcessId(), GetTickCount64());
    if (!CreateDirectoryA(folder, nullptr) || !SetCurrentDirectoryA(folder))
        return 1;
    assert(CreateDirectoryA("data", nullptr));
    assert(CreateDirectoryA("media", nullptr));
    assert(CreateDirectoryA("media\\nested", nullptr));
    SilentWave("media/one.WAV");
    SilentWave("media/nested/two.wav");
    Structures();
    FirstRun();
    Storage();
    Playback();
    for (int i = 1; i < argc; ++i)
        CheckMedia(argv[i]);
    std::cout << "Library, storage, queue and silent playback tests passed.\n";
}
