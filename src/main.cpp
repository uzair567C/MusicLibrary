#include "utils/console.hpp"
#include "data_structures/heap.h"
#include <windows.h>
#include <cstdlib>
#include <ctime>

using std::cout;

class App
{
    MusicLibrary library;
    Player player{library};
    Console console{player};

    Track* Pick()
    {
        int id = console.Ask("Track ID (Enter to go back) > ");
        Track* track = library.Get(id);
        if (id && !track)
            cout << "Unknown track ID.\n";
        return track;
    }

    void Actions(Track* track)
    {
        if (!track)
            return;
        track->Display();
        cout << track->path << '\n';
        switch (console.Ask("1 Play   2 Queue   3 Add to playlist   0 Back > "))
        {
        case 1:
            player.Play(track->id);
            break;
        case 2:
            player.queue.EnQueue(track->id);
            cout << "Queued.\n";
            break;
        case 3:
        {
            Playlist* list = ChooseList();
            if (list)
            {
                list->tracks.Append(track->id);
                library.SaveLists();
            }
            break;
        }
        }
    }

    void Browse(SearchField field, const char* term, bool exact = false)
    {
        int count = 0;
        for (const Track& track : library.tracks)
        {
            if (exact ? CompareText(track.category, term) == 0 : Matches(track, field, term))
            {
                track.Display();
                ++count;
            }
        }
        cout << count << " track(s).\n";
        if (count)
            Actions(Pick());
    }

    void Categories()
    {
        DynamicArray<const char*> names;
        for (const Track& track : library.tracks)
        {
            bool found = false;
            for (const char* name : names)
                if (!CompareText(name, track.category))
                    found = true;
            if (!found)
            {
                names.Add(track.category);
                cout << names.Size() << "  " << track.category << '\n';
            }
        }
        if (names.IsEmpty())
            return;
        int choice = console.Ask("Category number (0 back) > ");
        if (choice > 0 && choice <= names.Size())
            Browse(Category, names[choice - 1], true);
    }

    void Search()
    {
        int option = console.Ask("1 Live title   2 Title   3 Artist   4 Category   0 Back > ");
        if (option == 1)
            Actions(library.Get(console.Complete(library)));
        else if (option >= 2 && option <= 4)
        {
            char query[TitleSize];
            console.Read("Contains > ", query, sizeof query);
            if (*query)
                Browse(option == 2 ? Title : option == 3 ? Artist : Category, query);
        }
    }

    bool Path(char (&path)[PathSize], bool folder, int editingID = 0)
    {
        char input[PathSize];
        console.Read(folder ? "Folder > " : "File path or HTTP(S) URL > ", input, sizeof input);
        size_t length = strlen(input);
        if (length >= 2 && *input == '"' && input[length - 1] == '"')
        {
            input[length - 1] = 0;
            memmove(input, input + 1, length - 1);
        }
        if (!*input)
            return editingID != 0;
        if (!folder && IsURL(input))
            Copy(path, input);
        else if (!LocalPath(input, path, folder))
        {
            cout << "Path missing, too long or unsupported.\n";
            return false;
        }
        if (!folder && library.Duplicate(path, editingID))
        {
            cout << "That path is already in the library.\n";
            return false;
        }
        return true;
    }

    template <int N>
    void Prompt(const char* label, char (&value)[N])
    {
        char input[N];
        cout << label << " [" << value << "]";
        console.Read(" > ", input, N);
        if (*input)
            Copy(value, input);
    }

    void Edit(Track* original = nullptr)
    {
        Track track;
        if (original)
        {
            track = *original;
            cout << "Enter keeps the current value.\n" << track.path << '\n';
        }
        if (!Path(track.path, false, track.id))
            return;
        if (!original)
        {
            const char* name = strrchr(track.path, IsURL(track.path) ? '/' : '\\');
            if (name && !Copy(track.title, name + 1))
                Copy(track.title, "Untitled");
            char* dot = strrchr(track.title, '.');
            if (dot)
                *dot = 0;
            if (!*track.title)
                Copy(track.title, "Untitled");
        }
        else if (strcmp(original->path, track.path))
            track.duration[0] = 0;
        Prompt("Title", track.title);
        Prompt("Artist", track.artist);
        Prompt("Category", track.category);
        Prompt("Duration (m:ss, optional)", track.duration);
        if (original)
        {
            if (player.Current() == track.id && strcmp(original->path, track.path))
                player.Stop();
            track.plays = original->plays;
            library.titles.Remove(*original);
            *original = track;
            library.titles.Insert(*original);
        }
        else if (!library.Add(track))
        {
            cout << "No free track ID.\n";
            return;
        }
        library.SaveTracks();
        cout << "Saved ";
        (original ? *original : library.tracks[library.tracks.Size() - 1]).Display();
    }

