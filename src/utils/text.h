#pragma once
#include <cstring>

// Same ASCII ordering for title search, merging and duplicate checks.
inline int CompareText(const char* a, const char* b, size_t limit = (size_t)-1)
{
    for (size_t i = 0; i < limit; ++i)
    {
        unsigned char x = a[i], y = b[i];
        if (x >= 'A' && x <= 'Z')
            x += 'a' - 'A';
        if (y >= 'A' && y <= 'Z')
            y += 'a' - 'A';
        if (x != y || !x)
            return x - y;
    }
    return 0;
}
