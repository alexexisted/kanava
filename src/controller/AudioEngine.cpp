#define MINIAUDIO_IMPLEMENTATION
#include "../vendor/miniaudio.h"

#include "AudioEngine.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

AudioEngine::AudioEngine()
    : engine(new ma_engine{}),
      sound(nullptr),
      device(new ma_device{}),
      initialized(false),
      currentRmsLevel(0.0f) {

    ma_engine_config engineConfig = ma_engine_config_init();
    engineConfig.noDevice = MA_TRUE;
    engineConfig.channels = 2;
    engineConfig.sampleRate = 48000;

    if (ma_engine_init(&engineConfig, engine) != MA_SUCCESS) {
        delete engine;
        engine = nullptr;
        delete device;
        device = nullptr;
        throw std::runtime_error("Failed to initialize audio engine");
    }

    ma_device_config deviceConfig = ma_device_config_init(ma_device_type_playback);
    deviceConfig.playback.format = ma_format_f32;
    deviceConfig.playback.channels = 2;
    deviceConfig.sampleRate = 48000;
    deviceConfig.dataCallback = AudioEngine::dataCallback;
    deviceConfig.pUserData = this;

    if (ma_device_init(NULL, &deviceConfig, device) != MA_SUCCESS) {
        ma_engine_uninit(engine);
        delete engine;
        engine = nullptr;
        delete device;
        device = nullptr;
        throw std::runtime_error("Failed to initialize audio device");
    }

    ma_device_start(device);
    initialized = true;
}

AudioEngine::~AudioEngine() {
    stop();
    if (initialized) {
        if (device) {
            ma_device_uninit(device);
        }
        if (engine) {
            ma_engine_uninit(engine);
        }
    }
    delete device;
    device = nullptr;
    delete engine;
    engine = nullptr;
}

void AudioEngine::dataCallback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount) {
    AudioEngine* audio = static_cast<AudioEngine*>(pDevice->pUserData);

    // Read the mixed PCM frames from the engine
    ma_engine_read_pcm_frames(audio->engine, pOutput, frameCount, NULL);

    // Calculate RMS from actual playing audio buffer to drive visualizer pulsing
    const float* frames = static_cast<const float*>(pOutput);
    const int totalSamples = frameCount * pDevice->playback.channels;

    float sumSq = 0.0f;
    for (int i = 0; i < totalSamples; ++i) {
        const float sample = frames[i];
        sumSq += sample * sample;
    }

    const float rms = std::sqrt(sumSq / std::max(1, totalSamples));

    // Smooth the RMS level value with Fast Attack and Slow Decay for visual stability
    const float prevRms = audio->currentRmsLevel.load(std::memory_order_relaxed);
    float smoothedRms;
    if (rms > prevRms) {
        smoothedRms = prevRms * 0.15f + rms * 0.85f; // Fast attack hits beat immediately
    } else {
        smoothedRms = prevRms * 0.96f + rms * 0.04f; // Slow decay falls off smoothly
    }

    audio->currentRmsLevel.store(smoothedRms, std::memory_order_relaxed);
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
    currentRmsLevel.store(0.0f, std::memory_order_relaxed);
}

bool AudioEngine::isPlaying() const {
    return sound != nullptr && ma_sound_is_playing(sound) == MA_TRUE;
}

float AudioEngine::getCurrentLevel() const {
    if (!sound || ma_sound_is_playing(sound) != MA_TRUE) {
        return 0.0f;
    }
    float rawRms = currentRmsLevel.load(std::memory_order_relaxed);
    // Apply a scaling factor to make RMS look better in UI
    // Typical audio RMS goes to ~0.3 at full volume, so multiplying by 3.5 gives a good 0-1 range
    return std::clamp(rawRms * 3.5f, 0.0f, 1.0f);
}
