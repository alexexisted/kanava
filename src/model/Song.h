//
// Created by alexa on 21/04/2026.
//

#pragma once

#include <string>
#include <vector>
#include "MediaResource.h"

//represents a single music track that extends MediaResource
class Song : public MediaResource {
public:
    //create empty song
    Song();
    //create song with all properties
    Song(std::string title, std::string artist, std::string path, float duration, int playCount);

    //parse csv line and create song object
    static Song fromCsv(const std::vector<std::string>& fields);

    //implement play method
    void play(AudioEngine& engine) override;
    //implement getInfo method
    std::string getInfo() const override;
    //implement serialize method
    std::string serialize() const override;
    //implement getTitle method
    std::string getTitle() const override;
    //implement getCreator method
    std::string getCreator() const override;
    //implement getPath method
    std::string getPath() const override;
    //implement getDuration method
    float getDuration() const override;
    //implement getPlayCount method
    int getPlayCount() const override;
    //implement getType method
    std::string getType() const override;
    //implement getSortKey method
    std::string getSortKey() const override;

    //increase play count by one
    void incrementPlayCount();

private:
    //song title name
    std::string title;
    //artist name
    std::string artist;
    //path to audio file
    std::string path;
    //song duration
    float duration;
    //how many times played
    int playCount;
};
