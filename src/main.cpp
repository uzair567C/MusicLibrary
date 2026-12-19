#include "MusicManagerUI.hpp"
#include <filesystem>
#include <random>

// Demo ONLY. Replace this section with your own HashMap, player, queue,
// file importer and persistence. The UI doesn't depend on this implementation.

static Track* FindTrack(PlayerState& s, int id) {
    for (auto& t : s.tracks) if(t.id==id) return &t;
    return nullptr;
}
static Playlist* FindPlaylist(PlayerState& s, int id) {
    for (auto& p : s.playlists) if(p.id==id) return &p;
    return nullptr;
}
static void Play(PlayerState& s, int id) {
    if(FindTrack(s,id)) {
        s.currentTrackId=id;
        s.position=0;
        s.playing=true;
    }
}
static void Step(PlayerState& s, int direction) {
    if(s.tracks.empty()) return;
    if(direction>0 && !s.queue.empty()) {
        int id=s.queue.front();
        s.queue.erase(s.queue.begin());
        Play(s,id);
        return;
    }
    if(s.shuffle && s.tracks.size()>1) {
        static std::mt19937 gen(std::random_device{}());
        std::vector<int> choices;
        for(const auto& track:s.tracks)
            if(track.id!=s.currentTrackId) choices.push_back(track.id);
        std::uniform_int_distribution<std::size_t> pick(0,choices.size()-1);
        Play(s,choices[pick(gen)]);
        return;
    }
    int index=0;
    for(std::size_t i=0;i<s.tracks.size();++i)
        if(s.tracks[i].id==s.currentTrackId) index=static_cast<int>(i);
    int n=static_cast<int>(s.tracks.size());
    Play(s,s.tracks[(index+direction+n)%n].id);
}

static void HandleAction(PlayerState& s,const Action& a) {
    switch(a.type) {
    case ActionType::PlayTrack:
        Play(s,a.trackId); break;
    case ActionType::TogglePlay:
        if(s.currentTrackId==-1 && !s.tracks.empty()) Play(s,s.tracks.front().id);
        else if(FindTrack(s,s.currentTrackId)) s.playing=!s.playing;
        break;
    case ActionType::Previous: Step(s,-1); break;
    case ActionType::Next: Step(s,1); break;
    case ActionType::Seek:
        if(auto* t=FindTrack(s,s.currentTrackId)) s.position=std::clamp(a.value,0.0f,t->duration);
        break;
    case ActionType::SetVolume:
        s.volume=std::clamp(a.value,0.0f,1.0f); s.muted=false; break;
    case ActionType::ToggleShuffle: s.shuffle=!s.shuffle; break;
    case ActionType::ToggleRepeat: s.repeat=!s.repeat; break;
    case ActionType::ToggleMute: s.muted=!s.muted; break;
    case ActionType::ToggleFavorite:
        if(auto* t=FindTrack(s,a.trackId)) t->favorite=!t->favorite;
        break;
    case ActionType::RequestImport:
        s.status="Demo: drag MP3, WAV, OGG or FLAC files onto the window.";
        break;
    case ActionType::ImportFile: {
        std::filesystem::path path(a.text);
        auto ext=path.extension().string();
        std::transform(ext.begin(),ext.end(),ext.begin(),[](unsigned char c){return static_cast<char>(std::tolower(c));});
        if(ext!=".mp3" && ext!=".wav" && ext!=".ogg" && ext!=".flac") {
            s.status="Unsupported file extension: "+ext; break;
        }
        bool exists=false;
        int newId=1;
        for(const auto& t:s.tracks){newId=std::max(newId,t.id+1);if(t.filePath==a.text)exists=true;}
        if(exists) {s.status="That file is already in the library.";break;}
        s.tracks.push_back({newId,path.stem().string(),"Unknown artist","Local files",a.text,0,false});
        s.status="Imported file path (demo only): "+path.filename().string();
        break;
    }
    case ActionType::AddToQueue:
        if(FindTrack(s,a.trackId)&&std::find(s.queue.begin(),s.queue.end(),a.trackId)==s.queue.end())
            s.queue.push_back(a.trackId);
        break;
    case ActionType::RemoveFromQueue:
        s.queue.erase(std::remove(s.queue.begin(),s.queue.end(),a.trackId),s.queue.end());
        break;
    case ActionType::ClearQueue: s.queue.clear(); break;
    case ActionType::CreatePlaylist: {
        int id=1;
        for(const auto& p:s.playlists) id=std::max(id,p.id+1);
        s.playlists.push_back({id,a.text,{}});
        s.status="Created playlist: "+a.text;
        break;
    }
    case ActionType::AddToPlaylist:
        if(auto* p=FindPlaylist(s,a.playlistId)) {
            if(FindTrack(s,a.trackId)&&std::find(p->trackIds.begin(),p->trackIds.end(),a.trackId)==p->trackIds.end())
                p->trackIds.push_back(a.trackId);
            s.status="Added to "+p->name;
        }
        break;
    case ActionType::RemoveFromPlaylist:
        if(auto* p=FindPlaylist(s,a.playlistId))
            p->trackIds.erase(std::remove(p->trackIds.begin(),p->trackIds.end(),a.trackId),p->trackIds.end());
        break;
    case ActionType::DeletePlaylist:
        s.playlists.erase(std::remove_if(s.playlists.begin(),s.playlists.end(),[&](const Playlist& p){return p.id==a.playlistId;}),s.playlists.end());
        break;
    }
}

int main() {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT);
    InitWindow(1200,760,"Sonora | Music Manager");
    SetWindowMinSize(1000,650);
    SetTargetFPS(60);
    SetExitKey(KEY_NULL);  // Escape closes dialogs rather than the entire app.

    MusicManagerUI ui;
    PlayerState state;
    state.tracks={
        {1,"Midnight Drive","North Avenue","Nightfall","",222,true},
        {2,"Ocean Lights","Aster","Blue Horizon","",258,false},
        {3,"Silent Echo","The Wavelength","Echoes","",176,false},
        {4,"Beyond the Sky","Aster","Blue Horizon","",201,true},
        {5,"City Rain","North Avenue","Nightfall","",231,false},
        {6,"Paper Satellites","Lunar Lines","First Light","",192,false},
        {7,"Golden Hour","Mira Lane","Daydreams","",215,true},
        {8,"After the Storm","The Wavelength","Echoes","",246,false}
    };
    state.playlists={{1,"Late night",{1,3,5}},{2,"Focus",{2,4,7}}};
    state.queue={2,4};
    state.currentTrackId=1;
    state.status="Demo mode: no audio engine connected. Controls update preview state.";

    while(!WindowShouldClose()) {
        // Demo timer, NOT real audio playback. Replace with actual audio position.
        if(state.playing) {
            if(auto* t=FindTrack(state,state.currentTrackId)) {
                if(t->duration>0) {
                    state.position+=GetFrameTime();
                    if(state.position>=t->duration) {
                        if(state.repeat) state.position=0;
                        else Step(state,1);
                    }
                }
            }
        }

        BeginDrawing();
        auto actions=ui.Draw(state);
        EndDrawing();

        // YOUR BACKEND CONNECTION POINT:
        for(const auto& action:actions) HandleAction(state,action);
    }

    CloseWindow();
    return 0;
}
