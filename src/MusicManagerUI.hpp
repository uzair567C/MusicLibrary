#pragma once
#include "raylib.h"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>
#include <utility>

// Public data contract. Populate this snapshot from your backend.
struct Track {
    int id = -1;
    std::string title, artist, album, filePath;
    float duration = 0;
    bool favorite = false;
};

struct Playlist {
    int id = -1;
    std::string name;
    std::vector<int> trackIds;
};

struct PlayerState {
    std::vector<Track> tracks;
    std::vector<Playlist> playlists;
    std::vector<int> queue;
    int currentTrackId = -1;
    bool playing = false, shuffle = false, repeat = false, muted = false;
    float position = 0, volume = 0.8f;
    std::string status;
};

enum class ActionType {
    PlayTrack, TogglePlay, Previous, Next, Seek, SetVolume,
    ToggleShuffle, ToggleRepeat, ToggleMute, ToggleFavorite,
    RequestImport, ImportFile, AddToQueue, RemoveFromQueue, ClearQueue,
    CreatePlaylist, AddToPlaylist, RemoveFromPlaylist, DeletePlaylist
};

struct Action {
    ActionType type;
    int trackId = -1;
    int playlistId = -1;
    float value = 0;                 // Seconds for Seek, 0..1 for volume
    std::string text;                // File path or playlist name
};

class MusicManagerUI {
public:
    // Call once per frame between BeginDrawing() and EndDrawing().
    // No audio or persistent storage is owned by this class.
    std::vector<Action> Draw(const PlayerState& state) {
        events.clear();
        mouse = GetMousePosition();
        click = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
        blocked = modal != Modal::None;
        w = static_cast<float>(GetScreenWidth());
        h = static_cast<float>(GetScreenHeight());
        bodyBottom = h - 110;
        ClearBackground(bg);
        // Validate the currently selected playlist after a backend deletion.
        if (page == Page::Playlist && !FindPlaylist(state, playlistId)) Go(Page::Library);

        UpdateInput(state);
        DrawSidebar(state);
        DrawMain(state);
        DrawPlayer(state);
        DrawModal(state);

        if (IsFileDropped()) {
            FilePathList files = LoadDroppedFiles();
            for (unsigned int i = 0; i < files.count; ++i)
                Emit(ActionType::ImportFile, -1, -1, 0, files.paths[i]);
            UnloadDroppedFiles(files);
        }
        return events;
    }

private:
    enum class Page { Library, Favorites, Queue, Playlist };
    enum class Modal { None, NewPlaylist, ChoosePlaylist };
    Page page = Page::Library;
    Modal modal = Modal::None;
    int playlistId = -1, modalTrack = -1;
    std::string query, playlistName;
    bool searchFocus = false, sorted = false;
    float scroll = 0, sideScroll = 0, pickerScroll = 0;
    bool click = false, blocked = false;
    int activeSlider = 0;
    Vector2 mouse{};
    float w = 1120, h = 720, bodyBottom = 610;
    std::vector<Action> events;

    static constexpr float sidebar = 218;
    static constexpr Color bg{16,18,24,255};
    static constexpr Color side{21,24,32,255};
    static constexpr Color panel{25,29,39,255};
    static constexpr Color raised{35,41,54,255};
    static constexpr Color line{45,51,66,255};
    static constexpr Color primary{166,141,255,255};
    static constexpr Color ink{241,243,249,255};
    static constexpr Color muted{154,164,183,255};
    static constexpr Color danger{246,133,150,255};

