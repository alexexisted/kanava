#pragma once

#include <string>

struct ma_engine;
struct ma_sound;

class AudioEngine {
public:
    AudioEngine();
    ~AudioEngine();

    void playFile(const std::string& path);
    void pause();
    void resume();
    void stop();
    bool isPlaying() const;

private:
    ma_engine* engine;
    ma_sound* sound;
    bool initialized;
};

