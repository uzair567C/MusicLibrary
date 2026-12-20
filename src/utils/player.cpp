#include "player.hpp"
#include <windows.h>
#include <cstdlib>
#include <cstdio>

// Load the small part of VLC 3's C API that the CLI uses. No SDK or link library needed.
namespace vlc
{
    HMODULE dll = nullptr;
    void* instance = nullptr;
    void* (*create)(int, const char* const*);
    void (*release)(void*);
    void* (*file)(void*, const char*);
    void* (*url)(void*, const char*);
    void (*releaseMedia)(void*);
    void* (*player)(void*);
    void (*releasePlayer)(void*);
    int (*play)(void*);
    void (*pause)(void*);
    void (*stop)(void*);
    int (*state)(void*);
    long long (*length)(void*);
    int (*volume)(void*, int);

    enum State { Idle, Opening, Buffering, Playing, Paused, Stopped, Ended, Error };

    template <typename T>
    bool Bind(T& function, const char* name)
    {
        function = reinterpret_cast<T>(GetProcAddress(dll, name));
        return function != nullptr;
    }

    bool Open()
    {
        if (instance)
            return true;
        if (dll)
            return false;
        dll = LoadLibraryExW(L"C:\\Program Files\\VideoLAN\\VLC\\libvlc.dll", nullptr,
                             LOAD_WITH_ALTERED_SEARCH_PATH);
        if (!dll || !Bind(create, "libvlc_new") || !Bind(release, "libvlc_release")
            || !Bind(file, "libvlc_media_new_path") || !Bind(url, "libvlc_media_new_location")
            || !Bind(releaseMedia, "libvlc_media_release")
            || !Bind(player, "libvlc_media_player_new_from_media")
            || !Bind(releasePlayer, "libvlc_media_player_release")
            || !Bind(play, "libvlc_media_player_play") || !Bind(stop, "libvlc_media_player_stop")
            || !Bind(pause, "libvlc_media_player_pause") || !Bind(state, "libvlc_media_player_get_state")
            || !Bind(length, "libvlc_media_player_get_length") || !Bind(volume, "libvlc_audio_set_volume"))
            return false;

        const char* options[] = { "--no-video", "--quiet", "--no-media-library",
#ifdef SILENT_TEST
            "--aout=dummy",
#endif
        };
        instance = create(sizeof(options) / sizeof(options[0]), options);
        return instance != nullptr;
    }
}

Player::~Player()
{
    Stop();
    if (vlc::instance)
        vlc::release(vlc::instance);
    if (vlc::dll)
        FreeLibrary(vlc::dll);
    vlc::instance = nullptr;
    vlc::dll = nullptr;
}

void Player::Stop()
{
    if (mediaPlayer)
    {
        vlc::stop(mediaPlayer);
        vlc::releasePlayer(mediaPlayer);
    }
    mediaPlayer = nullptr;
    current = 0;
    counted = false;
}

bool Player::Start(int id, bool remember)
{
    Track* track = library.Get(id);
    if (!track)
        return false;
    bool online = IsURL(track->path);
    char absolute[PathSize];
    if (!online && !LocalPath(track->path, absolute))
    {
        std::cout << "\nMissing or unsupported file for #" << id << ". Edit its path in option 6.\n";
        return false;
    }
    if (!vlc::Open())
    {
        std::cout << "\nPlayback requires 64-bit VLC 3 in C:\\Program Files\\VideoLAN\\VLC.\n";
        return false;
    }
    void* media = online ? vlc::url(vlc::instance, track->path) : vlc::file(vlc::instance, absolute);
    if (!media)
        return false;
    void* next = vlc::player(media);
    vlc::releaseMedia(media);
    if (!next)
        return false;
    if (remember && counted && current != id)
        previous.Push(current);
    Stop();
    mediaPlayer = next;
    current = id;
    if (vlc::play(mediaPlayer) != 0)
    {
        Stop();
        return false;
    }
    Volume(volume);
    std::cout << "\nOpening #" << id << "  " << track->title << '\n';
    return true;
}

void Player::Play(int id)
{
    if (!Start(id, true))
        std::cout << "Could not start track #" << id << ".\n";
}

void Player::ClearQueue()
{
    while (!queue.IsEmpty())
        queue.DeQueue();
}

void Player::Forget(int id)
{
    if (current == id)
        Stop();
    int count = queue.GetSize();
    for (int i = 0; i < count; ++i)
    {
        int next = queue.Peek();
        queue.DeQueue();
        if (next != id)
            queue.EnQueue(next);
    }
}

void Player::Advance()
{
    while (!queue.IsEmpty())
    {
        int position = shuffle ? 1 + rand() % queue.GetSize() : 1;
        const NodeQueue<int>* node = queue.First();
        for (int i = 1; i < position; ++i)
            node = node->next;
        int id = node->data;
        queue.RemoveAt(position);
        if (Start(id, true))
            return;
    }
    Stop();
}

void Player::Next()
{
    if (queue.IsEmpty())
        std::cout << "Queue is empty. Add tracks with option 9.\n";
    else
        Advance();
}

void Player::Previous()
{
    while (!previous.IsEmpty())
    {
        int id = previous.Top();
        previous.Pop();
        if (Start(id, false))
            return;
    }
    std::cout << "No previous track available.\n";
}

void Player::Pause()
{
    if (mediaPlayer)
        vlc::pause(mediaPlayer);
}

void Player::Volume(int value)
{
    if (value >= 0 && value <= 100)
        volume = value;
    if (mediaPlayer)
        vlc::volume(mediaPlayer, volume);
}

const char* Player::Status() const
{
    if (!mediaPlayer)
        return "Stopped";
    int state = vlc::state(mediaPlayer);
    if (state == vlc::Paused)
        return "Paused";
    return state == vlc::Playing ? "Playing" : "Opening";
}

// The console input loop calls this while waiting for a key.
void Player::Tick()
{
    if (!mediaPlayer)
        return;
    int state = vlc::state(mediaPlayer);
    if (state == vlc::Playing && !counted)
    {
        counted = true;
        Volume(volume);
        Track* track = library.Get(current);
        history.Push(current);
        if (track->plays < INT_MAX)
            ++track->plays;
        long long seconds = vlc::length(mediaPlayer) / 1000;
        if (seconds > 0 && !track->duration[0])
            sprintf_s(track->duration, "%lld:%02lld", seconds / 60, seconds % 60);
        library.SaveTracks();
    }
    if (state == vlc::Ended || state == vlc::Error || state == vlc::Stopped)
    {
        if (!counted || state == vlc::Error)
            std::cout << "\nVLC could not play #" << current << ". Check the file or URL.\n";
        else if (repeat && state == vlc::Ended && Start(current, false))
            return;
        Advance();
    }
}
