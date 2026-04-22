//
// Created by alexa on 21/04/2026.
//

#pragma once
#include <vector>


class LibraryView {
private:
    //searching
    char searchBuffer[256];
    std::vector<std::string> filteredMedia;
    std::vector<std::string> allMediaPaths;

    //selection state
    int selectedIndex;

    //CSV file path
    std::string csvFilePath;

    //private helper methods
    void generateCSVFromDirectory(const std::string& directoryPath, const std::string& csvPath);
    void loadMediaFromCSV(const std::string& csvPath);
    void updateFilteredResults(const std::string& searchQuery);
    void renderSearchBar();
    void renderMediaList();
    void renderMediaItem(const std::string& mediaPath, int index);
    void handleMediaSelection(int index);
    std::vector<std::string> parseCSVLine(const std::string& line);
    bool matchesSearchQuery(const std::string& mediaInfo, const std::string& query);

public:
    LibraryView(const std::string& csvPath = "assets/player.csv"); //hardcode

    ~LibraryView(); //destructor

    //main rendering method
    void render();

    //data management
    void refreshLibrary();

    //getters
    int getSelectedMediaIndex() const;
    std::string getSelectedMediaPath() const;
    std::vector<std::string> getFilteredResults() const;
};

