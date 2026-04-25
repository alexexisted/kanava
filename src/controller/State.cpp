//
// Created by alexa on 21/04/2026.
//

#include "State.h"

#include <algorithm>
#include <stdexcept>
#include <cctype>

State::State()
    : selectedIndex(-1),
      currentIndex(-1),
      isPlaying(false),
      isPaused(false) {}

State::~State() = default;

void State::loadLibrary(const std::vector<std::shared_ptr<MediaResource>>& items,
                        const std::map<std::string, Playlist>& playlistsValue) {
    libraryItems = items;
    playlists = playlistsValue;
    refreshFilteredEntries();
}

void State::setSearchQuery(const std::string& query) {
    searchQuery = query;
    refreshFilteredEntries();
}

void State::refreshFilteredEntries() {
    filteredEntries.clear();

    for (const auto& [name, list] : playlists) {
        const auto& items = list.getItems();
        for (int i = 0; i < static_cast<int>(items.size()); ++i) {
            const auto& item = items[i];
            if (!item) {
                continue;
            }
            if (searchQuery.empty()) {
                filteredEntries.push_back({name, item, i});
                continue;
            }

            std::string info = item->getInfo();
            std::string query = searchQuery;
            std::transform(info.begin(), info.end(), info.begin(), ::tolower);
            std::transform(query.begin(), query.end(), query.begin(), ::tolower);

            if (info.find(query) != std::string::npos) {
                filteredEntries.push_back({name, item, i});
            }
        }
    }
}

void State::setCurrentMedia(const std::shared_ptr<MediaResource>& item) {
    currentItem = item;
}

void State::playEntry(const LibraryEntry& entry) {
    if (!entry.item) {
        throw std::runtime_error("Cannot play empty media entry");
    }
    currentPlaylist = entry.playlist;
    currentIndex = entry.indexInPlaylist;
    setCurrentMedia(entry.item);
    currentItem->play(audioEngine);
    isPlaying = true;
    isPaused = false;
}

void State::playFromPlaylist(const std::string& playlistName, int index) {
    auto it = playlists.find(playlistName);
    if (it == playlists.end()) {
        throw std::runtime_error("Playlist not found: " + playlistName);
    }
    const auto& items = it->second.getItems();
    if (index < 0 || index >= static_cast<int>(items.size())) {
        throw std::runtime_error("Index out of range for playlist: " + playlistName);
    }
    playEntry({playlistName, items[index], index});
}

void State::play() {
    if (currentItem) {
        audioEngine.resume();
        isPlaying = true;
        isPaused = false;
    }
}

void State::pause() {
    audioEngine.pause();
    isPlaying = false;
    isPaused = true;
}

void State::stop() {
    audioEngine.stop();
    isPlaying = false;
    isPaused = false;
    currentIndex = -1;
    currentItem.reset();
}

void State::next() {
    if (currentPlaylist.empty()) {
        return;
    }
    auto it = playlists.find(currentPlaylist);
    if (it == playlists.end()) {
        return;
    }
    const auto& items = it->second.getItems();
    if (items.empty()) {
        return;
    }
    currentIndex = (currentIndex + 1) % static_cast<int>(items.size());
    playEntry({currentPlaylist, items[currentIndex], currentIndex});
    setSelected(currentPlaylist, currentIndex);
}

void State::previous() {
    if (currentPlaylist.empty()) {
        return;
    }
    auto it = playlists.find(currentPlaylist);
    if (it == playlists.end()) {
        return;
    }
    const auto& items = it->second.getItems();
    if (items.empty()) {
        return;
    }
    currentIndex = (currentIndex - 1 + static_cast<int>(items.size())) % static_cast<int>(items.size());
    playEntry({currentPlaylist, items[currentIndex], currentIndex});
    setSelected(currentPlaylist, currentIndex);
}

bool State::getIsPlaying() const {
    return isPlaying;
}

bool State::getIsPaused() const {
    return isPaused;
}

float State::getCurrentAudioLevel() const {
    return audioEngine.getCurrentLevel();
}

std::string State::getCurrentMediaTitle() const {
    return currentItem ? currentItem->getTitle() : "";
}

std::string State::getCurrentMediaCreator() const {
    return currentItem ? currentItem->getCreator() : "";
}

std::string State::getCurrentMediaPath() const {
    return currentItem ? currentItem->getPath() : "";
}

const std::vector<std::shared_ptr<MediaResource>>& State::getLibraryItems() const {
    return libraryItems;
}

const std::map<std::string, Playlist>& State::getPlaylists() const {
    return playlists;
}

const std::vector<State::LibraryEntry>& State::getFilteredEntries() const {
    return filteredEntries;
}

std::string State::getSearchQuery() const {
    return searchQuery;
}

std::string State::getSelectedPlaylist() const {
    return selectedPlaylist;
}

int State::getSelectedIndex() const {
    return selectedIndex;
}

void State::setSelected(const std::string& playlist, int index) {
    selectedPlaylist = playlist;
    selectedIndex = index;
}