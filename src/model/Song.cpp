//
// Created by alexa on 21/04/2026.
//

#include "Song.h"
#include "../controller/AudioEngine.h"
#include <sstream>

Song::Song() : title(""), artist(""), path(""), duration(0.0f), playCount(0) {}

Song::Song(std::string titleValue, std::string artistValue, std::string pathValue, float durationValue, int playCountValue)
    : title(std::move(titleValue)),
      artist(std::move(artistValue)),
      path(std::move(pathValue)),
      duration(durationValue),
      playCount(playCountValue) {}

Song Song::fromCsv(const std::vector<std::string>& fields) {
    std::string titleValue = fields.size() > 1 ? fields[1] : "Unknown Title";
    std::string pathValue = fields.size() > 2 ? fields[2] : "";
    int count = fields.size() > 3 ? std::stoi(fields[3]) : 0;
    std::string artistValue = fields.size() > 4 ? fields[4] : "Unknown Artist";
    float durationValue = fields.size() > 5 ? std::stof(fields[5]) : 0.0f;
    return Song(titleValue, artistValue, pathValue, durationValue, count);
}

void Song::play(AudioEngine& engine) {
    engine.playFile(path);
    incrementPlayCount();
}

std::string Song::getInfo() const {
    if (artist.empty()) {
        return title;
    }
    return title + " - " + artist;
}

std::string Song::serialize() const {
    std::ostringstream out;
    out << "Song|" << title << "|" << path << "|" << playCount << "|" << artist << "|" << duration;
    return out.str();
}

std::string Song::getTitle() const {
    return title;
}

std::string Song::getCreator() const {
    return artist;
}

std::string Song::getPath() const {
    return path;
}

float Song::getDuration() const {
    return duration;
}

int Song::getPlayCount() const {
    return playCount;
}

std::string Song::getType() const {
    return "Song";
}

std::string Song::getSortKey() const {
    return artist + "|" + title;
}

void Song::incrementPlayCount() {
    ++playCount;
}
