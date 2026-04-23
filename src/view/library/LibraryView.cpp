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
    std::memset(searchBuffer, 0, sizeof(searchBuffer));

    std::string libDir = "assets/lib";
    std::string actualCsv = csvPath;

    if (!fs::exists(libDir) && fs::exists("../assets/lib")) {
        libDir = "../assets/lib";
        actualCsv = csvPath;
    }

    if (fs::exists(libDir)) {
        generateCSVFromDirectory(libDir, actualCsv);
    }

    loadMediaFromCSV(actualCsv);
}

LibraryView::~LibraryView() = default;

void LibraryView::loadMediaFromCSV(const std::string &csvPath) {
    if (!appState) {
        return;
    }

    std::vector<std::shared_ptr<MediaResource> > library;
    std::map<std::string, Playlist> playlists;

    std::ifstream file(csvPath);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open CSV file: " + csvPath);
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }

        std::vector<std::string> fields = parseCSVLine(line);
        if (fields.empty()) {
            continue;
        }

        std::string type = fields[0];
        std::string playlistName = fields.size() > 6 ? fields[6] : "Library";

        std::shared_ptr<MediaResource> item;
        if (type == "Song") {
            Song song = Song::fromCsv(fields);
            item = std::make_shared<Song>(song);
        } else if (type == "Podcast") {
            Podcast podcast = Podcast::fromCsv(fields);
            item = std::make_shared<Podcast>(podcast);
        }

        if (item) {
            library.push_back(item);
            if (playlists.find(playlistName) == playlists.end()) {
                playlists.emplace(playlistName, Playlist(playlistName));
            }
            playlists[playlistName].addItem(item);
        }
    }

    file.close();

    appState->loadLibrary(library, playlists);
}

std::vector<std::string> LibraryView::parseCSVLine(const std::string &line) {
    std::vector<std::string> fields;
    std::stringstream ss(line);
    std::string field;

    while (std::getline(ss, field, '|')) {
        fields.push_back(field);
    }

    return fields;
}

void LibraryView::renderSearchBar() {
    ImGui::SetNextItemWidth(-1.0f);
    if (ImGui::InputText("##SearchBar", searchBuffer, sizeof(searchBuffer), ImGuiInputTextFlags_AutoSelectAll)) {
        if (appState) {
            appState->setSearchQuery(searchBuffer);
        }
    }

    if (searchBuffer[0] == '\0') {
        ImGui::TextDisabled("Search songs, artists, podcasts...");
    }
}

void LibraryView::renderMediaItem(const State::LibraryEntry &entry) {
    if (!entry.item || !appState) {
        return;
    }

    bool isSelected = (entry.playlist == appState->getSelectedPlaylist() && entry.indexInPlaylist == appState->
                       getSelectedIndex());

    if (isSelected) {
        ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetStyleColorVec4(ImGuiCol_ButtonActive));
    }

    if (ImGui::Selectable(entry.item->getInfo().c_str(), isSelected, ImGuiSelectableFlags_AllowDoubleClick)) {
        appState->setSelected(entry.playlist, entry.indexInPlaylist);
        appState->playFromPlaylist(entry.playlist, entry.indexInPlaylist);
    }

    if (isSelected) {
        ImGui::PopStyleColor();
    }

    if (ImGui::IsItemHovered()) {
        ImGui::SetTooltip("%s", entry.item->getInfo().c_str());
    }
}

void LibraryView::generateCSVFromDirectory(const std::string &directoryPath, const std::string &csvPath) {
    std::ofstream outFile(csvPath);
    if (!outFile.is_open()) {
        throw std::runtime_error("Failed to open CSV for writing: " + csvPath);
    }

    try {
        for (const auto &entry: fs::recursive_directory_iterator(directoryPath)) {
            if (!entry.is_regular_file()) {
                continue;
            }
            auto path = entry.path();
            std::string ext = path.extension().string();
            std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);

            if (ext != ".mp3" && ext != ".wav") {
                continue;
            }

            std::string filename = path.stem().string();
            std::string artist = "Unknown Artist";
            std::string title = filename;

            auto dashPos = filename.find(" - ");
            if (dashPos != std::string::npos) {
                artist = filename.substr(0, dashPos);
                title = filename.substr(dashPos + 3);
            }

            std::string relPath = path.string();
            std::replace(relPath.begin(), relPath.end(), '\\', '/');

            std::string playlistName = "Library";
            auto parent = path.parent_path().filename().string();
            if (!parent.empty() && parent != "lib" && parent != "assets") {
                playlistName = parent;
            }

            outFile << "Song|" << title << "|" << relPath << "|0|" << artist << "|0|" << playlistName << "\n";
        }
    } catch (const fs::filesystem_error &e) {
        throw std::runtime_error(std::string("Filesystem error: ") + e.what());
    }
}

void LibraryView::renderMediaList() {
    if (!appState) {
        return;
    }

    ImGui::BeginChild("MediaList", ImVec2(0, -40), true, ImGuiWindowFlags_AlwaysVerticalScrollbar);

    if (searchBuffer[0] != '\0') {
        std::map<std::string, std::vector<State::LibraryEntry> > grouped;
        const auto &filtered = appState->getFilteredEntries();
        for (const auto &entry: filtered) {
            grouped[entry.playlist].push_back(entry);
        }

        for (const auto &[name, entries]: grouped) {
            if (ImGui::TreeNodeEx(name.c_str(), ImGuiTreeNodeFlags_DefaultOpen)) {
                for (const auto &entry: entries) {
                    renderMediaItem(entry);
                }
                ImGui::TreePop();
            }
        }

        if (filtered.empty()) {
            ImGui::TextDisabled("No matches found...");
        }

        ImGui::EndChild();
        return;
    }

    const auto &playlists = appState->getPlaylists();
    for (const auto &[name, playlist]: playlists) {
        if (ImGui::TreeNodeEx(name.c_str(), ImGuiTreeNodeFlags_DefaultOpen)) {
            const auto &items = playlist.getItems();
            for (int i = 0; i < static_cast<int>(items.size()); ++i) {
                renderMediaItem({name, items[i], i});
            }
            ImGui::TreePop();
        }
    }

    ImGui::EndChild();
}

void LibraryView::render() {
    ImGuiIO &io = ImGui::GetIO();
    float bottomBarHeight = 80.0f;
    float libraryWidth = io.DisplaySize.x * 0.30f;

    ImGui::SetNextWindowPos(ImVec2(0, 0), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(libraryWidth, io.DisplaySize.y - bottomBarHeight), ImGuiCond_Always);

    if (ImGui::Begin("Library", nullptr, ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize)) {
        ImGui::TextUnformatted("Library");
        ImGui::Separator();

        ImGui::Text("Search");
        renderSearchBar();
        ImGui::Spacing();

        renderMediaList();

        ImGui::Separator();
        if (appState) {
            ImGui::Text("Playlists: %zu", appState->getPlaylists().size());
        }

        ImGui::End();
    }
}

void LibraryView::refreshLibrary() {
    loadMediaFromCSV(csvFilePath);
    if (appState) {
        appState->setSearchQuery(searchBuffer);
    }
}
