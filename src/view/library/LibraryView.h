//
// Created by alexa on 21/04/2026.
//

#pragma once
#include <memory>
#include <string>
#include <vector>
#include "../../controller/State.h"


class LibraryView {
private:
    std::shared_ptr<State> appState;

    //searching
    char searchBuffer[256];

    //CSV file path
    std::string csvFilePath;

    //private helper methods
    void generateCSVFromDirectory(const std::string& directoryPath, const std::string& csvPath);
    void loadMediaFromCSV(const std::string& csvPath);
    void renderSearchBar();
    void renderMediaList();
    void renderMediaItem(const State::LibraryEntry& entry);
    std::vector<std::string> parseCSVLine(const std::string& line);

public:
    LibraryView(std::shared_ptr<State> state, const std::string& csvPath = "assets/player.csv");

    ~LibraryView(); //destructor

    //main rendering method
    void render();

    //data management
    void refreshLibrary();
};
