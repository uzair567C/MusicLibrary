#include "library.hpp"
#include <windows.h>
#include <fstream>

static const char* AudioFile = "data/AudioList.csv";
static const char* ListFile = "data/Playlists.csv";
static const char* Header = "ID,Title,Artist,Path,Duration,Plays,Category";

static void Field(std::ofstream& out, const char* text)
{
    out << '"';
    for (; *text; ++text)
    {
        if (*text == '"')
            out << '"';
        out << *text;
    }
    out << '"';
}

// Only replace a CSV after the entire new file has been written successfully.
static void Finish(std::ofstream& out, const char* temporary, const char* target)
{
    out.close();
    if (!out || !MoveFileExA(temporary, target, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
    {
        std::cerr << "\nCould not save " << target << ". Check permissions and close any spreadsheet using it.\n";
        throw "Save failed. The last change may not have been saved.";
    }
}

void MusicLibrary::SaveTracks() const
{
    const char* temp = "data/AudioList.csv.tmp";
    std::ofstream out(temp);
    out << Header << '\n';
    for (const Track& t : tracks)
    {
        out << t.id << ',';
        Field(out, t.title);
        out << ',';
        Field(out, t.artist);
        out << ',';
        Field(out, t.path);
        out << ',';
        Field(out, t.duration);
        out << ',' << t.plays << ',';
        Field(out, t.category);
        out << '\n';
    }
    Finish(out, temp, AudioFile);
}

void MusicLibrary::SaveLists() const
{
    const char* temp = "data/Playlists.csv.tmp";
    std::ofstream out(temp);
    out << "Name,TrackID\n";
    for (Playlist* list : lists)
    {
        if (!list->tracks.head)
        {
            Field(out, list->name);
            out << ",\n";
        }
        PlaylistNode* node = list->tracks.head;
        for (int i = 0; i < list->tracks.size; ++i, node = node->next)
        {
            Field(out, list->name);
            out << ',' << node->id << '\n';
        }
    }
    Finish(out, temp, ListFile);
}

// Parse one physical row in place. A doubled quote inside quotes means one quote.
static int Split(char* line, char* fields[])
{
    int count = 0;
    char* read = line;
    while (count < 7)
    {
        while (*read == ' ' || *read == '\t')
            ++read;
        char* write = read;
        fields[count++] = write;
        if (*read == '"')
        {
            ++read;
            while (*read)
            {
                if (*read == '"')
                {
                    if (read[1] != '"')
                        break;
                    ++read;
                }
                *write++ = *read++;
            }
            if (*read != '"')
                return -1;
            ++read;
            while (*read == ' ' || *read == '\t')
                ++read;
        }
        else
        {
            while (*read && *read != ',')
            {
                if (*read == '"')
                    return -1;
                *write++ = *read++;
            }
            while (write > fields[count - 1] && (write[-1] == ' ' || write[-1] == '\t'))
                --write;
        }
        bool last = *read == 0;
        if (!last && *read++ != ',')
            return -1;
        *write = 0;
        if (last)
            return count;
    }
    return -1;
}

static bool ReadTracks(MusicLibrary& library, bool& legacy, bool& fresh)
{
    std::ifstream in(AudioFile);
    char line[16384], *f[7];
    if (!in)
        return false;
    // An empty file is a new library. A header alone is a saved, empty library.
    while (true)
    {
        if (!in.getline(line, sizeof line))
        {
            fresh = in.eof() && !in.bad();
            return fresh;
        }
        if (strncmp(line, "\xef\xbb\xbf", 3) == 0)
            memmove(line, line + 3, strlen(line + 3) + 1);
        if (line[strspn(line, " \t\r")] != 0)
            break;
    }
    char* header = line;
    if (CompareText(header, Header) != 0)
    {
        if (Split(header, f) != 5 || CompareText(f[0], "Title") || CompareText(f[1], "Artist")
            || CompareText(f[2], "Path") || CompareText(f[3], "time") || CompareText(f[4], "plays"))
            return false;
        legacy = true;
    }
    while (in.getline(line, sizeof line))
    {
        if (!line[0])
            continue;
        if (Split(line, f) != (legacy ? 5 : 7))
            return false;
        Track t;
        int start = legacy ? 0 : 1;
        t.id = legacy ? 0 : Number(f[0]);
        t.plays = Number(f[start + 4]);
        if ((!legacy && t.id < 1) || t.plays < 0 || !*f[start] || !*f[start + 2]
            || !Copy(t.title, f[start]) || !Copy(t.artist, f[start + 1])
            || !Copy(t.path, f[start + 2]) || !Copy(t.duration, f[start + 3]))
            return false;
        if (!legacy && *f[6] && !Copy(t.category, f[6]))
            return false;
        if (!library.Add(t))
            return false;
    }
    return in.eof() && !in.bad();
}

static bool ReadLists(MusicLibrary& library)
{
    std::ifstream in(ListFile);
    char line[1024], *f[7];
    if (!in.getline(line, sizeof line) || strcmp(line, "Name,TrackID"))
        return false;
    while (in.getline(line, sizeof line))
    {
        if (!line[0])
            continue;
        if (Split(line, f) != 2 || !*f[0] || strlen(f[0]) >= 128)
            return false;
        Playlist* list = library.FindList(f[0]);
        if (!list)
        {
            list = new Playlist;
            Copy(list->name, f[0]);
            library.lists.Add(list);
        }
        if (*f[1])
        {
            int id = Number(f[1]);
            if (!library.Get(id))
                return false;
            list->tracks.Append(id);
        }
    }
    return in.eof() && !in.bad();
}

static bool Missing(const char* path)
{
    return GetFileAttributesA(path) == INVALID_FILE_ATTRIBUTES && GetLastError() == ERROR_FILE_NOT_FOUND;
}

bool MusicLibrary::Load()
{
    if (!CreateDirectoryA("data", nullptr) && GetLastError() != ERROR_ALREADY_EXISTS)
        return false;
    bool legacy = false;
    bool fresh = Missing(AudioFile);
    if (!fresh && !ReadTracks(*this, legacy, fresh))
    {
        std::cerr << "Check data/AudioList.csv near track " << tracks.Size() + 1 << ".\n";
        return false;
    }
    if (!Missing(ListFile) && !ReadLists(*this))
    {
        std::cerr << "Check data/Playlists.csv and its track IDs.\n";
        return false;
    }
    if (fresh)
    {
        int skipped = 0;
        int songs = ScanFolder("data\\songs", "Song", skipped);
        int naats = ScanFolder("data\\naats", "Naat", skipped);
        std::cout << "Local library initialized | Songs " << songs << " | Naats " << naats << '\n';
    }
    if (legacy || fresh)
        SaveTracks();
    return true;
}
