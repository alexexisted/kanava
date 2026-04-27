//
// Created by alexa on 21/04/2026.
//

#pragma once

#include <string>

class AudioEngine;

class MediaResource {
public:
    virtual ~MediaResource() = default;

    virtual void play(AudioEngine& engine) = 0;
    virtual std::string getInfo() const = 0;
    virtual std::string serialize() const = 0;

    virtual std::string getTitle() const = 0;
    virtual std::string getCreator() const = 0;
    virtual std::string getPath() const = 0;
    virtual float getDuration() const = 0;
    virtual int getPlayCount() const = 0;
    virtual std::string getType() const = 0;
    virtual std::string getSortKey() const = 0;

    //overloading
    bool operator==(const MediaResource& other) const {
        return getType() == other.getType() && getPath() == other.getPath();
    }

    bool operator<(const MediaResource& other) const {
        return getSortKey() < other.getSortKey();
    }

    std::string operator+(const std::string& extra) const {
        return getInfo() + " " + extra;
    }
};
