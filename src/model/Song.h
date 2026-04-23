//
// Created by alexa on 21/04/2026.
//

#pragma once

#include <string>
#include <vector>
#include "MediaResource.h"

class Song : public MediaResource {
public:
    Song();
    Song(std::string title, std::string artist, std::string path, float duration, int playCount);

    static Song fromCsv(const std::vector<std::string>& fields);

    void play(AudioEngine& engine) override;
    std::string getInfo() const override;
    std::string serialize() const override;
    std::string getTitle() const override;
    std::string getCreator() const override;
    std::string getPath() const override;
    float getDuration() const override;
    int getPlayCount() const override;
    std::string getType() const override;
    std::string getSortKey() const override;

    void incrementPlayCount();

private:
    std::string title;
    std::string artist;
    std::string path;
    float duration;
    int playCount;
};
