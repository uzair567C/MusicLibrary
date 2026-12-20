#include "../utils/library.hpp"

// Scan the current array, so edits and removals are immediately searchable.
bool Matches(const Track& track, SearchField field, const char* query)
{
    size_t length = strlen(query);
    if (field == Prefix)
        return _strnicmp(track.title, query, length) == 0;

    const char* text = track.title;
    if (field == Artist)
        text = track.artist;
    if (field == Category)
        text = track.category;

    for (; *text; ++text)
        if (_strnicmp(text, query, length) == 0)
            return true;
    return length == 0;
}

void Suggestions(const MusicLibrary& library, const char* query, DynamicArray<int>& ids)
{
    ids.Clear();
    for (const Track& track : library.tracks)
        if (Matches(track, Prefix, query))
            ids.Add(track.id);
}
