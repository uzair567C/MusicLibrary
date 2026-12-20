#pragma once
#include "library.hpp"
#include "../data_structures/queuesll.h"
#include "../data_structures/stacksll.h"

class Player
{
    MusicLibrary& library;
    void* mediaPlayer = nullptr;
    int current = 0;
    bool counted = false;
    StackSLL<int> previous;
    DoublyLinkedList loop;
    PlaylistNode* cursor = nullptr;
    bool Eligible(int id);
    void StepLoop(bool backwards);
    void CloseMedia();
    bool Start(int id, bool remember);
    void Advance();

public:
    QueueSLL<int> queue;
    StackSLL<int> history;
    int volume = 70;
    bool repeat = false;
    bool shuffle = false;

    explicit Player(MusicLibrary& source) : library(source) {}
    ~Player();
    Player(const Player&) = delete;
    Player& operator=(const Player&) = delete;
    void Play(int id);
    void Next();
    void Previous();
    void Stop();
    void Pause();
    void Volume(int value);
    void Tick();
    void ClearQueue();
    void Loop(const DoublyLinkedList& list);
    void EndLoop();
    bool Looping() const { return loop.size > 0; }
    void Forget(int id);
    int Current() const { return current; }
    const char* Status() const;
};