    void Import()
    {
        char folder[PathSize], category[128];
        if (!Path(folder, true))
            return;
        console.Read("Category for this batch [Uncategorized] > ", category, sizeof category);
        int skipped = 0;
        int added = library.Import(folder, category, skipped);
        cout << "Imported " << added << ". Skipped " << skipped << " duplicate or inaccessible entries.\n";
    }

    void Remove()
    {
        Track* track = Pick();
        if (!track)
            return;
        track->Display();
        if (console.Ask("Remove from library and playlists? File stays on disk. 1 Yes   0 Cancel > ") == 1)
        {
            player.Forget(track->id);
            library.Remove(track->id);
            cout << "Removed.\n";
        }
    }

    Playlist* ChooseList()
    {
        for (int i = 0; i < library.lists.Size(); ++i)
        {
            Playlist* list = library.lists[i];
            cout << i + 1 << "  " << list->name << " (" << list->tracks.size << ")\n";
        }
        int choice = console.Ask("Playlist number (0 to create) > ");
        if (choice > 0 && choice <= library.lists.Size())
            return library.lists[choice - 1];
        if (choice != 0)
            return nullptr;
        char name[128];
        console.Read("New playlist name (blank cancels) > ", name, sizeof name);
        if (!*name || library.FindList(name))
        {
            cout << "Enter a unique name to create a playlist.\n";
            return nullptr;
        }
        Playlist* list = new Playlist;
        Copy(list->name, name);
        library.lists.Add(list);
        library.SaveLists();
        return list;
    }

    void MergePlaylist(Playlist* first)
    {
        for (int i = 0; i < library.lists.Size(); ++i)
            cout << i + 1 << "  " << library.lists[i]->name << '\n';
        int choice = console.Ask("Second playlist number (both sorted by title) > ");
        if (choice < 1 || choice > library.lists.Size())
            return;
        Playlist* second = library.lists[choice - 1];
        if (first == second || !library.Sorted(first->tracks) || !library.Sorted(second->tracks))
        {
            cout << "Choose two different playlists in A-Z title order. Use Move to reorder.\n";
            return;
        }
        char name[128];
        console.Read("Merged playlist name > ", name, sizeof name);
        if (!*name || library.FindList(name))
        {
            cout << "Enter a unique playlist name.\n";
            return;
        }
        Playlist* merged = new Playlist;
        Copy(merged->name, name);
        library.Merge(first->tracks, second->tracks, merged->tracks);
        library.lists.Add(merged);
        library.SaveLists();
        cout << "Saved " << name << " (" << merged->tracks.size << " tracks).\n";
    }

    void Playlists()
    {
        Playlist* list = ChooseList();
        if (!list)
            return;
        DoublyLinkedList& tracks = list->tracks;
        while (true)
        {
            cout << "\nPlaylist | " << list->name << '\n';
            int position = 0;
            PlaylistNode* node = tracks.head;
            while (position < tracks.size)
            {
                cout << ++position << ". ";
                library.Get(node->id)->Display();
                node = node->next;
            }
            int option = console.Ask("1 Add   2 Remove   3 Move   4 Play   5 Queue all   6 Rename\n"
                                     "7 Delete   8 Merge A-Z   9 Loop playlist   0 Back > ");
            if (option == 0)
                return;
            if (option == 8)
            {
                MergePlaylist(list);
                return;
            }
            if (option == 9)
            {
                player.Loop(tracks);
                return;
            }
            if (option == 1)
            {
                Track* track = Pick();
                if (track)
                    tracks.Append(track->id);
            }
            else if (option == 2)
            {
                PlaylistNode* node = tracks.At(console.Ask("Position to remove > "));
                if (node)
                    tracks.Remove(node);
                else
                    cout << "Invalid position.\n";
            }
            else if (option == 3)
            {
                int from = console.Ask("From position > ");
                if (!tracks.Move(from, console.Ask("To position > ")))
                    cout << "Invalid position.\n";
            }
            else if (option == 4 || option == 5)
            {
                if (!tracks.head)
                {
                    cout << "Playlist is empty.\n";
                    continue;
                }
                if (option == 4)
                {
                    player.EndLoop();
                    player.ClearQueue();
                }
                node = tracks.head;
                for (int i = 0; i < tracks.size; ++i, node = node->next)
                    player.queue.EnQueue(node->id);
                if (option == 4)
                    player.Next();
                else
                    cout << "Added playlist to queue.\n";
                return;
            }
            else if (option == 6)
            {
                char name[128];
                console.Read("New name > ", name, sizeof name);
                Playlist* other = library.FindList(name);
                if (*name && (!other || other == list))
                    Copy(list->name, name);
                else
                    cout << "Name empty or already in use.\n";
            }
            else if (option == 7 && console.Ask("Delete playlist? 1 Yes   0 Cancel > ") == 1)
            {
                for (int i = 0; i < library.lists.Size(); ++i)
                    if (library.lists[i] == list)
                    {
                        library.lists.RemoveAt(i);
                        break;
                    }
                delete list;
                library.SaveLists();
                return;
            }
            else
                continue;
            library.SaveLists();
        }
    }

