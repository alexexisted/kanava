//
// Created by alexa on 21/04/2026.
//

#pragma once

#include <memory>
#include <string>
#include <vector>
#include <random>
#include "MediaResource.h"

//container for multiple media items organized by playlist
class Playlist {
public:
    //create default playlist named library
    Playlist();
    //create playlist with name
    explicit Playlist(std::string name);

    //get playlist name
    const std::string& getName() const;
    //get list of items in playlist
    const std::vector<std::shared_ptr<MediaResource>>& getItems() const;
    //get mutable list of items
    std::vector<std::shared_ptr<MediaResource>>& getItemsMutable();

    //add media item to playlist
    void addItem(const std::shared_ptr<MediaResource>& item);
    //remove item by title
    bool removeByTitle(const std::string& title);
    //sort items alphabetically by title
    void sortByTitle();
    //randomize item order
    void shuffleItems();
    //count items of specific type
    std::size_t countByType(const std::string& type) const;
    //check if item exists by path
    bool hasItemByPath(const std::string& path) const;
    //find item by title
    std::shared_ptr<MediaResource> findByTitle(const std::string& title) const;

    //save playlist to csv file
    void saveToCsv(const std::string& path) const;

private:
    //playlist name
    std::string name;
    //list of media items
    std::vector<std::shared_ptr<MediaResource>> items;
};
