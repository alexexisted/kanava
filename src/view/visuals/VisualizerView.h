//
// Created by alexa on 21/04/2026.
//

#pragma once

#include <memory>

class State;
struct ImVec2;
struct ImColor;

//render animated blob visualizer that responds to audio
class VisualizerView {
public:
    //init with state reference for audio level
    explicit VisualizerView(std::shared_ptr<State> appState);

    //render visualizer window
    void render() const;

private:
    //reference to app state for audio data
    std::shared_ptr<State> state;

    //render the main visualizer window
    void renderVisualizerWindow() const;
    //render blob grid with animation
    void renderBlobGrid(const ImVec2& topLeft, const ImVec2& size, double t, bool playing) const;
    //draw single animated blob shape
    void drawBlob(const ImVec2& center,
                  float baseRadius,
                  const ImColor& innerColor,
                  const ImColor& outerColor,
                  double t,
                  float phase,
                  bool playing) const;
};
