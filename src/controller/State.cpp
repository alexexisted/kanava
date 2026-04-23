//
// Created by alexa on 21/04/2026.
//

#include "State.h"
#include <sstream>

State::State()
    : currentSongIndex(-1),
      currentPodcastIndex(-1),
      isPlaying(false),
      isPaused(false),
      elapsedTime(0.0f),
      currentDuration(0.0f),
      selectedIndex(-1) {}

State::~State() = default;

// Player control
void State::setPlaying(bool playing) {
    isPlaying = playing;
    if (playing) isPaused = false;
}

void State::setPaused(bool paused) {
    isPaused = paused;
}

void State::setCurrentSongIndex(int index) {
    currentSongIndex = index;
}

void State::setCurrentPodcastIndex(int index) {
    currentPodcastIndex = index;
}

// Media info
void State::setCurrentMediaPath(const std::string& path) {
    currentMediaPath = path;
}

void State::setCurrentMediaTitle(const std::string& title) {
    currentMediaTitle = title;
}

void State::setCurrentMediaArtist(const std::string& artist) {
    currentMediaArtist = artist;
}

void State::setElapsedTime(float time) {
    elapsedTime = time;
}

void State::setCurrentDuration(float duration) {
    currentDuration = duration;
}

// Search/Filter state
void State::setSearchQuery(const std::string& query) {
    searchQuery = query;
}

void State::setFilteredResults(const std::vector<std::string>& results) {
    filteredResults = results;
}

void State::setAllMediaPaths(const std::vector<std::string>& paths) {
    allMediaPaths = paths;
}

void State::setSelectedIndex(int index) {
    selectedIndex = index;
}

void State::setPlaylistStrings(const std::vector<std::string>& playlist) {
    currentPlaylistStrings = playlist;
}

std::vector<std::string> State::getPlaylistStrings() const {
    return currentPlaylistStrings;
}

void State::play() {
    isPlaying = true;
    isPaused = false;
}

void State::pause() {
    isPlaying = false;
    isPaused = true;
}

void State::stop() {
    isPlaying = false;
    isPaused = false;
    currentSongIndex = -1;
}

void State::parseAndSetCurrentSong(const std::string& csvLine) {
    std::vector<std::string> fields;
    std::stringstream ss(csvLine);
    std::string field;
    while (std::getline(ss, field, '|')) {
        fields.push_back(field);
    }
    // Expected format: Type|Title|Path|PlayCount|Artist
    if (fields.size() >= 5) {
        currentMediaTitle = fields[1];
        currentMediaPath = fields[2];
        currentMediaArtist = fields[4];
    } else {
        currentMediaTitle = "Unknown Track";
        currentMediaPath = "";
        currentMediaArtist = "";
    }
}

void State::playSongFromPlaylist(int index) {
    if (index >= 0 && index < static_cast<int>(currentPlaylistStrings.size())) {
        currentSongIndex = index;
        parseAndSetCurrentSong(currentPlaylistStrings[index]);
        play();
    }
}

void State::nextSong() {
    if (currentPlaylistStrings.empty()) return;
    currentSongIndex = (currentSongIndex + 1) % currentPlaylistStrings.size();
    playSongFromPlaylist(currentSongIndex);
}

void State::previousSong() {
    if (currentPlaylistStrings.empty()) return;
    currentSongIndex = (currentSongIndex - 1 + static_cast<int>(currentPlaylistStrings.size())) % currentPlaylistStrings.size();
    playSongFromPlaylist(currentSongIndex);
}

// Getters
bool State::getIsPlaying() const {
    return isPlaying;
}

bool State::getIsPaused() const {
    return isPaused;
}

int State::getCurrentSongIndex() const {
    return currentSongIndex;
}

int State::getCurrentPodcastIndex() const {
    return currentPodcastIndex;
}

std::string State::getCurrentMediaPath() const {
    return currentMediaPath;
}

std::string State::getCurrentMediaTitle() const {
    return currentMediaTitle;
}

std::string State::getCurrentMediaArtist() const {
    return currentMediaArtist;
}

float State::getElapsedTime() const {
    return elapsedTime;
}

float State::getCurrentDuration() const {
    return currentDuration;
}

std::string State::getSearchQuery() const {
    return searchQuery;
}

std::vector<std::string> State::getFilteredResults() const {
    return filteredResults;
}

std::vector<std::string> State::getAllMediaPaths() const {
    return allMediaPaths;
}

int State::getSelectedIndex() const {
    return selectedIndex;
}

std::vector<Song> State::getCurrentPlaylist() const {
    return currentPlaylist;
}

std::vector<Podcast> State::getPodcastPlaylist() const {
    return podcastPlaylist;
}