#pragma once

#include <string>
#include <atomic>

#include "../vendor/miniaudio.h"

//forward declarations to avoid including miniaudio in header
struct ma_engine;
struct ma_sound;
struct ma_device;

//handle all audio playback and processing
class AudioEngine {
public:
    //create and init audio engine with device
    AudioEngine();

    //clean up audio resources
    ~AudioEngine();

    //start playing audio file
    void playFile(const std::string &path);

    //stop audio but keep loaded
    void pause();

    //continue playing audio
    void resume();

    //stop and unload audio
    void stop();

    //check if audio is currently playing
    bool isPlaying() const;

    //get current audio volume level for visualizer
    float getCurrentLevel() const;

private:
    //miniaudio engine pointer
    ma_engine *engine;
    //current sound object
    ma_sound *sound;
    //audio device for processing
    ma_device *device;
    //flag to track init state
    bool initialized;

    //store audio volume level for smooth update
    //atomic makes the variable thread-safe
    std::atomic<float> currentRmsLevel{0.0f};

    //callback for audio processing
    static void dataCallback(ma_device *pDevice, void *pOutput, const void *pInput, ma_uint32 frameCount);
};
