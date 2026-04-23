//
// Created by alexa on 21/04/2026.
//

#include "../src/view/library/LibraryView.h"
#include <imgui.h>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <stdexcept>
#include <filesystem>
#include <map>
#include <iostream>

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

/**
 * Load and parse CSV file
 * Handles file I/O and initial data loading
 */
void LibraryView::loadMediaFromCSV(const std::string &csvPath) {
    std::vector<std::string> allPaths;

    std::ifstream file(csvPath);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open CSV file: " + csvPath);
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;

        std::vector<std::string> fields = parseCSVLine(line);

        // Expected format: Song|Title|Path|PlayCount|Artist
        if (fields.size() >= 3) {
            allPaths.push_back(line); // Store full line for reference
        }
    }

    file.close();

    if (appState) {
        appState->setAllMediaPaths(allPaths);
        appState->setFilteredResults(allPaths); // Initially show all
        appState->setSelectedIndex(-1);
    }
}

/**
 * Parse CSV line into fields
 * Handles CSV parsing logic only
 */
std::vector<std::string> LibraryView::parseCSVLine(const std::string &line) {
    std::vector<std::string> fields;
    std::stringstream ss(line);
    std::string field;

    while (std::getline(ss, field, '|')) {
        fields.push_back(field);
    }

    return fields;
}

/**
 * Convert string to lowercase for case-insensitive search
 * Pure utility function
 */
static std::string toLower(const std::string &str) {
    std::string lower = str;
    std::transform(lower.begin(), lower.end(), lower.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    return lower;
}

/**
 * Check if media info matches search query
 * Encapsulates search matching logic
 */
bool LibraryView::matchesSearchQuery(const std::string &mediaInfo,
                                     const std::string &query) {
    if (query.empty()) return true;

    std::string lowerInfo = toLower(mediaInfo);
    std::string lowerQuery = toLower(query);

    return lowerInfo.find(lowerQuery) != std::string::npos;
}

/**
 * Update filtered results based on search query
 * Uses std::copy_if algorithm from <algorithm>
 */
void LibraryView::updateFilteredResults(const std::string &searchQuery) {
    if (!appState) return;

    std::vector<std::string> filtered;
    const auto& allPaths = appState->getAllMediaPaths();

    std::copy_if(
        allPaths.begin(),
        allPaths.end(),
        std::back_inserter(filtered),
        [this, &searchQuery](const std::string &mediaPath) {
            return matchesSearchQuery(mediaPath, searchQuery);
        }
    );

    appState->setFilteredResults(filtered);
}

/**
 * Render the search bar input
 * Handles ImGui search bar rendering and input
 */
void LibraryView::renderSearchBar() {
    ImGui::SetNextItemWidth(-1.0f);
    if (ImGui::InputText("##SearchBar", searchBuffer, sizeof(searchBuffer),
                         ImGuiInputTextFlags_AutoSelectAll)) {
        updateFilteredResults(searchBuffer);
    }

    // Show search hint if buffer is empty
    if (searchBuffer[0] == '\0') {
        ImGui::TextDisabled("Search songs, artists, podcasts...");
    }
}

/**
 * Extract display name from CSV line
 * Parses and formats the media display text
 */
static std::string getMediaDisplayName(const std::string &csvLine) {
    std::vector<std::string> fields;
    std::stringstream ss(csvLine);
    std::string field;

    while (std::getline(ss, field, '|')) {
        fields.push_back(field);
    }

    // Expected format: Type|Title|Path|PlayCount|Artist
    if (fields.size() >= 5) {
        return fields[1] + " - " + fields[4]; // Title - Artist
    } else if (fields.size() >= 2) {
        return fields[1]; // Just title
    }

    return "Unknown";
}

/**
 * Render a single media item in the list
 * Handles individual item styling and interaction
 */
void LibraryView::renderMediaItem(const std::string &mediaPath, int index) {
    std::string displayName = getMediaDisplayName(mediaPath);
    bool isSelected = appState && (index == appState->getSelectedIndex());

    // Highlight selected item
    if (isSelected) {
        ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetStyleColorVec4(ImGuiCol_ButtonActive));
    }

    if (ImGui::Selectable(displayName.c_str(), isSelected, ImGuiSelectableFlags_AllowDoubleClick)) {
        handleMediaSelection(index);
    }

    if (isSelected) {
        ImGui::PopStyleColor();
    }

    // Tooltip on hover
    if (ImGui::IsItemHovered()) {
        ImGui::SetTooltip("%s", displayName.c_str());
    }
}

/**
 * Handle media selection
 * Updates internal state when user selects a media item
 */
void LibraryView::handleMediaSelection(int index) {
    if (!appState) return;
    const auto& filtered = appState->getFilteredResults();
    if (index >= 0 && index < static_cast<int>(filtered.size())) {
        appState->setSelectedIndex(index);

        // As a single source of truth, whenever we select in library,
        // we can also set the core player media.
        appState->setPlaylistStrings(filtered);
        appState->playSongFromPlaylist(index);
    }
}

/**
 * Generate CSV dynamically from the library directory
 */
