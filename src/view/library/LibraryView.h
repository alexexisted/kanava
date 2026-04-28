//
// Created by alexa on 21/04/2026.
//

#pragma once
#include <memory>
#include <string>
#include <vector>
#include "../../controller/State.h"

//render library with search and media list
class LibraryView {
private:
    //reference to app state
    std::shared_ptr<State> appState;

    //buffer for search input text
    char searchBuffer[256];

    //path to csv file
    std::string csvFilePath;

    //scan directory and generate csv file
    void generateCSVFromDirectory(const std::string &directoryPath, const std::string &csvPath);

    //load media from csv file into state
    void loadMediaFromCSV(const std::string &csvPath);

    //render search input field
    void renderSearchBar();

    //render media list with playlists
    void renderMediaList();

    //render single media item with selection
    void renderMediaItem(const State::LibraryEntry &entry);

    //parse csv line into fields
    std::vector<std::string> parseCSVLine(const std::string &line);

public:
    //init library view with state and csv path
    LibraryView(std::shared_ptr<State> state, const std::string &csvPath = "assets/player.csv");

    //cleanup
    ~LibraryView();

    //render entire library view
    void render();

    //reload media from csv file
    void refreshLibrary();
};