    static Rectangle R(float x, float y, float width, float height) {
        return {x,y,width,height};
    }
    static void Fill(Rectangle r, Color c) { DrawRectangleRec(r,c); }
    static void Round(Rectangle r, Color c, float roundness = .25f) {
        DrawRectangleRounded(r, roundness, 8, c);
    }
    static void Text(const std::string& s, float x, float y, int size=18, Color c=ink) {
        DrawText(s.c_str(), static_cast<int>(x), static_cast<int>(y), size, c);
    }
    static std::string Fit(const std::string& s, float maxWidth, int size) {
        if (maxWidth <= 0) return "";
        if (MeasureText(s.c_str(), size) <= maxWidth) return s;
        std::string result = s;
        // Remove complete UTF-8 codepoints, not individual continuation bytes.
        while (!result.empty()) {
            std::size_t i = result.size()-1;
            while (i > 0 && (static_cast<unsigned char>(result[i]) & 0xC0) == 0x80) --i;
            result.erase(i);
            if (MeasureText((result+"...").c_str(), size) <= maxWidth) return result+"...";
        }
        return "";
    }
    static void Center(const std::string& s, Rectangle r, int size, Color c) {
        Text(s, r.x+(r.width-MeasureText(s.c_str(),size))/2, r.y+(r.height-size)/2, size,c);
    }
    bool Hover(Rectangle r) const { return CheckCollisionPointRec(mouse,r); }
    bool Hit(Rectangle r, bool inModal=false) {
        if ((!blocked || inModal) && click && Hover(r)) { click=false; return true; }
        return false;
    }
    bool Button(Rectangle r, const std::string& label, bool accent=false, bool inModal=false) {
        Color base = accent ? primary : raised;
        if (Hover(r) && (!blocked || inModal)) base = accent ? Color{193,175,255,255} : Color{48,56,72,255};
        Round(r,base);
        Center(label,r,15,accent ? bg : ink);
        return Hit(r,inModal);
    }
    void Emit(ActionType type, int track=-1, int playlist=-1, float value=0, std::string text="") {
        events.push_back({type,track,playlist,value,std::move(text)});
    }
    static const Track* FindTrack(const PlayerState& s, int id) {
        for (const auto& t : s.tracks) if (t.id == id) return &t;
        return nullptr;
    }
    static const Playlist* FindPlaylist(const PlayerState& s, int id) {
        for (const auto& p : s.playlists) if (p.id == id) return &p;
        return nullptr;
    }
    static std::string Lower(std::string value) {
        for (char& c : value) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        return value;
    }
    static std::string Time(float seconds) {
        int total = static_cast<int>(std::clamp(seconds,0.0f,3599999.0f));
        char out[24];
        std::snprintf(out,sizeof(out),"%d:%02d",total/60,total%60);
        return out;
    }
    void Go(Page next, int id=-1) {
        page=next; playlistId=id; query.clear(); scroll=0; searchFocus=false;
    }

    static void MusicIcon(float x,float y,float scale,Color c) {
        DrawLineEx({x+scale*.40f,y+scale*.72f},{x+scale*.40f,y+scale*.14f},2.5f,c);
        DrawLineEx({x+scale*.40f,y+scale*.14f},{x+scale*.87f,y+scale*.06f},2.5f,c);
        DrawLineEx({x+scale*.87f,y+scale*.06f},{x+scale*.87f,y+scale*.62f},2.5f,c);
        DrawCircleV({x+scale*.28f,y+scale*.75f},scale*.15f,c);
        DrawCircleV({x+scale*.75f,y+scale*.65f},scale*.15f,c);
    }
    static void Cover(float x,float y,float size,int id) {
        const Color colors[]={{69,54,118,255},{42,84,102,255},{104,57,82,255},{48,91,77,255},{96,70,49,255}};
        const auto index = static_cast<unsigned int>(id) % 5;
        Round(R(x,y,size,size),colors[index],.22f);
        MusicIcon(x+size*.20f,y+size*.20f,size*.60f,Color{230,226,249,255});
    }
    static void Heart(float x,float y,Color c) {
        DrawCircleV({x-4,y-3},5,c);
        DrawCircleV({x+4,y-3},5,c);
        DrawTriangle({x-8,y-1},{x,y+8},{x+8,y-1},c);
    }

