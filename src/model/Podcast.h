//
// Created by alexa on 21/04/2026.
//

#pragma once

#include <string>
#include <vector>
#include "MediaResource.h"

//represents a podcast episode that extends MediaResource
class Podcast : public MediaResource {
public:
    //create empty podcast
    Podcast();
    //create podcast with all properties
    Podcast(std::string title, std::string author, std::string path, float duration, int playCount, int episode);

    //parse csv line and create podcast object
    static Podcast fromCsv(const std::vector<std::string>& fields);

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

    //get episode number
    int getEpisodeNumber() const;
    //increase play count by one
    void incrementPlayCount();

private:
    //podcast title
    std::string title;
    //podcast author name
    std::string author;
    //path to audio file
    std::string path;
    //episode duration
    float duration;
    //how many times played
    int playCount;
    //episode number
    int episodeNumber;
};
