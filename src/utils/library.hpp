#pragma once
#include "../models/Playlist.h"
#include "../data_structures/dynamicarray.h"
#include "../data_structures/hashmap.h"

bool IsURL(const char* path);
bool LocalPath(const char* input, char (&path)[PathSize], bool directory = false);
int Number(const char* text); // -1 means invalid.

class MusicLibrary
{
    HashMap<int> index; // track ID -> position in the resizable array
    int nextID = 1;
    int ScanFolder(const char* folder, const char* category, int& skipped);

public:
    DynamicArray<Track> tracks;
    DynamicArray<Playlist*> lists;

    ~MusicLibrary()
    {
        for (Playlist* list : lists)
            delete list;
    }

    Track* Get(int id)
    {
        const int* position = index.Get(id);
        return position ? &tracks[*position] : nullptr;
    }

    Playlist* FindList(const char* name)
    {
        for (Playlist* list : lists)
            if (_stricmp(list->name, name) == 0)
                return list;
        return nullptr;
    }

    bool Add(Track track);
    bool Duplicate(const char* path, int exceptID = 0) const;
    void Remove(int id);
    int Import(const char* folder, const char* category, int& skipped);
    bool Load();
    void SaveTracks() const;
    void SaveLists() const;
};

enum SearchField { Title, Artist, Category, Prefix };
bool Matches(const Track& track, SearchField field, const char* query);
void Suggestions(const MusicLibrary& library, const char* query, DynamicArray<int>& ids);