    static void Backspace(std::string& s) {
        if (s.empty()) return;
        std::size_t i=s.size()-1;
        while(i>0 && (static_cast<unsigned char>(s[i])&0xC0)==0x80) --i;
        s.erase(i);
    }
    void TypeText(std::string& value, std::size_t maxBytes) {
        for (int cp=GetCharPressed(); cp>0; cp=GetCharPressed()) {
            if (cp < 32 || cp==127) continue;
            int count=0;
            const char* encoded=CodepointToUTF8(cp,&count);
            if (encoded && count>0 && value.size()+static_cast<std::size_t>(count)<=maxBytes)
                value.append(encoded,count);
        }
        if (IsKeyPressed(KEY_BACKSPACE)) Backspace(value);
    }
    void UpdateInput(const PlayerState& state) {
        if (modal == Modal::NewPlaylist) TypeText(playlistName,80);
        else if (modal == Modal::None && searchFocus) {
            auto before=query;
            TypeText(query,120);
            if(before!=query) scroll=0;
        } else if (modal==Modal::None && IsKeyPressed(KEY_SPACE) && state.currentTrackId!=-1) {
            Emit(ActionType::TogglePlay);
        }
        if (IsKeyPressed(KEY_ESCAPE)) {
            modal=Modal::None;
            searchFocus=false;
        }
    }

    void Nav(Rectangle r,const std::string& label,bool selected,Page target,int id=-1) {
        if(selected) { Round(r,Color{48,42,70,255}); Fill(R(r.x,r.y+8,3,r.height-16),primary); }
        else if(Hover(r)&&!blocked) Round(r,raised);
        Text(Fit(label,r.width-25,16),r.x+15,r.y+12,16,selected?primary:muted);
        if(Hit(r)) Go(target,id);
    }
    void DrawSidebar(const PlayerState& s) {
        Fill(R(0,0,sidebar,bodyBottom),side);
        MusicIcon(23,23,28,primary);
        Text("SONORA",62,26,24);
        Text("MUSIC MANAGER",24,64,11,muted);
        if(Button(R(18,98,sidebar-36,42),"+  Import music",true)) Emit(ActionType::RequestImport);
        Text("COLLECTION",24,171,12,muted);
        Nav(R(12,194,sidebar-24,40),"Music library",page==Page::Library,Page::Library);
        Nav(R(12,239,sidebar-24,40),"Favorites",page==Page::Favorites,Page::Favorites);
        Nav(R(12,284,sidebar-24,40),"Play queue",page==Page::Queue,Page::Queue);
        Fill(R(20,340,sidebar-40,1),line);
        Text("PLAYLISTS",24,362,12,muted);
        if(Button(R(sidebar-49,350,31,29),"+")) {
            modal=Modal::NewPlaylist; playlistName.clear(); searchFocus=false; blocked=true;
        }
        const float top=392, bottom=bodyBottom-44;
        const float available=std::max(0.0f,bottom-top);
        float maxScroll=std::max(0.0f,s.playlists.size()*39.0f-available);
        if(Hover(R(0,top,sidebar,available))&&!blocked)
            sideScroll-=GetMouseWheelMove()*36;
        sideScroll=std::clamp(sideScroll,0.0f,maxScroll);
        BeginScissorMode(0,static_cast<int>(top),static_cast<int>(sidebar),static_cast<int>(available));
        for(std::size_t i=0;i<s.playlists.size();++i) {
            const auto& p=s.playlists[i];
            float y=top+i*39-sideScroll;
            if(y+37<=top||y>=bottom) continue;
            // Prevent hidden portions of rows from accepting clicks.
            bool saved=blocked;
            if(mouse.y<top||mouse.y>=bottom) blocked=true;
            Nav(R(12,y,sidebar-24,37),p.name,page==Page::Playlist&&playlistId==p.id,Page::Playlist,p.id);
            blocked=saved;
        }
        EndScissorMode();
        Text(std::to_string(s.tracks.size())+" tracks in library",24,bodyBottom-26,12,muted);
    }