    void Queue()
    {
        while (true)
        {
            cout << "\nUp next (" << player.queue.GetSize() << ")\n";
            int i = 0;
            for (const NodeQueue<int>* node = player.queue.First(); node; node = node->next)
            {
                cout << ++i << ". ";
                library.Get(node->data)->Display();
            }
            int option = console.Ask("1 Add   2 Remove   3 Play next   4 Reverse   5 Clear   0 Back > ");
            if (option == 0)
                return;
            if (option == 1)
            {
                Track* track = Pick();
                if (track)
                    player.queue.EnQueue(track->id);
            }
            if (option == 2 && !player.queue.RemoveAt(console.Ask("Position > ")))
                cout << "Invalid position.\n";
            if (option == 3)
                player.Next();
            if (option == 4)
                player.queue.Reverse();
            if (option == 5)
                player.ClearQueue();
        }
    }

    void Controls()
    {
        while (true)
        {
            player.Tick();
            cout << '\n' << player.Status() << " | Volume " << player.volume
                 << (player.Looping() ? " | Playlist loop" : "")
                 << " | Shuffle " << (player.shuffle ? "on" : "off")
                 << " | Repeat track " << (player.repeat ? "on" : "off") << '\n';
            if (player.Current())
                library.Get(player.Current())->Display();
            switch (console.Ask("1 Play ID   2 Pause/resume   3 Stop   4 Previous   5 Next\n"
                                "6 Volume    7 Shuffle        8 Repeat   9 Refresh   0 Back > "))
            {
            case 0: return;
            case 1:
                if (Track* track = Pick())
                    player.Play(track->id);
                break;
            case 2: player.Pause(); break;
            case 3: player.Stop(); break;
            case 4: player.Previous(); break;
            case 5: player.Next(); break;
            case 6: player.Volume(console.Ask("Volume (0-100) > ")); break;
            case 7:
                player.shuffle = !player.shuffle;
                if (player.shuffle) player.repeat = false;
                break;
            case 8:
                player.repeat = !player.repeat;
                if (player.repeat) player.shuffle = false;
                break;
            }
        }
    }

    void History()
    {
        int count = 0;
        for (const NodeSLL<int>* node = player.history.First(); node; node = node->next)
            if (Track* track = library.Get(node->data))
            {
                track->Display();
                ++count;
            }
        if (count)
            Actions(Pick());
        else
            cout << "No listening history this session.\n";
    }

    void MostPlayed()
    {
        // Keep only the ten highest counts. The smallest leaves first.
        MinHeap<int> heap(11);
        for (const Track& track : library.tracks)
            if (track.plays)
            {
                heap.insert(track.plays, track.id);
                if (heap.IsFull())
                    heap.ExtractMin();
            }
        if (heap.IsEmpty())
        {
            cout << "No plays recorded yet.\n";
            return;
        }
        int winners[10], count = 0;
        while (!heap.IsEmpty())
            winners[count++] = heap.ExtractMin();
        while (count)
            library.Get(winners[--count])->Display();
        Actions(Pick());
    }

public:
    int Run()
    {
        if (!library.Load())
            return 1;
        while (true)
        {
            cout << "\n============================================\n"
                 << "  AUDIO LIBRARY   |   " << library.tracks.Size() << " tracks   |   "
                 << player.queue.GetSize() << " queued\n"
                 << "============================================\n"
                 << "  1  View all audio        7  Remove audio\n"
                 << "  2  Search audio          8  Playlists\n"
                 << "  3  Browse categories     9  Playback queue\n"
                 << "  4  Add file or URL      10  Now playing\n"
                 << "  5  Import folder        11  Listening history\n"
                 << "  6  Edit details         12  Most played\n"
                 << "  0  Exit\n";
            switch (console.Ask("Choice > "))
            {
            case 0: return 0;
            case 1: Browse(Title, ""); break;
            case 2: Search(); break;
            case 3: Categories(); break;
            case 4: Edit(); break;
            case 5: Import(); break;
            case 6:
                if (Track* track = Pick())
                    Edit(track);
                break;
            case 7: Remove(); break;
            case 8: Playlists(); break;
            case 9: Queue(); break;
            case 10: Controls(); break;
            case 11: History(); break;
            case 12: MostPlayed(); break;
            default: cout << "Enter a number from 0 to 12.\n";
            }
        }
    }
};

int main()
{
    UINT oldOutput = GetConsoleOutputCP();
    SetConsoleOutputCP(CP_UTF8);
    srand((unsigned)time(nullptr));
    int result = 0;
    try
    {
        App app;
        result = app.Run();
    }
    catch (int) {} // End of redirected input
    catch (const char* error)
    {
        std::cerr << error << '\n';
        result = 1;
    }
    SetConsoleOutputCP(oldOutput);
    return result;
}
