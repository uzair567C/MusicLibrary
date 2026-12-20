#pragma once
#include "player.hpp"

class Console
{
    Player& player;
    bool interactive;
    int Key();

public:
    explicit Console(Player& playback);
    void Read(const char* prompt, char* result, int capacity);
    int Ask(const char* prompt);
    int Complete(MusicLibrary& library);
};