    struct Row { const Track* track; };
    std::vector<Row> Visible(const PlayerState& s) {
        std::vector<Row> rows;
        auto add=[&](const Track* t){
            if(!t) return;
            std::string hay=Lower(t->title+" "+t->artist+" "+t->album);
            if(query.empty()||hay.find(Lower(query))!=std::string::npos) rows.push_back({t});
        };
        if(page==Page::Queue) for(int id:s.queue) add(FindTrack(s,id));
        else if(page==Page::Playlist) {
            if(const auto* p=FindPlaylist(s,playlistId))
                for(int id:p->trackIds) add(FindTrack(s,id));
        } else {
            for(const auto& t:s.tracks) if(page!=Page::Favorites||t.favorite) add(&t);
        }
        if(sorted && page!=Page::Queue)
            std::stable_sort(rows.begin(),rows.end(),[](Row a,Row b){return Lower(a.track->title)<Lower(b.track->title);});
        return rows;
    }
    void DrawMain(const PlayerState& s) {
        const float x=sidebar+26, right=w-26, width=right-x;
        std::string heading="Music library", subtitle="Browse and organize your local audio collection.";
        if(page==Page::Favorites){heading="Favorites";subtitle="Your saved tracks in one place.";}
        if(page==Page::Queue){heading="Play queue";subtitle="Tracks waiting to be played.";}
        if(page==Page::Playlist){const auto* p=FindPlaylist(s,playlistId);heading=p?p->name:"Playlist";subtitle="Your hand-picked music collection.";}
        Text("YOUR COLLECTION",x,23,12,primary);
        Text(Fit(heading,width-260,30),x,44,30);
        Text(Fit(subtitle,width-25,15),x,88,15,muted);

        Rectangle search=R(right-245,37,245,39);
        Round(search,raised,.32f);
        DrawCircleLines(static_cast<int>(search.x+17),static_cast<int>(search.y+18),5,muted);
        DrawLineEx({search.x+21,search.y+22},{search.x+26,search.y+27},1.5f,muted);
        Text(Fit(query.empty()?"Search music...":query,search.width-60,15),search.x+35,search.y+12,15,query.empty()?muted:ink);
        if(searchFocus) DrawRectangleLinesEx(search,1,primary);
        if(!query.empty()&&Button(R(right-29,search.y+8,22,23),"x")){query.clear();scroll=0;searchFocus=true;}
        else if(Hit(search)) searchFocus=true;
        else if(click&&!blocked) searchFocus=false;

        auto rows=Visible(s);
        Rectangle info=R(x,121,width,80);
        Round(info,panel,.18f);
        Text(std::to_string(rows.size())+(rows.size()==1?" track":" tracks"),x+17,140,22);
        float total=0;
        for(const auto& row:rows) total+=row.track->duration;
        Text("Total time: "+Time(total),x+18,171,13,muted);
        if(page==Page::Queue) {
            if(Button(R(right-129,144,111,34),"Clear queue")) Emit(ActionType::ClearQueue);
        } else if(page==Page::Playlist) {
            if(Button(R(right-151,144,133,34),"Delete playlist")) Emit(ActionType::DeletePlaylist,-1,playlistId);
        } else {
            if(Button(R(right-126,144,108,34),sorted?"Title A-Z":"Sort: default")){sorted=!sorted;scroll=0;}
        }
        const float titleX=x+72, artistX=x+width*.50f, timeX=right-185;
        Text("#",x+12,217,12,muted);
        Text("TITLE / ALBUM",titleX,217,12,muted);
        Text("ARTIST",artistX,217,12,muted);
        Text("TIME",timeX,217,12,muted);
        Fill(R(x,238,width,1),line);
        const float top=245,bottom=bodyBottom-28,rowHeight=63;
        const float viewport=std::max(0.0f,bottom-top);
        const float maxScroll=std::max(0.0f,rows.size()*rowHeight-viewport);
        if(Hover(R(x,top,width,viewport))&&!blocked) scroll-=GetMouseWheelMove()*50;
        scroll=std::clamp(scroll,0.0f,maxScroll);
        if(rows.empty()) {
            Text(query.empty()?"No tracks here yet.":"No matching tracks.",x+12,top+32,20);
            Text(query.empty()?"Import music or add tracks from the library.":"Try a different title, artist or album.",x+12,top+61,15,muted);
        }
        BeginScissorMode(static_cast<int>(x),static_cast<int>(top),static_cast<int>(width),static_cast<int>(viewport));
        for(std::size_t i=0;i<rows.size();++i) {
            const Track& t=*rows[i].track;
            float y=top+i*rowHeight-scroll;
            if(y+rowHeight<=top||y>=bottom) continue;
            Rectangle row=R(x,y,width-5,rowHeight-5);
            bool over=Hover(row)&&mouse.y>=top&&mouse.y<bottom&&!blocked;
            bool current=t.id==s.currentTrackId;
            if(current||over) Round(row,current?Color{41,35,61,255}:panel,.18f);
            Text(std::to_string(i+1),x+12,y+22,13,current?primary:muted);
            Cover(x+36,y+9,40,t.id);
            Text(Fit(t.title,artistX-titleX-24,16),titleX+12,y+12,16,current?primary:ink);
            Text(Fit(t.album,artistX-titleX-24,12),titleX+12,y+34,12,muted);
            Text(Fit(t.artist,timeX-artistX-14,14),artistX,y+22,14,muted);
            Text(Time(t.duration),timeX,y+22,14,muted);
            // Handle controls first so their clicks don't also select a track.
            bool before=blocked;
            if(mouse.y<top||mouse.y>=bottom) blocked=true;
            Rectangle heart=R(right-137,y+11,32,34);
            if(Hover(heart)&&!blocked) Round(heart,raised);
            Heart(heart.x+16,heart.y+18,t.favorite?primary:muted);
            if(Hit(heart)) Emit(ActionType::ToggleFavorite,t.id);
            if(page==Page::Queue) {
                if(Button(R(right-101,y+11,42,34),"X")) Emit(ActionType::RemoveFromQueue,t.id);
            } else if(page==Page::Playlist) {
                if(Button(R(right-101,y+11,42,34),"X")) Emit(ActionType::RemoveFromPlaylist,t.id,playlistId);
            } else {
                if(Button(R(right-101,y+11,42,34),"+ Q")) Emit(ActionType::AddToQueue,t.id);
            }
            if(Button(R(right-55,y+11,42,34),"+ P")) {
                modal=Modal::ChoosePlaylist;modalTrack=t.id;pickerScroll=0;searchFocus=false;blocked=true;before=true;
            }
            if(over&&Hit(row)) Emit(ActionType::PlayTrack,t.id);
            blocked=before;
        }
        EndScissorMode();
        if(maxScroll>0) {
            float thumb=std::max(25.0f,viewport*viewport/(rows.size()*rowHeight));
            Round(R(right-3,top+(viewport-thumb)*scroll/maxScroll,3,thumb),muted,1);
        }
        std::string status=s.status.empty()?"Drag audio files here to import  |  + Q: queue  |  + P: playlist":s.status;
        Text(Fit(status,width,12),x,bodyBottom-19,12,muted);
    }

