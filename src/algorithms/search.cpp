#include "../utils/library.hpp"

// Substring search can match anywhere inside the selected field.
bool Matches(const Track& track, SearchField field, const char* query)
{
    size_t length = strlen(query);
    if (field == Prefix)
        return CompareText(track.title, query, length) == 0;

    const char* text = track.title;
    if (field == Artist)
        text = track.artist;
    if (field == Category)
        text = track.category;

    for (; *text; ++text)
        if (CompareText(text, query, length) == 0)
            return true;
    return length == 0;
}

void Suggestions(const MusicLibrary& library, const char* query, DynamicArray<int>& ids)
{
    library.titles.Prefix(query, ids);
}
