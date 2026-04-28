#define MINIAUDIO_IMPLEMENTATION
#include "../vendor/miniaudio.h"

#include "AudioEngine.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

AudioEngine::AudioEngine()
    : engine(new ma_engine{}),
        // initialized to pointer that points nothing
      sound(nullptr),
      device(new ma_device{}),
      initialized(false),
      currentRmsLevel(0.0f) {

    //create engine config without output device
    ma_engine_config engineConfig = ma_engine_config_init();
    engineConfig.noDevice = MA_TRUE;
    engineConfig.channels = 2;
    engineConfig.sampleRate = 48000;

    //init engine and handle errors
    if (ma_engine_init(&engineConfig, engine) != MA_SUCCESS) {
        delete engine;
        engine = nullptr;
        delete device;
        device = nullptr;
        throw std::runtime_error("Failed to initialize audio engine");
    }

    //create device config for audio output
    ma_device_config deviceConfig = ma_device_config_init(ma_device_type_playback);
    deviceConfig.playback.format = ma_format_f32;
    deviceConfig.playback.channels = 2;
    deviceConfig.sampleRate = 48000;
    deviceConfig.dataCallback = dataCallback;
    deviceConfig.pUserData = this;

    //init device and clean up if failed
    if (ma_device_init(NULL, &deviceConfig, device) != MA_SUCCESS) {
        ma_engine_uninit(engine);
        delete engine;
        engine = nullptr;
        delete device;
        device = nullptr;
        throw std::runtime_error("Failed to initialize audio device");
    }

    //start the device and mark as ready
    ma_device_start(device);
    initialized = true;
}

AudioEngine::~AudioEngine() {
    //stop playback before cleanup
    stop();
    if (initialized) {
        //uninit device and engine if they were created
        if (device) {
            ma_device_uninit(device);
        }
        if (engine) {
            ma_engine_uninit(engine);
        }
    }
    //free allocated memory
    delete device;
    device = nullptr;
    delete engine;
    engine = nullptr;
}

void AudioEngine::dataCallback(ma_device *pDevice, void *pOutput, const void *pInput, ma_uint32 frameCount) {
    //cast user data back to audio engine instance
    AudioEngine *audio = static_cast<AudioEngine *>(pDevice->pUserData);

    //read frames from engine and write to output
    ma_engine_read_pcm_frames(audio->engine, pOutput, frameCount, NULL);

    //get audio samples for level calculation
    const float *frames = static_cast<const float *>(pOutput);
    const int totalSamples = frameCount * pDevice->playback.channels;

    //calculate root mean square for audio level
    float sumSq = 0.0f;
    for (int i = 0; i < totalSamples; ++i) {
        const float sample = frames[i];
        sumSq += sample * sample;
    }

    //get rms from sum of squares
    const float rms = std::sqrt(sumSq / std::max(1, totalSamples));

    //smooth the level change for visual stability
    const float prevRms = audio->currentRmsLevel.load(std::memory_order_relaxed);
    float smoothedRms;
    if (rms > prevRms) {
        //fast attack when volume goes up
        smoothedRms = prevRms * 0.15f + rms * 0.85f;
    } else {
        //slow release when volume goes down
        smoothedRms = prevRms * 0.96f + rms * 0.04f;
    }

    //store smoothed level for visualizer
    audio->currentRmsLevel.store(smoothedRms, std::memory_order_relaxed);
}

void AudioEngine::playFile(const std::string &path) {
    //check if engine is ready
    if (!initialized || !engine) {
        throw std::runtime_error("Audio engine is not initialized");
    }

    //stop previous sound if any
    stop();
    sound = new ma_sound{};

    //load audio file and handle errors
    if (ma_sound_init_from_file(engine, path.c_str(), 0, nullptr, nullptr, sound) != MA_SUCCESS) {
        delete sound;
        sound = nullptr;
        throw std::runtime_error("Failed to decode/play file: " + path);
    }

    //start audio playback
    if (ma_sound_start(sound) != MA_SUCCESS) {
        ma_sound_uninit(sound);
        delete sound;
        sound = nullptr;
        throw std::runtime_error("Failed to start playback: " + path);
    }
}

void AudioEngine::pause() {
    //stop sound without unloading
    if (sound) {
        ma_sound_stop(sound);
    }
}

void AudioEngine::resume() {
    //restart playback from current position
    if (sound) {
        ma_sound_start(sound);
    }
}

void AudioEngine::stop() {
    //unload and free sound resource
    if (sound) {
        ma_sound_stop(sound);
        ma_sound_uninit(sound);
        delete sound;
        sound = nullptr;
    }
    //reset audio level
    //because variable is atomic we use memory_order_relaxed to not wait but also there is no synchronization
    currentRmsLevel.store(0.0f, std::memory_order_relaxed);
}

bool AudioEngine::isPlaying() const {
    //check if sound exists and is currently playing
    return sound != nullptr && ma_sound_is_playing(sound) == MA_TRUE;
}

float AudioEngine::getCurrentLevel() const {
    //return zero if no sound
    if (!sound || ma_sound_is_playing(sound) != MA_TRUE) {
        return 0.0f;
    }
    //get raw rms value with scaling and clamping
    float rawRms = currentRmsLevel.load(std::memory_order_relaxed);
    return std::clamp(rawRms * 3.5f, 0.0f, 1.0f);
}
