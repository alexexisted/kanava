//
// Created by alexa on 21/04/2026.
//

#pragma once

class MediaResource {
public:
    //to prevent memory leaks
    virtual ~MediaResource() = default;

    virtual void play() = 0;
};
