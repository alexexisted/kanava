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
    return name;
}

const std::vector<std::shared_ptr<MediaResource> > &Playlist::getItems() const {
    return items;
}

std::vector<std::shared_ptr<MediaResource> > &Playlist::getItemsMutable() {
    return items;
}

void Playlist::addItem(const std::shared_ptr<MediaResource> &item) {
    if (!item) {
        throw std::invalid_argument("Cannot add null media item");
    }
    items.push_back(item);
}

bool Playlist::removeByTitle(const std::string &title) {
    auto it = std::remove_if(items.begin(), items.end(), [&title](const std::shared_ptr<MediaResource> &item) {
        return item && item->getTitle() == title;
    });
    bool removed = it != items.end();
    items.erase(it, items.end());
    return removed;
}

void Playlist::sortByTitle() {
    std::sort(items.begin(), items.end(),
              [](const std::shared_ptr<MediaResource> &a, const std::shared_ptr<MediaResource> &b) {
                  if (!a || !b) {
                      return a != nullptr;
                  }
                  return *a < *b;
              });
}

void Playlist::shuffleItems() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::shuffle(items.begin(), items.end(), gen);
}

std::size_t Playlist::countByType(const std::string &type) const {
    return static_cast<std::size_t>(std::count_if(items.begin(), items.end(),
                                                  [&type](const std::shared_ptr<MediaResource> &item) {
                                                      return item && item->getType() == type;
                                                  }));
}

void Playlist::saveToCsv(const std::string &path) const {
    std::ofstream out(path);
    if (!out.is_open()) {
        throw std::runtime_error("Failed to write playlist CSV: " + path);
    }
    std::for_each(items.begin(), items.end(), [&out](const std::shared_ptr<MediaResource> &item) {
        if (item) {
            out << item->serialize() << "\n";
        }
    });
}

bool Playlist::hasItemByPath(const std::string &path) const {
    return std::any_of(items.begin(), items.end(), [&path](const std::shared_ptr<MediaResource> &item) {
        return item && item->getPath() == path;
    });
}

std::shared_ptr<MediaResource> Playlist::findByTitle(const std::string &title) const {
    auto it = std::find_if(items.begin(), items.end(), [&title](const std::shared_ptr<MediaResource> &item) {
        return item && item->getTitle() == title;
    });
    return (it != items.end()) ? *it : nullptr;
}
