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
    try {
        //extract title from field 1 or use default
        std::string titleValue = fields.size() > 1 ? fields[1] : "Unknown Title";
        //extract path from field 2 or use empty
        std::string pathValue = fields.size() > 2 ? fields[2] : "";
        //extract play count from field 3
        int count = 0;
        if (fields.size() > 3 && !fields[3].empty()) {
            count = std::stoi(fields[3]);
        }
        //extract artist from field 4
        std::string artistValue = fields.size() > 4 ? fields[4] : "Unknown Artist";
        //extract duration from field 5
        float durationValue = 0.0f;
        if (fields.size() > 5 && !fields[5].empty()) {
            durationValue = std::stof(fields[5]);
        }
        //create and return song
        return Song(titleValue, artistValue, pathValue, durationValue, count);
    } catch (const std::invalid_argument& e) {
        throw std::runtime_error("Failed to parse Song from CSV: invalid argument");
    } catch (const std::out_of_range& e) {
        throw std::runtime_error("Failed to parse Song from CSV: value out of range");
    }
}

void Song::play(AudioEngine& engine) {
    //play file using audio engine
    engine.playFile(path);
    //increment play count when started
    incrementPlayCount();
}

std::string Song::getInfo() const {
    //if artist is empty return just title
    if (artist.empty()) {
        return title;
    }
    //return title and artist together
    return title + " - " + artist;
}

std::string Song::serialize() const {
    //create formatted string for csv
    std::ostringstream out;
    out << "Song|" << title << "|" << path << "|" << playCount << "|" << artist << "|" << duration;
    return out.str();
}

std::string Song::getTitle() const {
    //return song title
    return title;
}

std::string Song::getCreator() const {
    //return artist name
    return artist;
}

std::string Song::getPath() const {
    //return file path
    return path;
}

float Song::getDuration() const {
    //return song length
    return duration;
}

int Song::getPlayCount() const {
    //return play count
    return playCount;
}

std::string Song::getType() const {
    //return type identifier
    return "Song";
}

std::string Song::getSortKey() const {
    //combine artist and title for sorting
    return artist + "|" + title;
}

void Song::incrementPlayCount() {
    //add one to play count
    ++playCount;
}
