#include "console.hpp"
#include <windows.h>
#include <conio.h>
#include <cstdio>

using std::cout;

Console::Console(Player& playback) : player(playback)
{
    DWORD mode;
    interactive = GetConsoleMode(GetStdHandle(STD_INPUT_HANDLE), &mode) != 0;
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    if (interactive && GetConsoleMode(out, &mode))
        SetConsoleMode(out, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
}

enum KeyCode { Up = -1, Down = -2, Ignore = -3 };

int Console::Key()
{
    while (!_kbhit())
    {
        player.Tick();
        Sleep(35);
    }
    int ch = _getwch();
    if (ch == 0 || ch == 224)
    {
        int key = _getwch();
        if (key == 72)
            return Up;
        if (key == 80)
            return Down;
        return Ignore;
    }
    return ch;
}

// Backspace removes a whole UTF-8 character, including its continuation bytes.
static bool Edit(char* text, int capacity, int key, bool echo)
{
    int len = (int)strlen(text);
    if (key == 8 && len)
    {
        do
            --len;
        while (len > 0 && (text[len] & 0xc0) == 0x80);
        text[len] = 0;
        if (echo)
            cout << "\b \b";
    }
    else if (key >= 32)
    {
        wchar_t ch = (wchar_t)key;
        char bytes[5] = {};
        int count = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, &ch, 1, bytes, 4, nullptr, nullptr);
        if (count && len + count < capacity)
        {
            memcpy(text + len, bytes, count + 1);
            if (echo)
                cout << bytes;
        }
        else
            return false;
    }
    return true;
}

void Console::Read(const char* prompt, char* result, int capacity)
{
    while (true)
    {
        player.Tick();
        cout << prompt << std::flush;
        *result = 0;
        if (interactive)
        {
            int key;
            bool valid = true;
            while ((key = Key()) != '\r')
            {
                if (key == 27)
                {
                    *result = 0;
                    break;
                }
                if (!Edit(result, capacity, key, true))
                    valid = false;
                cout.flush();
            }
            cout << '\n';
            if (!valid)
            {
                cout << "Input too long or invalid. Try again.\n";
                continue;
            }
        }
        else if (!std::cin.getline(result, capacity))
        {
            if (std::cin.eof())
                throw 0;
            std::cin.clear();
            std::cin.ignore(1000000, '\n');
            cout << "Input too long. Try again.\n";
            continue;
        }
        size_t length = strlen(result);
        while (length && (result[length - 1] == ' ' || result[length - 1] == '\t'))
            result[--length] = 0;
        if (*result != ' ' && *result != '\t')
            return;
        int start = 0;
        while (result[start] == ' ' || result[start] == '\t')
            ++start;
        memmove(result, result + start, length - start + 1);
        return;
    }
}

int Console::Ask(const char* prompt)
{
    char input[32];
    Read(prompt, input, sizeof input);
    return *input ? Number(input) : 0;
}

static void Row(const char* text)
{
    CONSOLE_SCREEN_BUFFER_INFO screen = {};
    int width = 78;
    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &screen))
        width = screen.srWindow.Right - screen.srWindow.Left;
    int length = (int)strlen(text);
    if (length > width)
    {
        length = width;
        while (length > 0 && (text[length] & 0xc0) == 0x80)
            --length;
    }
    cout << "\r\x1b[2K";
    cout.write(text, length);
}

int Console::Complete(MusicLibrary& library)
{
    char query[TitleSize] = {};
    DynamicArray<int> ids;
    if (!interactive)
    {
        Read("Title prefix > ", query, sizeof query);
        Suggestions(library, query, ids);
        return ids.IsEmpty() ? 0 : ids[0];
    }
    cout << "Type a title | Up/Down select | Tab completes | Enter opens | Esc cancels\n";
    int selected = 0;
    bool redraw = false;
    while (true)
    {
        Suggestions(library, query, ids);
        if (redraw)
            cout << "\x1b[5A";
        char row[1200];
        sprintf_s(row, "Title (%d) > %s", ids.Size(), query);
        Row(row);
        int start = selected < 5 ? 0 : selected - 4;
        for (int i = start; i < start + 5; ++i)
        {
            cout << '\n';
            row[0] = 0;
            if (i < ids.Size())
            {
                const Track& t = *library.Get(ids[i]);
                sprintf_s(row, "%c #%d  %s - %s", i == selected ? '>' : ' ', t.id, t.title, t.artist);
            }
            else if (i == 0)
                strcpy_s(row, "  No matches");
            Row(row);
        }
        cout.flush();
        redraw = true;
        int key = Key();
        if (key == 27 || (key == '\r' && !ids.IsEmpty()))
        {
            cout << '\n';
            return key == 27 ? 0 : ids[selected];
        }
        if (key == Up && selected > 0)
            --selected;
        else if (key == Down && selected + 1 < ids.Size())
            ++selected;
        else if (key == '\t' && !ids.IsEmpty())
        {
            int chosen = ids[selected];
            Copy(query, library.Get(chosen)->title);
            Suggestions(library, query, ids);
            selected = 0;
            while (selected + 1 < ids.Size() && ids[selected] != chosen)
                ++selected;
        }
        else if (key >= 32 || key == 8)
        {
            Edit(query, sizeof query, key, false);
            selected = 0;
        }
    }
}
