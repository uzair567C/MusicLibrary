// TODO: Load song metadata, assign stable IDs and provide lookup. See TODO.md.
#pragma once

#include "../models/Playlist.h"
#include "../data_structures/hashmap.h"

class MusicLibrary
{
private:
    HashMap<Song> Songs;
    int NextID = 1;

public:
    MusicLibrary() : Songs(20) {}

    void AddSong(const Song& song)
    {
        Songs.Insert(NextID, song);
        NextID++;
    }

    const Song* GetSong(int id) const
    {
        return Songs.Get(id);
    }

    int GetCount() const
    {
        return static_cast<int>(Songs.GetCount());
    }

    bool LoadCSV(const std::string& path);

    void Display() const
    {
        for (int i = 1; i < NextID; i++)
        {
            const Song* song = Songs.Get(i);

            if (song != nullptr)
                song->Display();
        }
    }
};