void LibraryView::generateCSVFromDirectory(const std::string &directoryPath, const std::string &csvPath) {
    std::ofstream outFile(csvPath);
    if (!outFile.is_open()) {
        std::cerr << "Failed to open CSV for writing: " << csvPath << "\n";
        return;
    }

    try {
        for (const auto &entry: fs::recursive_directory_iterator(directoryPath)) {
            if (entry.is_regular_file()) {
                auto path = entry.path();
                std::string ext = path.extension().string();
                std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);

                if (ext == ".mp3" || ext == ".wav") {
                    std::string filename = path.stem().string(); // no extension

                    std::string artist = "Unknown Artist";
                    std::string title = filename;

                    auto dashPos = filename.find(" - ");
                    if (dashPos != std::string::npos) {
                        artist = filename.substr(0, dashPos);
                        title = filename.substr(dashPos + 3);
                    }

                    std::string relPath = path.string();
                    std::replace(relPath.begin(), relPath.end(), '\\', '/');

                    // Format: Type|Title|Path|PlayCount|Artist
                    outFile << "Song|" << title << "|" << relPath << "|3|" << artist << "\n";
                }
            }
        }
    } catch (const fs::filesystem_error &e) {
        std::cerr << "Filesystem error: " << e.what() << "\n";
    }
}

/**
 * render the media list
 * Displays filtered media items using a child window
 */
void LibraryView::renderMediaList() {
    if (!appState) return;

    ImGui::BeginChild("MediaList", ImVec2(0, -40), true, ImGuiWindowFlags_AlwaysVerticalScrollbar);

    std::map<std::string, std::vector<std::pair<int, std::string> > > playlists;

    const auto& filtered = appState->getFilteredResults();

    for (int i = 0; i < static_cast<int>(filtered.size()); ++i) {
        std::vector<std::string> fields = parseCSVLine(filtered[i]);
        std::string playlistName = "Uncategorized";
        if (fields.size() > 2) {
            std::string pathStr = fields[2];
            std::replace(pathStr.begin(), pathStr.end(), '\\', '/');
            size_t lastSlash = pathStr.find_last_of('/');
            if (lastSlash != std::string::npos) {
                size_t prevSlash = pathStr.find_last_of('/', lastSlash - 1);
                if (prevSlash != std::string::npos) {
                    std::string parentDir = pathStr.substr(prevSlash + 1, lastSlash - prevSlash - 1);
                    if (parentDir != "lib" && parentDir != "assets") {
                        playlistName = parentDir;
                    }
                }
            }
        }
        playlists[playlistName].push_back({i, filtered[i]});
    }

    for (const auto &[playlist, items]: playlists) {
        if (ImGui::TreeNodeEx(playlist.c_str(), ImGuiTreeNodeFlags_DefaultOpen)) {
            for (const auto &item: items) {
                renderMediaItem(item.second, item.first);
            }
            ImGui::TreePop();
        }
    }

    // Show "No results" message if list is empty
    if (filtered.empty() && !std::string(searchBuffer).empty()) {
        ImGui::TextDisabled("No matches found...");
    }

    ImGui::EndChild();
}

/**
 * MAIN RENDERING METHOD
 * SINGLE RESPONSIBILITY: Orchestrate the rendering of the entire library view
 * Delegates to specialized rendering methods
 */
void LibraryView::render() {
    ImGuiIO &io = ImGui::GetIO();
    float bottomBarHeight = 80.0f; // Leaving this variable for consistency, but will use it for library height offset if PlayerView occupies bottom.
    float libraryWidth = io.DisplaySize.x * 0.30f; // 30% of screen width

    ImGui::SetNextWindowPos(ImVec2(0, 0), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(libraryWidth, io.DisplaySize.y - bottomBarHeight), ImGuiCond_Always);

    if (ImGui::Begin("Library", nullptr, ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize)) {
        // Title
        ImGui::TextUnformatted("Library");
        ImGui::Separator();

        // Search bar
        ImGui::Text("Search");
        renderSearchBar();
        ImGui::Spacing();

        // Media list
        renderMediaList();

        // Status bar
        ImGui::Separator();
        if (appState) {
            ImGui::Text("Total: %zu | Filtered: %zu", appState->getAllMediaPaths().size(), appState->getFilteredResults().size());
        }

        ImGui::End();
    }
}

void LibraryView::refreshLibrary() {
    try {
        loadMediaFromCSV(csvFilePath);
        updateFilteredResults(searchBuffer);
    } catch (const std::exception &e) {
        //handle error appropriately (log or notify user)
        ImGui::OpenPopup("Error Loading Library");
    }
}

//getters
int LibraryView::getSelectedMediaIndex() const {
    return appState ? appState->getSelectedIndex() : -1;
}

std::string LibraryView::getSelectedMediaPath() const {
    if (!appState) return "";
    const auto& filtered = appState->getFilteredResults();
    int idx = appState->getSelectedIndex();
    if (idx >= 0 && idx < static_cast<int>(filtered.size())) {
        return filtered[idx];
    }
    return "";
}

std::vector<std::string> LibraryView::getFilteredResults() const {
    return appState ? appState->getFilteredResults() : std::vector<std::string>();
}
