#pragma once
#include "../utils/text.h"
#include "../models/Playlist.h"
#include "dynamicarray.h"
#include <cstdlib>

// Level 0 contains every title. Higher levels skip parts of the same order.
class TitleIndex
{
    static const int Levels = 20;
    struct Entry
    {
        char title[TitleSize] = {};
        int id = 0;
        Entry* next[Levels] = {};
    };
    Entry* head = new Entry;

    // Stop immediately before (title, id). Save each predecessor for edits.
    Entry* Before(const char* title, int id, Entry* path[]) const
    {
        Entry* here = head;
        for (int level = Levels - 1; level >= 0; --level)
        {
            while (here->next[level])
            {
                Entry* next = here->next[level];
                int order = CompareText(next->title, title);
                if (order > 0 || (order == 0 && next->id >= id))
                    break;
                here = next;
            }
            if (path)
                path[level] = here;
        }
        return here;
    }

public:
    TitleIndex() = default;
    TitleIndex(const TitleIndex&) = delete;
    TitleIndex& operator=(const TitleIndex&) = delete;

    void Insert(const Track& track)
    {
        Entry* path[Levels];
        Before(track.title, track.id, path);
        Entry* added = new Entry;
        Copy(added->title, track.title);
        added->id = track.id;
        for (int i = 0; i < Levels; ++i)
        {
            Entry* prev = path[i];
            added->next[i] = prev->next[i];
            prev->next[i] = added;
            if (rand() % 2 == 0)
                break;
        }
    }

    void Remove(const Track& track)
    {
        Entry* path[Levels];
        Before(track.title, track.id, path);
        Entry* found = path[0]->next[0];
        if (!found || found->id != track.id)
            return;
        for (int i = 0; i < Levels && path[i]->next[i] == found; ++i)
            path[i]->next[i] = found->next[i];
        delete found;
    }

    void Prefix(const char* query, DynamicArray<int>& ids) const
    {
        ids.Clear();
        size_t length = strlen(query);
        const Entry* node = Before(query, 0, nullptr)->next[0];
        while (node && CompareText(node->title, query, length) == 0)
        {
            ids.Add(node->id);
            node = node->next[0];
        }
    }

    ~TitleIndex()
    {
        while (head)
        {
            Entry* node = head;
            head = node->next[0];
            delete node;
        }
    }
};
