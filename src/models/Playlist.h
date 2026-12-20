#pragma once
#include <cstring>
#include <iostream>
#include "../data_structures/doublylinkedlist.h"

const int PathSize = 4096;
const int TitleSize = 512;

// Reject overlong text instead of silently shortening paths or metadata.
template <int N>
bool Copy(char (&dest)[N], const char* source)
{
    if (strlen(source) >= N)
        return false;
    memcpy(dest, source, strlen(source) + 1);
    return true;
}

struct Track
{
    int id = 0;
    char title[TitleSize] = {};
    char artist[512] = {};
    char path[PathSize] = {};
    char duration[32] = {};
    int plays = 0;
    char category[128] = "Uncategorized";

    Track() = default;
    Track(const char* name, const char* by, const char* file, const char* time, int count = 0)
    {
        Copy(title, name);
        Copy(artist, by);
        Copy(path, file);
        Copy(duration, time);
        plays = count;
    }

    void Display() const
    {
        std::cout << "#" << id << "  " << title << " - " << (artist[0] ? artist : "Unknown")
                  << "  [" << category << "]  " << (duration[0] ? duration : "--:--")
                  << "  Plays " << plays << '\n';
    }
};

struct Playlist
{
    char name[128] = {};
    DoublyLinkedList tracks;
};
