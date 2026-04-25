//
// Created by alexa on 21/04/2026.
//

#pragma once

#include <memory>

class State;
struct ImVec2;
struct ImColor;

class VisualizerView {
public:
    explicit VisualizerView(std::shared_ptr<State> appState);

    void render() const;

private:
    std::shared_ptr<State> state;

    void renderVisualizerWindow() const;
    void renderBlobGrid(const ImVec2& topLeft, const ImVec2& size, double t, bool playing) const;
    void drawBlob(const ImVec2& center,
                  float baseRadius,
                  const ImColor& innerColor,
                  const ImColor& outerColor,
                  double t,
                  float phase,
                  bool playing) const;
};
