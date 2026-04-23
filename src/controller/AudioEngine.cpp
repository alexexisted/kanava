#define MINIAUDIO_IMPLEMENTATION
#include "../vendor/miniaudio.h"

#include "AudioEngine.h"

#include <stdexcept>

AudioEngine::AudioEngine() : engine(new ma_engine{}), sound(nullptr), initialized(false) {
    if (ma_engine_init(nullptr, engine) != MA_SUCCESS) {
        delete engine;
        engine = nullptr;
        throw std::runtime_error("Failed to initialize audio engine");
    }
    initialized = true;
}

AudioEngine::~AudioEngine() {
    stop();
    if (initialized && engine) {
        ma_engine_uninit(engine);
    }
    delete engine;
    engine = nullptr;
}

void AudioEngine::playFile(const std::string& path) {
    if (!initialized || !engine) {
        throw std::runtime_error("Audio engine is not initialized");
    }

    stop();
    sound = new ma_sound{};

    if (ma_sound_init_from_file(engine, path.c_str(), 0, nullptr, nullptr, sound) != MA_SUCCESS) {
        delete sound;
        sound = nullptr;
        throw std::runtime_error("Failed to decode/play file: " + path);
    }

    if (ma_sound_start(sound) != MA_SUCCESS) {
        ma_sound_uninit(sound);
        delete sound;
        sound = nullptr;
        throw std::runtime_error("Failed to start playback: " + path);
    }
}

void AudioEngine::pause() {
    if (sound) {
        ma_sound_stop(sound);
    }
}

void AudioEngine::resume() {
    if (sound) {
        ma_sound_start(sound);
    }
}

void AudioEngine::stop() {
    if (sound) {
        ma_sound_stop(sound);
        ma_sound_uninit(sound);
        delete sound;
        sound = nullptr;
    }
}

bool AudioEngine::isPlaying() const {
    return sound != nullptr && ma_sound_is_playing(sound) == MA_TRUE;
}

