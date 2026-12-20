#include "library.hpp"
#include <windows.h>
#include <cstdlib>
#include <cerrno>
#include <cwchar>

int Number(const char* text)
{
    char* end;
    errno = 0;
    long value = strtol(text, &end, 10);
    if (errno || end == text || *end || value < 0 || value > INT_MAX)
        return -1;
    return (int)value;
}

bool MusicLibrary::Add(Track track)
{
    if (track.id == 0)
        track.id = nextID;
    if (track.id < 1 || track.id == INT_MAX || Get(track.id))
        return false;
    if (track.id >= nextID)
        nextID = track.id + 1;
    index.Insert(track.id, tracks.Size());
    tracks.Add(track);
    titles.Insert(track);
    return true;
}

bool IsURL(const char* path)
{
    return CompareText(path, "https://", 8) == 0 || CompareText(path, "http://", 7) == 0;
}

// Keep files under data portable when the project directory moves.
static const char* ProjectPath(const char* path)
{
    char project[PathSize];
    if (*path && path[1] == ':' && LocalPath(".", project, true))
    {
        size_t length = strlen(project);
        if (!CompareText(path, project, length) && !CompareText(path + length, "\\data\\", 6))
            return path + length + 1;
    }
    return path;
}

bool MusicLibrary::Duplicate(const char* path, int exceptID) const
{
    bool online = IsURL(path);
    const char* relative = ProjectPath(path);
    for (const Track& track : tracks)
    {
        if (track.id == exceptID)
            continue;
        if (online ? strcmp(track.path, path) == 0 : CompareText(track.path, path) == 0)
            return true;
        if (relative != path && !CompareText(track.path, relative))
            return true;
        // Also recognize older relative paths such as ./media/track.mp3.
        if (!online && path[1] == ':' && !IsURL(track.path) && track.path[1] != ':'
            && CompareText(track.path, "data\\", 5))
        {
            char absolute[PathSize];
            if (LocalPath(track.path, absolute) && !CompareText(absolute, path))
                return true;
        }
    }
    return false;
}

void MusicLibrary::Remove(int id)
{
    const int* found = index.Get(id);
    if (!found)
        return;
    int first = *found;
    bool changed = false;
    for (Playlist* list : lists)
    {
        PlaylistNode* node = list->tracks.head;
        for (int left = list->tracks.size; left > 0; --left)
        {
            PlaylistNode* next = node->next;
            if (node->id == id)
            {
                list->tracks.Remove(node);
                changed = true;
            }
            node = next;
        }
    }
    if (changed)
        SaveLists();

    titles.Remove(tracks[first]);
    tracks.RemoveAt(first);
    index.Delete(id);
    for (int i = first; i < tracks.Size(); ++i)
        index.Insert(tracks[i].id, i);
    SaveTracks();
}

bool MusicLibrary::Sorted(const DoublyLinkedList& list)
{
    PlaylistNode* node = list.head;
    for (int i = 1; i < list.size; ++i, node = node->next)
        if (CompareText(Get(node->id)->title, Get(node->next->id)->title) > 0)
            return false;
    return true;
}

// Merge two title-sorted rings in one pass. Each counter stops after one lap.
void MusicLibrary::Merge(const DoublyLinkedList& left, const DoublyLinkedList& right,
                         DoublyLinkedList& output)
{
    PlaylistNode* a = left.head;
    PlaylistNode* b = right.head;
    int n = left.size, m = right.size;
    while (n || m)
    {
        if (!m || (n && CompareText(Get(a->id)->title, Get(b->id)->title) <= 0))
        {
            output.Append(a->id);
            a = a->next;
            --n;
        }
        else
        {
            output.Append(b->id);
            b = b->next;
            --m;
        }
    }
}

static bool AudioExtension(const wchar_t* name)
{
    const wchar_t* ext = wcsrchr(name, L'.');
    if (!ext)
        return false;
    const wchar_t* types[] = { L".mp3", L".wav", L".flac", L".ogg", L".opus",
        L".aac", L".m4a", L".m4b", L".wma", L".mp4", L".aif", L".aiff", L".oga", L".amr" };
    for (const wchar_t* type : types)
        if (lstrcmpiW(ext, type) == 0)
            return true;
    return false;
}

