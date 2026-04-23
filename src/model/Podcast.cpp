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
    std::string titleValue = fields.size() > 1 ? fields[1] : "Unknown Title";
    std::string pathValue = fields.size() > 2 ? fields[2] : "";
    int count = fields.size() > 3 ? std::stoi(fields[3]) : 0;
    std::string authorValue = fields.size() > 4 ? fields[4] : "Unknown Author";
    float durationValue = fields.size() > 5 ? std::stof(fields[5]) : 0.0f;
    int episodeValue = fields.size() > 6 ? std::stoi(fields[6]) : 0;
    return Podcast(titleValue, authorValue, pathValue, durationValue, count, episodeValue);
}

void Podcast::play(AudioEngine& engine) {
    engine.playFile(path);
    incrementPlayCount();
}

std::string Podcast::getInfo() const {
    if (author.empty()) {
        return title;
    }
    std::ostringstream out;
    out << title << " - " << author;
    if (episodeNumber > 0) {
        out << " (Ep " << episodeNumber << ")";
    }
    return out.str();
}

std::string Podcast::serialize() const {
    std::ostringstream out;
    out << "Podcast|" << title << "|" << path << "|" << playCount << "|" << author << "|" << duration << "|" << episodeNumber;
    return out.str();
}

std::string Podcast::getTitle() const {
    return title;
}

std::string Podcast::getCreator() const {
    return author;
}

std::string Podcast::getPath() const {
    return path;
}

float Podcast::getDuration() const {
    return duration;
}

int Podcast::getPlayCount() const {
    return playCount;
}

std::string Podcast::getType() const {
    return "Podcast";
}

std::string Podcast::getSortKey() const {
    return title;
}

int Podcast::getEpisodeNumber() const {
    return episodeNumber;
}

void Podcast::incrementPlayCount() {
    ++playCount;
}
