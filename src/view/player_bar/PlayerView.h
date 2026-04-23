//
// Created by alexa on 21/04/2026.
//

#pragma once

#include <string>
#include <vector>
#include <memory>
#include "../../controller/State.h"

class PlayerView {
private:
    std::shared_ptr<State> appState;

    void renderPlayPauseButton();
    void renderPreviousButton();
    void renderNextButton();
    void renderStopButton();
    void renderSongInfo();
    void renderControls();

public:
    PlayerView(std::shared_ptr<State> state);
    ~PlayerView();

    void render();
};