    bool Slider(Rectangle r,float value,int id,float& result) {
        value=std::clamp(value,0.0f,1.0f);
        Round(r,line,1);
        if(value>0) Round(R(r.x,r.y,r.width*value,r.height),primary,1);
        DrawCircleV({r.x+r.width*value,r.y+r.height/2},5,ink);
        Rectangle hit=R(r.x-5,r.y-11,r.width+10,r.height+22);
        if(Hit(hit)) activeSlider=id;
        if(!IsMouseButtonDown(MOUSE_BUTTON_LEFT)&&activeSlider==id) activeSlider=0;
        if(activeSlider==id && !blocked && IsMouseButtonDown(MOUSE_BUTTON_LEFT)){
            result=std::clamp((mouse.x-r.x)/r.width,0.0f,1.0f);
            return true;
        }
        return false;
    }
    void DrawPlayer(const PlayerState& s) {
        float y=bodyBottom;
        Fill(R(0,y,w,110),side);
        Fill(R(0,y,w,1),line);
        const Track* current=FindTrack(s,s.currentTrackId);
        Cover(24,y+28,53,current?current->id:0);
        Text(Fit(current?current->title:"Nothing playing",190,17),91,y+32,17);
        Text(Fit(current?current->artist:"Select a track to begin",190,13),91,y+56,13,muted);

        float center=w/2;
        if(Button(R(center-144,y+13,48,34),"SHF",s.shuffle)) Emit(ActionType::ToggleShuffle);
        if(Button(R(center-86,y+13,46,34),"|<")) Emit(ActionType::Previous);
        Rectangle play=R(center-24,y+5,48,48);
        Round(play,primary,1);
        if(s.playing) { Fill(R(center-6,y+19,4,20),bg); Fill(R(center+3,y+19,4,20),bg); }
        else DrawTriangle({center-6,y+17},{center-6,y+41},{center+12,y+29},bg);
        if(Hit(play)) Emit(ActionType::TogglePlay);
        if(Button(R(center+40,y+13,46,34),">|")) Emit(ActionType::Next);
        if(Button(R(center+96,y+13,48,34),"RPT",s.repeat)) Emit(ActionType::ToggleRepeat);
        float duration=current?current->duration:0;
        float progress=duration>0?s.position/duration:0;
        const float sliderWidth=std::min(360.0f,w-660);
        const float sx=center-sliderWidth/2;
        Text(Time(s.position),sx-45,y+73,13,muted);
        float seek=0;
        if(Slider(R(sx,y+77,sliderWidth,5),progress,1,seek)&&duration>0) Emit(ActionType::Seek,-1,-1,seek*duration);
        Text(Time(duration),sx+sliderWidth+12,y+73,13,muted);
        const float vx=w-150;
        if(Button(R(vx-49,y+31,42,32),s.muted?"OFF":"VOL")) Emit(ActionType::ToggleMute);
        float volume=0;
        if(Slider(R(vx,y+45,121,5),s.muted?0:s.volume,2,volume)) Emit(ActionType::SetVolume,-1,-1,volume);
        Text(std::to_string(static_cast<int>(std::clamp(s.volume,0.0f,1.0f)*100))+"%",vx+43,y+62,12,muted);
    }

