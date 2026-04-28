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

#pragma once

#include <map>
#include <memory>
#include <string>
#include <vector>
#include "../model/MediaResource.h"
#include "../model/Playlist.h"
#include "AudioEngine.h"

//manage all application state including library and playback
class State {
public:
    //structure to store media entry with playlist info
    struct LibraryEntry {
        std::string playlist;
        std::shared_ptr<MediaResource> item;
        int indexInPlaylist;
    };

    //init state with default values
    State();
    //cleanup state
    ~State();

    //audio playback engine instance
    AudioEngine audioEngine;

    //load library items and playlists into state
    void loadLibrary(const std::vector<std::shared_ptr<MediaResource>>& items,
                     const std::map<std::string, Playlist>& playlists);

    //update search query and refresh filtered items
    void setSearchQuery(const std::string& query);
    //update filtered entries based on search query
    void refreshFilteredEntries();

    //play specific media entry
    void playEntry(const LibraryEntry& entry);
    //play media at index from playlist
    void playFromPlaylist(const std::string& playlistName, int index);
    //resume paused playback
    void play();
    //pause current playback
    void pause();
    //stop playback and clear current item
    void stop();
    //play next item in current playlist
    void next();
    //play previous item in current playlist
    void previous();

    //getter for playing state
    bool getIsPlaying() const;
    //getter for paused state
    bool getIsPaused() const;
    //getter for current audio level
    float getCurrentAudioLevel() const;

    //getter for current media title
    std::string getCurrentMediaTitle() const;
    //getter for current media creator
    std::string getCurrentMediaCreator() const;
    //getter for current media path
    std::string getCurrentMediaPath() const;

    //getter for library items
    const std::vector<std::shared_ptr<MediaResource>>& getLibraryItems() const;
    //getter for all playlists
    const std::map<std::string, Playlist>& getPlaylists() const;
    //getter for filtered entries based on search
    const std::vector<LibraryEntry>& getFilteredEntries() const;
    //getter for current search query
    std::string getSearchQuery() const;

    //getter for selected playlist name
    std::string getSelectedPlaylist() const;
    //getter for selected item index
    int getSelectedIndex() const;
    //setter for selected item in ui
    void setSelected(const std::string& playlist, int index);

private:
    //helper to set current item and path
    void setCurrentMedia(const std::shared_ptr<MediaResource>& item);

    //all media items loaded from csv
    std::vector<std::shared_ptr<MediaResource>> libraryItems;
    //all playlists with their items
    std::map<std::string, Playlist> playlists;
    //filtered entries from search query
    std::vector<LibraryEntry> filteredEntries;

    //current search text
    std::string searchQuery;
    //current ui selected playlist
    std::string selectedPlaylist;
    //current ui selected index
    int selectedIndex;

    //current playlist being played
    std::string currentPlaylist;
    //current index in playing playlist
    int currentIndex;
    //current media being played
    std::shared_ptr<MediaResource> currentItem;

    //flag for active playback
    bool isPlaying;
    //flag for paused state
    bool isPaused;
};

