//
// Created by alexa on 21/04/2026.
//

#include "LibraryView.h"
#include "../../model/Song.h"
#include "../../model/Podcast.h"
#include <imgui.h>
#include <algorithm>
#include <fstream>
#include <filesystem>
#include <map>
#include <sstream>
#include <stdexcept>
#include <cstring>

namespace fs = std::filesystem;

LibraryView::LibraryView(std::shared_ptr<State> state, const std::string &csvPath)
    : appState(state), csvFilePath(csvPath) {
    //clear search buffer
    std::memset(searchBuffer, 0, sizeof(searchBuffer));

    //determine library directory path
    std::string libDir = "assets/lib";
    std::string actualCsv = csvPath;

    //check if directory exists in different location
    if (!fs::exists(libDir) && fs::exists("../assets/lib")) {
        libDir = "../assets/lib";
        actualCsv = csvPath;
    }

    //if library directory exists generate csv
    if (fs::exists(libDir)) {
        generateCSVFromDirectory(libDir, actualCsv);
    }

    //load media from csv into state
    loadMediaFromCSV(actualCsv);
}

LibraryView::~LibraryView() = default;

void LibraryView::loadMediaFromCSV(const std::string &csvPath) {
    //return if no state
    if (!appState) {
        return;
    }

    //containers for media and playlists
    std::vector<std::shared_ptr<MediaResource> > library;
    std::map<std::string, Playlist> playlists;

    //open csv file
    std::ifstream file(csvPath);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open CSV file: " + csvPath);
    }

    //read each line
    std::string line;
    while (std::getline(file, line)) {
        //skip empty lines
        if (line.empty()) {
            continue;
        }

        //parse csv line
        std::vector<std::string> fields = parseCSVLine(line);
        if (fields.empty()) {
            continue;
        }

        //get type and playlist name
        std::string type = fields[0];
        std::string playlistName = fields.size() > 7 ? fields[7] : "Library";

        //create media item based on type
        std::shared_ptr<MediaResource> item;
        if (type == "Song") {
            Song song = Song::fromCsv(fields);
            item = std::make_shared<Song>(song);
        } else if (type == "Podcast") {
            Podcast podcast = Podcast::fromCsv(fields);
            item = std::make_shared<Podcast>(podcast);
        }

        //if item created add to library and playlist
        if (item) {
            library.push_back(item);
            //create playlist if not exists
            if (playlists.find(playlistName) == playlists.end()) {
                playlists.emplace(playlistName, Playlist(playlistName));
            }
            playlists[playlistName].addItem(item);
        }
    }

    file.close();

    //load into app state
    appState->loadLibrary(library, playlists);
}

std::vector<std::string> LibraryView::parseCSVLine(const std::string &line) {
    //container for fields
    std::vector<std::string> fields;
    //create stream from line
    std::stringstream ss(line);
    std::string field;

    //split by pipe character
    while (std::getline(ss, field, '|')) {
        fields.push_back(field);
    }

    return fields;
}

//search bar
void LibraryView::renderSearchBar() {
    //set input width to max
    ImGui::SetNextItemWidth(-1.0f);
    //render text input
    if (ImGui::InputText("##SearchBar", searchBuffer, sizeof(searchBuffer), ImGuiInputTextFlags_AutoSelectAll)) {
        if (appState) {
            //update state with search query
            appState->setSearchQuery(searchBuffer);
        }
    }
    //if search bar is empty show hint text
    if (searchBuffer[0] == '\0') {
        ImGui::TextDisabled("Search songs, artists, podcasts...");
    }
}

void LibraryView::renderMediaItem(const State::LibraryEntry &entry) {
    //check if entry and state are valid
    if (!entry.item || !appState) {
        return;
    }

    //check if item is currently selected
    bool isSelected = (entry.playlist == appState->getSelectedPlaylist() && entry.indexInPlaylist == appState->getSelectedIndex());

    //highlight selected item
    if (isSelected) {
        ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetStyleColorVec4(ImGuiCol_ButtonActive));
    }

    //render selectable item
    if (ImGui::Selectable(entry.item->getInfo().c_str(), isSelected, ImGuiSelectableFlags_AllowDoubleClick)) {
        //update selected item
        appState->setSelected(entry.playlist, entry.indexInPlaylist);
        //play item
        appState->playFromPlaylist(entry.playlist, entry.indexInPlaylist);
    }

    //restore style
    if (isSelected) {
        ImGui::PopStyleColor();
    }

    //show tooltip on hover
    if (ImGui::IsItemHovered()) {
        ImGui::SetTooltip("%s", entry.item->getInfo().c_str());
    }
}

