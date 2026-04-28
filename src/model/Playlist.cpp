//
// Created by alexa on 21/04/2026.
//

#include "Playlist.h"
#include <algorithm>
#include <fstream>
#include <stdexcept>

Playlist::Playlist() : name("Library") {
}

Playlist::Playlist(std::string nameValue) : name(std::move(nameValue)) {
}

const std::string &Playlist::getName() const {
    //return playlist name
    return name;
}

const std::vector<std::shared_ptr<MediaResource> > &Playlist::getItems() const {
    //return constant list of items
    return items;
}

std::vector<std::shared_ptr<MediaResource> > &Playlist::getItemsMutable() {
    //return mutable list of items
    return items;
}

void Playlist::addItem(const std::shared_ptr<MediaResource> &item) {
    //check if item is valid
    if (!item) {
        throw std::invalid_argument("Cannot add null media item");
    }
    //add to end of list
    items.push_back(item);
}

bool Playlist::removeByTitle(const std::string &title) {
    //use algorithm to find and remove matching items
    auto it = std::remove_if(items.begin(), items.end(), [&title](const std::shared_ptr<MediaResource> &item) {
        //check if item matches title
        return item && item->getTitle() == title;
    });
    //check if anything was removed
    bool removed = it != items.end();
    //erase removed items
    items.erase(it, items.end());
    return removed;
}

void Playlist::sortByTitle() {
    //sort items using algorithm
    std::sort(items.begin(), items.end(),
              [](const std::shared_ptr<MediaResource> &a, const std::shared_ptr<MediaResource> &b) {
                  //handle null items
                  if (!a || !b) {
                      return a != nullptr;
                  }
                  //compare using less than operator
                  return *a < *b;
              });
}

void Playlist::shuffleItems() {
    //create random device and generator
    std::random_device rd;
    std::mt19937 gen(rd());
    //shuffle items randomly
    std::shuffle(items.begin(), items.end(), gen);
}

std::size_t Playlist::countByType(const std::string &type) const {
    //count items matching type using algorithm
    return static_cast<std::size_t>(std::count_if(items.begin(), items.end(),
                                                  [&type](const std::shared_ptr<MediaResource> &item) {
                                                      //check if type matches
                                                      return item && item->getType() == type;
                                                  }));
}

void Playlist::saveToCsv(const std::string &path) const {
    //open file for writing
    std::ofstream out(path);
    if (!out.is_open()) {
        throw std::runtime_error("Failed to write playlist CSV: " + path);
    }
    //process each item using algorithm
    std::for_each(items.begin(), items.end(), [&out](const std::shared_ptr<MediaResource> &item) {
        //write serialized item
        if (item) {
            out << item->serialize() << "\n";
        }
    });
}

bool Playlist::hasItemByPath(const std::string &path) const {
    //check if item exists using algorithm
    return std::any_of(items.begin(), items.end(), [&path](const std::shared_ptr<MediaResource> &item) {
        //check if path matches
        return item && item->getPath() == path;
    });
}

std::shared_ptr<MediaResource> Playlist::findByTitle(const std::string &title) const {
    //find item using algorithm
    auto it = std::find_if(items.begin(), items.end(), [&title](const std::shared_ptr<MediaResource> &item) {
        //check if title matches
        return item && item->getTitle() == title;
    });
    //return found item or nullptr
    return (it != items.end()) ? *it : nullptr;
}
