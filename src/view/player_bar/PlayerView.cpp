//
// Created by alexa on 21/04/2026.
//

#include "../src/view/player_bar/PlayerView.h"
#include <imgui.h>

PlayerView::PlayerView(std::shared_ptr<State> state) : appState(state) {
}

PlayerView::~PlayerView() = default;

void PlayerView::renderPlayPauseButton() {
    if (!appState) return;
    bool playing = appState->getIsPlaying();
    const char *playLabel = playing ? "Pause" : "Play";

    if (ImGui::Button(playLabel, ImVec2(50.0f, 35.0f))) {
        if (playing) {
            appState->pause();
        } else {
            appState->play();
        }
    }
}

void PlayerView::renderPreviousButton() {
    if (ImGui::Button("|<", ImVec2(50.0f, 35.0f))) {
        if (appState) appState->previousSong();
    }
}

void PlayerView::renderNextButton() {
    if (ImGui::Button(">|", ImVec2(50.0f, 35.0f))) {
        if (appState) appState->nextSong();
    }
}

void PlayerView::renderStopButton() {
    if (ImGui::Button("Stop", ImVec2(50.0f, 35.0f))) {
        if (appState) appState->stop();
    }
}

void PlayerView::renderSongInfo() {
    ImGui::BeginGroup();
    float infoOffsetY = (80.0f - ImGui::GetTextLineHeightWithSpacing() * 2.0f) * 0.5f;
    ImGui::SetCursorPosY(infoOffsetY > 0 ? infoOffsetY : 0);

    std::string title = appState ? appState->getCurrentMediaTitle() : "Unknown Track";
    std::string artist = appState ? appState->getCurrentMediaArtist() : "";

    ImGui::TextUnformatted(title.empty() ? "Unknown Track" : title.c_str());
    if (!artist.empty()) {
        ImGui::TextDisabled("%s", artist.c_str());
    }
    ImGui::EndGroup();
}

void PlayerView::renderControls() {
    ImGuiIO &io = ImGui::GetIO();
    float buttonWidth = 50.0f;
    float buttonHeight = 35.0f;
    float spacing = 15.0f;
    float totalControlsWidth = (buttonWidth * 3) + (spacing * 2);

    ImGui::SetCursorPosX((io.DisplaySize.x - totalControlsWidth) * 0.5f);
    ImGui::SetCursorPosY((80.0f - buttonHeight) * 0.5f);

    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(spacing, 0));

    renderPreviousButton();
    ImGui::SameLine();
    renderPlayPauseButton();
    ImGui::SameLine();
    renderNextButton();

    ImGui::PopStyleVar();
}

void PlayerView::render() {
    ImGuiIO &io = ImGui::GetIO();
    float bottomBarHeight = 80.0f;
    float playerPosY = io.DisplaySize.y - bottomBarHeight;

    ImGui::SetNextWindowPos(ImVec2(0, playerPosY), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(io.DisplaySize.x, bottomBarHeight), ImGuiCond_Always);

    if (ImGui::Begin("PlayerControls", nullptr,
                     ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
                     ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoCollapse)) {
        renderSongInfo();
        renderControls();

        ImGui::End();
    }
}