void LibraryView::generateCSVFromDirectory(const std::string &directoryPath, const std::string &csvPath) {
    //open csv file for writing
    std::ofstream outFile(csvPath);
    if (!outFile.is_open()) {
        throw std::runtime_error("Failed to open CSV for writing: " + csvPath);
    }

    try {
        //iterate through all files recursively
        for (const auto &entry: fs::recursive_directory_iterator(directoryPath)) {
            //skip directories
            if (!entry.is_regular_file()) {
                continue;
            }
            auto path = entry.path();
            //get file extension
            std::string ext = path.extension().string();
            //convert to lowercase
            std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);

            //skip if not audio file
            if (ext != ".mp3" && ext != ".wav") {
                continue;
            }

            //get filename without extension
            std::string filename = path.stem().string();
            //default artist
            std::string artist = "Unknown Artist";
            //use filename as title
            std::string title = filename;

            //try to split by dash for artist name
            auto dashPos = filename.find(" - ");
            if (dashPos != std::string::npos) {
                artist = filename.substr(0, dashPos);
                title = filename.substr(dashPos + 3);
            }

            //get file path
            std::string relPath = path.string();
            //fix windows slashes
            std::replace(relPath.begin(), relPath.end(), '\\', '/');

            //determine playlist from parent directory
            std::string playlistName = "Library";
            auto parent = path.parent_path().filename().string();
            //use parent folder as playlist if valid
            if (!parent.empty() && parent != "lib" && parent != "assets") {
                playlistName = parent;
            }

            //determine if this is a podcast by checking filename
            std::string type = "Song";
            std::string lowerFilename = filename;
            std::transform(lowerFilename.begin(), lowerFilename.end(), lowerFilename.begin(), ::tolower);
            //check if filename contains podcast keyword
            if (lowerFilename.find("podcast") != std::string::npos) {
                type = "Podcast";
            }

            //write to csv file format: Type|Title|Path|PlayCount|Artist|Duration|EpisodeNumber|PlaylistName
            outFile << type << "|" << title << "|" << relPath << "|0|" << artist << "|0.0|0|" << playlistName << "\n";
        }
    } catch (const fs::filesystem_error &e) {
        throw std::runtime_error(std::string("Filesystem error: ") + e.what());
    }
}

void LibraryView::renderMediaList() {
    //if no state return
    if (!appState) {
        //if no instance return
        return;
    }

    //draw child view
    ImGui::BeginChild("MediaList", ImVec2(0, -40), true, ImGuiWindowFlags_AlwaysVerticalScrollbar);

    //if search bar is not empty
    if (searchBuffer[0] != '\0') {
        //creates a map that groups filtered entries by playlist name(key - pl.name, value - list of entities)
        std::map<std::string, std::vector<State::LibraryEntry> > grouped;
        //get filtered entries from app state
        //vector dynamic array that can grow or shrink in size
        const auto &filtered = appState->getFilteredEntries();
        for (const auto &entry: filtered) {
            //groups each entry by its playlist name
            grouped[entry.playlist].push_back(entry);
        }

        //loop through playlists and its songs, draw each through imgui tree view
        for (const auto &[name, entries]: grouped) {
            if (ImGui::TreeNodeEx(name.c_str(), ImGuiTreeNodeFlags_DefaultOpen)) {
                for (const auto &entry: entries) {
                    renderMediaItem(entry);
                }
                ImGui::TreePop();
            }
        }

        //if no matches
        if (filtered.empty()) {
            ImGui::TextDisabled("No matches found...");
        }

        //finish child drawing
        ImGui::EndChild();
        return;
    }

    //get playlist from state
    const auto &playlists = appState->getPlaylists();
    for (const auto &[name, playlist]: playlists) {
        //render tree node for playlist
        if (ImGui::TreeNodeEx(name.c_str(), ImGuiTreeNodeFlags_DefaultOpen)) {
            //get items from playlist
            const auto &items = playlist.getItems();
            for (int i = 0; i < static_cast<int>(items.size()); ++i) {
                //for each item in playlist render
                renderMediaItem({name, items[i], i});
            }
            ImGui::TreePop();
        }
    }

    ImGui::EndChild();
}

void LibraryView::render() {
    //width and height
    ImGuiIO &io = ImGui::GetIO();
    //height of player bar
    float bottomBarHeight = 80.0f;
    //library takes 30 percent of width
    float libraryWidth = io.DisplaySize.x * 0.30f;

    //ui operations
    ImGui::SetNextWindowPos(ImVec2(0, 0), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(libraryWidth, io.DisplaySize.y - bottomBarHeight), ImGuiCond_Always);
    //Begin() = push window to the stack and start appending to it
    if (ImGui::Begin("Library", nullptr, ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize)) {
        ImGui::TextUnformatted("Library");
        ImGui::Separator();

        //search bar
        ImGui::Text("Search");
        renderSearchBar();
        ImGui::Spacing();

        //media list
        renderMediaList();

        ImGui::Separator();
        if (appState) {
            //getting the size of playlist
            ImGui::Text("Playlists: %zu", appState->getPlaylists().size());
        }

        ImGui::End();
    }
}

void LibraryView::refreshLibrary() {
    //reload csv into memory
    loadMediaFromCSV(csvFilePath);
    //update search if query exists
    if (appState) {
        appState->setSearchQuery(searchBuffer);
    }
}
