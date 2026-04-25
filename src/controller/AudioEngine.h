#pragma once

#include <string>
#include <atomic>

#include "../vendor/miniaudio.h"

struct ma_engine;
struct ma_sound;
struct ma_device;

class AudioEngine {
public:
    AudioEngine();
    ~AudioEngine();

    void playFile(const std::string& path);
    void pause();
    void resume();
    void stop();
    bool isPlaying() const;
    float getCurrentLevel() const;

private:
    ma_engine* engine;
    ma_sound* sound;
    ma_device* device;
    bool initialized;

    std::atomic<float> currentRmsLevel{0.0f};

    static void dataCallback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount);
};
