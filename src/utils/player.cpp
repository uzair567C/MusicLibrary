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
        const wchar_t* path = sizeof(void*) == 8 ?
            L"C:\\Program Files\\VideoLAN\\VLC\\libvlc.dll" :
            L"C:\\Program Files (x86)\\VideoLAN\\VLC\\libvlc.dll";
        dll = LoadLibraryExW(path, nullptr,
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
    EndLoop();
    CloseMedia();
}

void Player::CloseMedia()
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
        std::cout << "\nPlayback requires " << sizeof(void*)*8 << "-bit VLC 3 in its default Windows folder.\n";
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
    CloseMedia();
    mediaPlayer = next;
    current = id;
    if (vlc::play(mediaPlayer) != 0)
    {
        CloseMedia();
        return false;
    }
    Volume(volume);
    std::cout << "\nOpening #" << id << "  " << track->title << '\n';
    return true;
}

void Player::Play(int id)
{
    EndLoop();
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
    PlaylistNode* node = loop.head;
    for (int left = loop.size; left > 0; --left)
    {
        PlaylistNode* next = node->next;
        if (node->id == id)
        {
            if (node == cursor)
                cursor = loop.size == 1 ? nullptr : node->prev;
            loop.Remove(node);
        }
        node = next;
    }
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

void Player::EndLoop()
{
    cursor = nullptr;
    loop.Clear();
}

void Player::Loop(const DoublyLinkedList& list)
{
    if (!list.size)
    {
        std::cout << "Playlist is empty.\n";
        return;
    }
    EndLoop();
    ClearQueue();
    repeat = false;
    PlaylistNode* node = list.head;
    for (int i = 0; i < list.size; ++i, node = node->next)
        loop.Append(node->id);
    StepLoop(false);
}

bool Player::Eligible(int id)
{
    int last = current ? current : (history.IsEmpty() ? 0 : history.Top());
    Track* prior = library.Get(last);
    Track* next = library.Get(id);
    if (!prior || !next)
        return next != nullptr;
    if (!*prior->artist || !*next->artist)
        return last != id;
    return CompareText(prior->artist, next->artist) != 0;
}

void Player::StepLoop(bool backwards)
{
    PlaylistNode* next = cursor ? (backwards ? cursor->prev : cursor->next) : loop.head;
    if (shuffle && !backwards)
    {
        int choices = 0;
        PlaylistNode* node = loop.head;
        for (int i = 0; i < loop.size; ++i, node = node->next)
            if (Eligible(node->id) && rand() % ++choices == 0)
                next = node;
        if (!choices)
        {
            std::cout << "No different artist available. Disable shuffle to continue.\n";
            CloseMedia();
            return;
        }
    }
    for (int i = 0; i < loop.size; ++i)
    {
        if ((backwards || !shuffle || Eligible(next->id)) && Start(next->id, false))
        {
            cursor = next;
            return;
        }
        next = backwards ? next->prev : next->next;
    }
    Stop();
}

void Player::Advance()
{
    while (!queue.IsEmpty())
    {
        int position = 1, id = queue.Peek();
        if (shuffle)
        {
            // Reservoir sampling chooses one eligible entry without a second array.
            int choices = 0, i = 0;
            for (const NodeQueue<int>* node = queue.First(); node; node = node->next)
            {
                ++i;
                if (Eligible(node->data) && rand() % ++choices == 0)
                {
                    position = i;
                    id = node->data;
                }
            }
            if (!choices)
            {
                std::cout << "No different artist available. Disable shuffle to continue.\n";
                CloseMedia();
                return;
            }
        }
        queue.RemoveAt(position);
        if (Start(id, true))
            return;
    }
    if (Looping())
        StepLoop(false);
    else
        Stop();
}

void Player::Next()
{
    if (queue.IsEmpty() && !Looping())
        std::cout << "Queue is empty. Add tracks with option 9.\n";
    else
        Advance();
}

void Player::Previous()
{
    if (Looping())
    {
        StepLoop(true);
        return;
    }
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
            snprintf(track->duration, sizeof track->duration, "%d:%02d", int(seconds / 60), int(seconds % 60));
        library.SaveTracks();
    }
    if (state == vlc::Ended || state == vlc::Error || state == vlc::Stopped)
    {
        if (!counted || state == vlc::Error)
        {
            std::cout << "\nVLC could not play #" << current << ". Check the file or URL.\n";
            // A corrupt item must not restart an endless cycle of failed opens.
            if (Looping())
                EndLoop();
        }
        else if (repeat && state == vlc::Ended && Start(current, false))
            return;
        Advance();
    }
}
