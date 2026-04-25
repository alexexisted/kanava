//
// Created by alexa on 21/04/2026.
//

#pragma once

#include <map>
#include <memory>
#include <string>
#include <vector>
#include "../model/MediaResource.h"
#include "../model/Playlist.h"
#include "AudioEngine.h"

class State {
public:
    struct LibraryEntry {
        std::string playlist;
        std::shared_ptr<MediaResource> item;
        int indexInPlaylist;
    };

    State();
    ~State();

    void loadLibrary(const std::vector<std::shared_ptr<MediaResource>>& items,
                     const std::map<std::string, Playlist>& playlists);

    void setSearchQuery(const std::string& query);
    void refreshFilteredEntries();

    void playEntry(const LibraryEntry& entry);
    void playFromPlaylist(const std::string& playlistName, int index);
    void play();
    void pause();
    void stop();
    void next();
    void previous();

    bool getIsPlaying() const;
    bool getIsPaused() const;
    float getCurrentAudioLevel() const;

    std::string getCurrentMediaTitle() const;
    std::string getCurrentMediaCreator() const;
    std::string getCurrentMediaPath() const;

    const std::vector<std::shared_ptr<MediaResource>>& getLibraryItems() const;
    const std::map<std::string, Playlist>& getPlaylists() const;
    const std::vector<LibraryEntry>& getFilteredEntries() const;
    std::string getSearchQuery() const;

    std::string getSelectedPlaylist() const;
    int getSelectedIndex() const;
    void setSelected(const std::string& playlist, int index);

private:
    void setCurrentMedia(const std::shared_ptr<MediaResource>& item);

    std::vector<std::shared_ptr<MediaResource>> libraryItems;
    std::map<std::string, Playlist> playlists;
    std::vector<LibraryEntry> filteredEntries;

    std::string searchQuery;
    std::string selectedPlaylist;
    int selectedIndex;

    std::string currentPlaylist;
    int currentIndex;
    std::shared_ptr<MediaResource> currentItem;

    bool isPlaying;
    bool isPaused;

    AudioEngine audioEngine;
};
