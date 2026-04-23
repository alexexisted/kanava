//
// Created by alexa on 21/04/2026.
//

#pragma once

#include <string>
#include <vector>
#include "../model/Song.h"
#include "../model/Podcast.h"

class State {
private:
    //playlist state
    std::vector<Song> currentPlaylist;
    std::vector<Podcast> podcastPlaylist;
    int currentSongIndex;
    int currentPodcastIndex;

    //player state
    bool isPlaying;
    bool isPaused;

    //current media info
    std::string currentMediaPath;
    std::string currentMediaTitle;
    std::string currentMediaArtist;
    std::vector<std::string> currentPlaylistStrings;
    float elapsedTime;
    float currentDuration;

    //library state
    std::string searchQuery;
    std::vector<std::string> allMediaPaths;
    std::vector<std::string> filteredResults;
    int selectedIndex;

public:
    State();
    ~State();

    //player control
    void setPlaying(bool playing);
    void setPaused(bool paused);
    void setCurrentSongIndex(int index);
    void setCurrentPodcastIndex(int index);

    //media info
    void setCurrentMediaPath(const std::string& path);
    void setCurrentMediaTitle(const std::string& title);
    void setCurrentMediaArtist(const std::string& artist);
    void setElapsedTime(float time);
    void setCurrentDuration(float duration);

    //search
    void setSearchQuery(const std::string& query);
    void setFilteredResults(const std::vector<std::string>& results);

    //library
    void setAllMediaPaths(const std::vector<std::string>& paths);
    void setSelectedIndex(int index);

    void setPlaylistStrings(const std::vector<std::string>& playlist);
    std::vector<std::string> getPlaylistStrings() const;

    //playback actions
    void play();
    void pause();
    void stop();
    void nextSong();
    void previousSong();
    void playSongFromPlaylist(int index);
    void parseAndSetCurrentSong(const std::string& csvLine);

    //getters
    bool getIsPlaying() const;
    bool getIsPaused() const;
    int getCurrentSongIndex() const;
    int getCurrentPodcastIndex() const;
    std::string getCurrentMediaPath() const;
    std::string getCurrentMediaTitle() const;
    std::string getCurrentMediaArtist() const;
    float getElapsedTime() const;
    float getCurrentDuration() const;
    std::string getSearchQuery() const;
    std::vector<std::string> getFilteredResults() const;
    std::vector<std::string> getAllMediaPaths() const;
    int getSelectedIndex() const;
    std::vector<Song> getCurrentPlaylist() const;
    std::vector<Podcast> getPodcastPlaylist() const;
};
