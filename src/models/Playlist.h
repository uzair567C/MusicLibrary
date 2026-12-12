#ifndef PLAYLIST_H
#define PLAYLIST_H

#include <string>
#include <iostream>

class Song
{
private:
    std::string Title, Artist, FilePath, Duration;
    int PlayCount;

public:
    Song(std::string _Title = "Unknown", std::string _Artist = "Unknown", std::string _FilePath = "Unknown", std::string _Duration = "00:00", int _PlayCount = 0) : Title(_Title), Artist(_Artist), FilePath(_FilePath), Duration(_Duration), PlayCount(_PlayCount) {}
    std::string GetTitle() const { return Title; }
    std::string GetArtist() const { return Artist; }
    std::string GetFilePath() const { return FilePath; }
    std::string GetDuration() const { return Duration; }
    int GetPlayCount() const { return PlayCount; }

    void SetTitle(const std::string &_Title) { Title = _Title; }
    void SetArtist(const std::string &_Artist) { Artist = _Artist; }
    void SetFilePath(const std::string &_FilePath) { FilePath = _FilePath; }
    void SetDuration(const std::string &_Duration) { Duration = _Duration; }

    void IncrementPlayCount() { PlayCount++; }
    void Display() const
    {
        std::cout << Title << " - " << Artist << " [" << Duration << "] (Plays: " << PlayCount << ")\n";
    }
};

///@brief Reusable Node for Doubly Linked List (Active Playlist)
struct PlaylistNode
{
    Song *data;
    PlaylistNode *next;
    PlaylistNode *prev;

    PlaylistNode(Song *s) : data(s), next(nullptr), prev(nullptr) {}
};

#endif