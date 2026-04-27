//
// Created by alexa on 21/04/2026.
//

#pragma once

#include <memory>
#include <string>
#include <vector>
#include <random>
#include "MediaResource.h"

class Playlist {
public:
    Playlist();
    explicit Playlist(std::string name);

    const std::string& getName() const;
    const std::vector<std::shared_ptr<MediaResource>>& getItems() const;
    std::vector<std::shared_ptr<MediaResource>>& getItemsMutable();

    void addItem(const std::shared_ptr<MediaResource>& item);
    bool removeByTitle(const std::string& title);
    void sortByTitle();
    void shuffleItems();
    std::size_t countByType(const std::string& type) const;
    bool hasItemByPath(const std::string& path) const;
    std::shared_ptr<MediaResource> findByTitle(const std::string& title) const;

    void saveToCsv(const std::string& path) const;

private:
    std::string name;
    std::vector<std::shared_ptr<MediaResource>> items;
};
