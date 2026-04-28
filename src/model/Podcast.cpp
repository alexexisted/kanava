//
// Created by alexa on 21/04/2026.
//

#include "Podcast.h"
#include "../controller/AudioEngine.h"
#include <sstream>

Podcast::Podcast()
    : title(""), author(""), path(""), duration(0.0f), playCount(0), episodeNumber(0) {}

Podcast::Podcast(std::string titleValue, std::string authorValue, std::string pathValue, float durationValue, int playCountValue, int episode)
    : title(std::move(titleValue)),
      author(std::move(authorValue)),
      path(std::move(pathValue)),
      duration(durationValue),
      playCount(playCountValue),
      episodeNumber(episode) {}

Podcast Podcast::fromCsv(const std::vector<std::string>& fields) {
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
        //extract author from field 4
        std::string authorValue = fields.size() > 4 ? fields[4] : "Unknown Author";
        //extract duration from field 5
        float durationValue = 0.0f;
        if (fields.size() > 5 && !fields[5].empty()) {
            durationValue = std::stof(fields[5]);
        }
        //extract episode number from field 6
        int episodeValue = 0;
        if (fields.size() > 6 && !fields[6].empty()) {
            episodeValue = std::stoi(fields[6]);
        }
        //create and return podcast
        return Podcast(titleValue, authorValue, pathValue, durationValue, count, episodeValue);
    } catch (const std::invalid_argument& e) {
        throw std::runtime_error("Failed to parse Podcast from CSV: invalid argument");
    } catch (const std::out_of_range& e) {
        throw std::runtime_error("Failed to parse Podcast from CSV: value out of range");
    }
}

void Podcast::play(AudioEngine& engine) {
    //play file using audio engine
    engine.playFile(path);
    //increment play count when started
    incrementPlayCount();
}

std::string Podcast::getInfo() const {
    //if author is empty return just title
    if (author.empty()) {
        return title;
    }
    //create info with title and author
    std::ostringstream out;
    out << title << " - " << author;
    //add episode number if available
    if (episodeNumber > 0) {
        out << " (Ep " << episodeNumber << ")";
    }
    return out.str();
}

std::string Podcast::serialize() const {
    //create formatted string for csv
    std::ostringstream out;
    out << "Podcast|" << title << "|" << path << "|" << playCount << "|" << author << "|" << duration << "|" << episodeNumber;
    return out.str();
}

std::string Podcast::getTitle() const {
    //return podcast title
    return title;
}

std::string Podcast::getCreator() const {
    //return author name
    return author;
}

std::string Podcast::getPath() const {
    //return file path
    return path;
}

float Podcast::getDuration() const {
    //return episode length
    return duration;
}

int Podcast::getPlayCount() const {
    //return play count
    return playCount;
}

std::string Podcast::getType() const {
    //return type identifier
    return "Podcast";
}

std::string Podcast::getSortKey() const {
    //use title for sorting podcasts
    return title;
}

int Podcast::getEpisodeNumber() const {
    //return episode number
    return episodeNumber;
}

void Podcast::incrementPlayCount() {
    //add one to play count
    ++playCount;
}