    void DrawModal(const PlayerState& s) {
        if(modal==Modal::None) return;
        Fill(R(0,0,w,h),Color{0,0,0,160});
        const float width=420, height=modal==Modal::NewPlaylist?215:350;
        float x=(w-width)/2,y=(h-height)/2;
        Round(R(x,y,width,height),panel,.10f);
        Text(modal==Modal::NewPlaylist?"Create playlist":"Add to playlist",x+24,y+23,23);
        if(Button(R(x+width-52,y+17,31,30),"X",false,true)) {modal=Modal::None;return;}
        if(modal==Modal::NewPlaylist) {
            Text("Playlist name",x+24,y+66,14,muted);
            Rectangle field=R(x+24,y+90,width-48,43);
            Round(field,raised);
            DrawRectangleLinesEx(field,1,primary);
            Text(Fit(playlistName.empty()?"Type a name":playlistName,field.width-22,16),field.x+12,field.y+13,16,playlistName.empty()?muted:ink);
            bool submit=Button(R(x+width-146,y+157,122,36),"Create",true,true)||IsKeyPressed(KEY_ENTER);
            if(submit && playlistName.find_first_not_of(" \t")!=std::string::npos) {
                Emit(ActionType::CreatePlaylist,-1,-1,0,playlistName);
                modal=Modal::None;
            }
            return;
        }
        if(s.playlists.empty()) {Text("Create a playlist in the sidebar first.",x+24,y+85,16,muted);return;}
        // Scrollable playlist picker.
        float top=y+66, visible=height-89;
        Rectangle area=R(x+24,top,width-48,visible);
        if(Hover(area)) pickerScroll-=GetMouseWheelMove()*40;
        pickerScroll=std::clamp(pickerScroll,0.0f,std::max(0.0f,s.playlists.size()*45.0f-visible));
        BeginScissorMode(static_cast<int>(area.x),static_cast<int>(area.y),static_cast<int>(area.width),static_cast<int>(area.height));
        for(std::size_t i=0;i<s.playlists.size();++i) {
            float rowY=top+i*45-pickerScroll;
            if(rowY+38<top||rowY>=top+visible) continue;
            Rectangle r=R(x+24,rowY,width-48,38);
            std::string name=Fit(s.playlists[i].name,width-75,15);
            if(mouse.y>=top&&mouse.y<top+visible) {
                if(Button(r,name,false,true)){
                    Emit(ActionType::AddToPlaylist,modalTrack,s.playlists[i].id);
                    modal=Modal::None;
                }
            } else {
                Round(r,raised);Center(name,r,15,ink);
            }
        }
        EndScissorMode();
    }
};
