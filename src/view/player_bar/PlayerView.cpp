//
// Created by alexa on 21/04/2026.
//

#include "PlayerView.h"
#include <imgui.h>

PlayerView::PlayerView(std::shared_ptr<State> state) : appState(state) {
}

PlayerView::~PlayerView() = default;

void PlayerView::renderPlayPauseButton() {
    //return if no state
    if (!appState) return;
    //get current playing status
    bool playing = appState->getIsPlaying();
    //choose label based on status
    const char *playLabel = playing ? "Pause" : "Play";

    //if button clicked
    if (ImGui::Button(playLabel, ImVec2(50.0f, 35.0f))) {
        if (playing) {
            //pause if playing
            appState->pause();
        } else {
            //play if paused
            appState->play();
        }
    }
}

void PlayerView::renderPreviousButton() {
    //if previous button clicked
    if (ImGui::Button("|<", ImVec2(50.0f, 35.0f))) {
        //play previous song
        if (appState) appState->previous();
    }
}

void PlayerView::renderNextButton() {
    //if next button clicked
    if (ImGui::Button(">|", ImVec2(50.0f, 35.0f))) {
        //play next song
        if (appState) appState->next();
    }
}

void PlayerView::renderStopButton() {
    //if stop button clicked
    if (ImGui::Button("Stop", ImVec2(50.0f, 35.0f))) {
        //stop playback
        if (appState) appState->stop();
    }
}

void PlayerView::renderSongInfo() {
    //start button group for alignment
    ImGui::BeginGroup();
    //calculate offset to center text vertically
    float infoOffsetY = (80.0f - ImGui::GetTextLineHeightWithSpacing() * 2.0f) * 0.5f;
    ImGui::SetCursorPosY(infoOffsetY > 0 ? infoOffsetY : 0);

    //get current song info
    std::string title = appState ? appState->getCurrentMediaTitle() : "Unknown Track";
    std::string creator = appState ? appState->getCurrentMediaCreator() : "";

    //show title
    ImGui::TextUnformatted(title.empty() ? "Unknown Track" : title.c_str());
    //show artist in gray
    if (!creator.empty()) {
        ImGui::TextDisabled("%s", creator.c_str());
    }
    ImGui::EndGroup();
}

void PlayerView::renderControls() {
    //get display size
    ImGuiIO &io = ImGui::GetIO();
    //button dimensions
    float buttonWidth = 50.0f;
    float buttonHeight = 35.0f;
    //space between buttons
    float spacing = 15.0f;
    //total width of controls
    float totalControlsWidth = (buttonWidth * 3) + (spacing * 2);

    //center controls horizontally
    ImGui::SetCursorPosX((io.DisplaySize.x - totalControlsWidth) * 0.5f);
    //center controls vertically
    ImGui::SetCursorPosY((80.0f - buttonHeight) * 0.5f);

    //set spacing between buttons
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(spacing, 0));

    //render buttons in order
    renderPreviousButton();
    ImGui::SameLine();
    renderPlayPauseButton();
    ImGui::SameLine();
    renderNextButton();

    ImGui::PopStyleVar();
}

void PlayerView::render() {
    //get display info
    ImGuiIO &io = ImGui::GetIO();
    //player bar height
    float bottomBarHeight = 80.0f;
    //position at bottom
    float playerPosY = io.DisplaySize.y - bottomBarHeight;

    //set window position and size
    ImGui::SetNextWindowPos(ImVec2(0, playerPosY), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(io.DisplaySize.x, bottomBarHeight), ImGuiCond_Always);

    //create player window
    if (ImGui::Begin("PlayerControls", nullptr,
                     ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
                     ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoCollapse)) {
        //render song info
        renderSongInfo();
        //render control buttons
        renderControls();

        ImGui::End();
    }
}
