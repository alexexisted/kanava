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
    //store library items and playlists
    libraryItems = items;
    playlists = playlistsValue;

    //sort each playlist by title for consistent ordering
    for (auto& [name, list] : playlists) {
        list.sortByTitle();
    }

    //update filtered entries to show all items
    refreshFilteredEntries();
}

void State::setSearchQuery(const std::string& query) {
    //update search query
    searchQuery = query;
    //rebuild filtered entries list
    refreshFilteredEntries();
}

void State::refreshFilteredEntries() {
    //clear old entries
    filteredEntries.clear();

    //loop through all playlists
    for (const auto& [name, list] : playlists) {
        //get items in each playlist
        const auto& items = list.getItems();
        //cast size to int for safe iteration
        for (int i = 0; i < static_cast<int>(items.size()); ++i) {
            const auto& item = items[i];
            if (!item) {
                //skip null items
                continue;
            }
            if (searchQuery.empty()) {
                //add all items if search is empty
                filteredEntries.push_back({name, item, i});
                continue;
            }

            //convert to lowercase for case insensitive search
            std::string info = item->getInfo();
            std::string query = searchQuery;
            std::transform(info.begin(), info.end(), info.begin(), ::tolower);
            std::transform(query.begin(), query.end(), query.begin(), ::tolower);

            //check if query is found in item info
            if (info.find(query) != std::string::npos) {
                //add matching item
                filteredEntries.push_back({name, item, i});
            }
        }
    }
}

void State::setCurrentMedia(const std::shared_ptr<MediaResource>& item) {
    //store current item being played
    currentItem = item;
}

void State::playEntry(const LibraryEntry& entry) {
    //check if entry has valid item
    if (!entry.item) {
        throw std::runtime_error("Cannot play empty media entry");
    }
    //store which playlist we playing from
    currentPlaylist = entry.playlist;
    //store current index in playlist
    currentIndex = entry.indexInPlaylist;
    //set item as current
    setCurrentMedia(entry.item);
    //start playback
    currentItem->play(audioEngine);
    //update state flags
    isPlaying = true;
    isPaused = false;
}

void State::playFromPlaylist(const std::string& playlistName, int index) {
    //find playlist by name
    auto it = playlists.find(playlistName);
    if (it == playlists.end()) {
        throw std::runtime_error("Playlist not found: " + playlistName);
    }
    //get items from playlist
    const auto& items = it->second.getItems();
    //check index is valid
    if (index < 0 || index >= static_cast<int>(items.size())) {
        throw std::runtime_error("Index out of range for playlist: " + playlistName);
    }
    //create entry and play it
    playEntry({playlistName, items[index], index});
}

void State::play() {
    //if we have current item resume playing
    if (currentItem) {
        audioEngine.resume();
        isPlaying = true;
        isPaused = false;
    }
}

void State::pause() {
    //pause audio engine
    audioEngine.pause();
    //update state flags
    isPlaying = false;
    isPaused = true;
}

void State::stop() {
    //stop audio playback
    audioEngine.stop();
    //reset state
    isPlaying = false;
    isPaused = false;
    currentIndex = -1;
    currentItem.reset();
}

void State::next() {
    //check if we have playlist
    if (currentPlaylist.empty()) {
        return;
    }
    //find current playlist
    auto it = playlists.find(currentPlaylist);
    if (it == playlists.end()) {
        return;
    }
    //get items from playlist
    const auto& items = it->second.getItems();
    if (items.empty()) {
        return;
    }
    //move to next item with wrap around
    currentIndex = (currentIndex + 1) % static_cast<int>(items.size());
    //play new item
    playEntry({currentPlaylist, items[currentIndex], currentIndex});
    //update selected item in ui
    setSelected(currentPlaylist, currentIndex);
}

void State::previous() {
    //check if we have playlist
    if (currentPlaylist.empty()) {
        return;
    }
    //find current playlist
    auto it = playlists.find(currentPlaylist);
    if (it == playlists.end()) {
        return;
    }
    //get items from playlist
    const auto& items = it->second.getItems();
    if (items.empty()) {
        return;
    }
    //move to previous item with wrap around
    currentIndex = (currentIndex - 1 + static_cast<int>(items.size())) % static_cast<int>(items.size());
    //play previous item
    playEntry({currentPlaylist, items[currentIndex], currentIndex});
    //update selected item in ui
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