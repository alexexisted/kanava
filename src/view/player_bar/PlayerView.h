//
// Created by alexa on 21/04/2026.
//

#pragma once

#include <string>
#include <vector>
#include <memory>
#include "../../controller/State.h"

//render bottom player bar with controls and song info
class PlayerView {
private:
    //reference to app state
    std::shared_ptr<State> appState;

    //render play or pause button
    void renderPlayPauseButton();
    //render previous song button
    void renderPreviousButton();
    //render next song button
    void renderNextButton();
    //render stop button
    void renderStopButton();
    //render current song title and artist
    void renderSongInfo();
    //render all control buttons centered
    void renderControls();

public:
    //init with state reference
    PlayerView(std::shared_ptr<State> state);
    //cleanup
    ~PlayerView();

    //render the entire player view
    void render();
};
