//
// Created by alexa on 21/04/2026.
//

#pragma once

#include <string>

class AudioEngine;

//abstract base class for all media types
class MediaResource {
public:
    //virtual destructor for proper cleanup
    virtual ~MediaResource() = default;

    //start playback using audio engine
    virtual void play(AudioEngine& engine) = 0;
    //get info string like title and artist
    virtual std::string getInfo() const = 0;
    //serialize to csv format
    virtual std::string serialize() const = 0;

    //get media title
    virtual std::string getTitle() const = 0;
    //get media creator name
    virtual std::string getCreator() const = 0;
    //get file path
    virtual std::string getPath() const = 0;
    //get duration in seconds
    virtual float getDuration() const = 0;
    //get how many times played
    virtual int getPlayCount() const = 0;
    //get type like song or podcast
    virtual std::string getType() const = 0;
    //get key for sorting items
    virtual std::string getSortKey() const = 0;

    //compare equality by type and path
    bool operator==(const MediaResource& other) const {
        return getType() == other.getType() && getPath() == other.getPath();
    }

    //compare less than by sort key
    bool operator<(const MediaResource& other) const {
        return getSortKey() < other.getSortKey();
    }

    //concatenate info with extra text
    std::string operator+(const std::string& extra) const {
        return getInfo() + " " + extra;
    }
};