// Use UTF-8 for CSV and VLC, and UTF-16 for Windows file APIs.
bool LocalPath(const char* input, char (&path)[PathSize], bool directory)
{
    wchar_t wide[PathSize], absolute[PathSize];
    if (!*input || !MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, input, -1, wide, PathSize))
        return false;
    DWORD length = GetFullPathNameW(wide, PathSize, absolute, nullptr);
    if (!length || length >= PathSize)
        return false;
    DWORD attrs = GetFileAttributesW(absolute);
    if (attrs == INVALID_FILE_ATTRIBUTES || directory != ((attrs & FILE_ATTRIBUTE_DIRECTORY) != 0))
        return false;
    if (!directory && !AudioExtension(absolute))
        return false;
    return WideCharToMultiByte(CP_UTF8, 0, absolute, -1, path, PathSize, nullptr, nullptr) != 0;
}

struct Folder { wchar_t path[PathSize]; };

int MusicLibrary::Import(const char* folder, const char* category, int& skipped)
{
    int added = ScanFolder(folder, category, skipped);
    if (added)
        SaveTracks();
    return added;
}

int MusicLibrary::ScanFolder(const char* folder, const char* category, int& skipped)
{
    // A work list avoids deep recursion. Skip junctions to prevent cycles.
    DynamicArray<Folder> pending;
    Folder current = {};
    if (!MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, folder, -1, current.path, PathSize))
        return 0;
    pending.Add(current);
    int before = tracks.Size();
    while (!pending.IsEmpty())
    {
        current = pending[pending.Size() - 1];
        pending.RemoveAt(pending.Size() - 1);
        size_t len = wcslen(current.path);
        if (len + 3 > PathSize)
        {
            ++skipped;
            continue;
        }
        if (len && current.path[len - 1] != L'\\')
        {
            current.path[len++] = L'\\';
            current.path[len] = 0;
        }
        wchar_t pattern[PathSize];
        memcpy(pattern, current.path, len * sizeof(wchar_t));
        pattern[len] = L'*';
        pattern[len + 1] = 0;
        WIN32_FIND_DATAW file;
        HANDLE scan = FindFirstFileW(pattern, &file);
        if (scan == INVALID_HANDLE_VALUE)
        {
            ++skipped;
            continue;
        }
        do
        {
            if (!wcscmp(file.cFileName, L".") || !wcscmp(file.cFileName, L".."))
                continue;
            Folder child = {};
            if ((file.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) ||
                len + wcslen(file.cFileName) >= PathSize)
            {
                ++skipped;
                continue;
            }
            memcpy(child.path, current.path, len * sizeof(wchar_t));
            memcpy(child.path + len, file.cFileName, (wcslen(file.cFileName)+1) * sizeof(wchar_t));
            if (file.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
            {
                pending.Add(child);
                continue;
            }
            if (!AudioExtension(file.cFileName) || (!file.nFileSizeHigh && !file.nFileSizeLow))
                continue;
            Track track;
            if (!WideCharToMultiByte(CP_UTF8, 0, child.path, -1, track.path, PathSize, nullptr, nullptr)
                || Duplicate(track.path))
            {
                ++skipped;
                continue;
            }
            const char* relative = ProjectPath(track.path);
            if (relative != track.path)
                memmove(track.path, relative, strlen(relative) + 1);
            *wcsrchr(file.cFileName, L'.') = 0;
            if (!*file.cFileName || !WideCharToMultiByte(CP_UTF8, 0, file.cFileName, -1, track.title, TitleSize, nullptr, nullptr))
                Copy(track.title, "Untitled");
            if (*category)
                Copy(track.category, category);
            if (!Add(track))
                ++skipped;
        } while (FindNextFileW(scan, &file));
        if (GetLastError() != ERROR_NO_MORE_FILES)
            ++skipped;
        FindClose(scan);
    }
    return tracks.Size() - before;
}
