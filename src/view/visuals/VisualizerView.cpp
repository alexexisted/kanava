//
// Created by alexa on 21/04/2026.
//

#include "VisualizerView.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <stdexcept>

#include "imgui/imgui.h"
#include "src/controller/State.h"

namespace {
//visualizer size in pixels
constexpr float kVisualizerSize = 500.0f;
//segments for smooth blob shape
constexpr int kBlobSegments = 56;

//interpolate between two 2d points
ImVec2 mixVec2(const ImVec2& a, const ImVec2& b, float t) {
    return ImVec2(a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t);
}

//get fractional part of float
float fractf(float v) {
    return v - std::floor(v);
}

//hash function that returns 0 to 1
float hash01(float seed) {
    return fractf(std::sin(seed) * 43758.5453f);
}

//generate random color from seed
ImVec4 randomRichColor(float seed, float alpha) {
    //get hue from hash
    float h = hash01(seed);
    //saturation always high
    float s = 0.8f + hash01(seed + 1.23f) * 0.2f;
    //max brightness
    float v = 1.0f;
    //convert hsv to rgb
    float r, g, b;
    ImGui::ColorConvertHSVtoRGB(h, s, v, r, g, b);
    return ImVec4(r, g, b, alpha);
}

//interpolate between two colors
ImVec4 mixColor(const ImVec4& a, const ImVec4& b, float t) {
    return ImVec4(a.x + (b.x - a.x) * t,
                  a.y + (b.y - a.y) * t,
                  a.z + (b.z - a.z) * t,
                  a.w + (b.w - a.w) * t);
}
}

VisualizerView::VisualizerView(std::shared_ptr<State> appState)
    : state(std::move(appState)) {
    //check if state is valid
    if (!state) {
        throw std::runtime_error("VisualizerView requires valid shared State");
    }
}

void VisualizerView::render() const {
    //render main window
    renderVisualizerWindow();
}

void VisualizerView::renderVisualizerWindow() const {
    //get display info
    const ImGuiIO& io = ImGui::GetIO();
    //visualizer size
    const ImVec2 windowSize(kVisualizerSize, kVisualizerSize);
    //center window on screen
    const ImVec2 windowPos((io.DisplaySize.x - windowSize.x) * 0.5f,
                           (io.DisplaySize.y - windowSize.y) * 0.5f - 20.0f);

    //set window position and size
    ImGui::SetNextWindowPos(windowPos, ImGuiCond_Always);
    ImGui::SetNextWindowSize(windowSize, ImGuiCond_Always);

    //window flags to hide decorations
    const ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar |
                                   ImGuiWindowFlags_NoResize |
                                   ImGuiWindowFlags_NoCollapse |
                                   ImGuiWindowFlags_NoScrollbar |
                                   ImGuiWindowFlags_NoMove |
                                   ImGuiWindowFlags_NoBackground;

    //create window
    if (!ImGui::Begin("Visualizer", nullptr, flags)) {
        ImGui::End();
        return;
    }

    //get current screen position
    const ImVec2 regionTopLeft = ImGui::GetCursorScreenPos();
    //render animation
    renderBlobGrid(regionTopLeft, ImVec2(kVisualizerSize, kVisualizerSize), ImGui::GetTime(), state->getIsPlaying());

    //add dummy to fill space
    ImGui::Dummy(ImVec2(kVisualizerSize, kVisualizerSize));
    ImGui::End();
}

void VisualizerView::renderBlobGrid(const ImVec2& topLeft, const ImVec2& size, double t, bool playing) const {
    //calculate center position
    const ImVec2 center(topLeft.x + size.x * 0.5f, topLeft.y + size.y * 0.5f);
    //calculate radius based on size
    const float baseRadius = std::min(size.x, size.y) * 0.24f;

    //inner blob color
    const ImColor innerColor(108, 99, 255, 220);
    //outer blob color
    const ImColor outerColor(76, 69, 218, 180);

    //draw the blob
    drawBlob(center, baseRadius, innerColor, outerColor, t, 0.35f, playing);
}

void VisualizerView::drawBlob(const ImVec2& center,
                              float baseRadius,
                              const ImColor& innerColor,
                              const ImColor& outerColor,
                              double t,
                              float phase,
                              bool playing) const {
    //get draw list for rendering
    ImDrawList* drawList = ImGui::GetWindowDrawList();

    //convert time to float
    const float tf = static_cast<float>(t);
    //get current audio level
    const float audioLevel = std::clamp(state->getCurrentAudioLevel(), 0.0f, 1.0f);

    //animation cycle speed
    const float stateCycle = playing ? 2.0f : 4.6f;
    //calculate cycle position
    const float cycle = tf / stateCycle;
    //floor to get current step
    const float stepA = std::floor(cycle);
    //next step
    const float stepB = stepA + 1.0f;
    //blend between steps
    const float blend = cycle - stepA;
    //smooth interpolation
    const float smoothBlend = blend * blend * (3.0f - 2.0f * blend);

    //generate random colors for smooth transitions
    const ImVec4 innerA = randomRichColor(stepA * 1.73f + phase * 13.0f, 1.0f);
    const ImVec4 innerB = randomRichColor(stepB * 1.73f + phase * 13.0f, 1.0f);
    const ImVec4 outerA = randomRichColor(stepA * 2.11f + phase * 17.0f, 1.0f);
    const ImVec4 outerB = randomRichColor(stepB * 2.11f + phase * 17.0f, 1.0f);

    //interpolate colors
    const ImColor dynamicInner(mixColor(innerA, innerB, smoothBlend));
    const ImColor dynamicOuter(mixColor(outerA, outerB, smoothBlend));

    //randomly select wave frequencies
    const float freq1 = (2.0f + std::floor(hash01(stepA + phase * 5.0f) * 5.0f));
    const float freq2 = (3.0f + std::floor(hash01(stepA + phase * 7.0f + 19.0f) * 6.0f));
    const float freq1Next = (2.0f + std::floor(hash01(stepB + phase * 5.0f) * 5.0f));
    const float freq2Next = (3.0f + std::floor(hash01(stepB + phase * 7.0f + 19.0f) * 6.0f));

    //randomly select wave weights
    const float w1A = 0.35f + hash01(stepA + phase * 31.0f) * 0.55f;
    const float w2A = 0.35f + hash01(stepA + phase * 37.0f + 7.0f) * 0.55f;
    const float w1B = 0.35f + hash01(stepB + phase * 31.0f) * 0.55f;
    const float w2B = 0.35f + hash01(stepB + phase * 37.0f + 7.0f) * 0.55f;

    //blend frequencies and weights
    const float f1 = freq1 + (freq1Next - freq1) * smoothBlend;
    const float f2 = freq2 + (freq2Next - freq2) * smoothBlend;
    const float w1 = w1A + (w1B - w1A) * smoothBlend;
    const float w2 = w2A + (w2B - w2A) * smoothBlend;

    //calculate wave amplitudes
    const float rhythmicBoost = playing ? (0.35f + audioLevel * 1.5f) : 0.0f;
    const float amp = playing ? (0.2f + hash01(stepA + 101.0f) * 0.05f + audioLevel * 0.25f) : 0.08f;
    const float pulseStrength = playing ? (0.08f + audioLevel * 0.35f) : 0.05f;

    //calculate pulse effect
    const float pulseRate = playing ? 2.6f : 1.0f;
    const float pulse = 1.0f + std::sin(tf * pulseRate + phase) * pulseStrength;

    //generate blob shape points
    ImVec2 points[kBlobSegments];
    for (int i = 0; i < kBlobSegments; ++i) {
        //angle around circle
        const float a = static_cast<float>(i) / static_cast<float>(kBlobSegments) * 6.28318530718f;
        //combine two sine waves for organic shape
        const float n1 = std::sin(a * f1 + tf * (playing ? 3.8f : 1.6f) + phase) * w1;
        const float n2 = std::cos(a * f2 - tf * (playing ? 2.8f : 1.2f) + phase * 0.6f) * w2;
        //calculate radius with distortion
        const float r = baseRadius * pulse * (1.0f + (n1 + n2) * (amp + rhythmicBoost * 0.09f) * 0.5f);
        //convert to screen coordinates
        points[i] = ImVec2(center.x + std::cos(a) * r, center.y + std::sin(a) * r);
    }

    //draw outer blob
    drawList->AddConvexPolyFilled(points, kBlobSegments, dynamicOuter);

    //calculate inner core points
    ImVec2 core[kBlobSegments];
    for (int i = 0; i < kBlobSegments; ++i) {
        //interpolate between center and outer
        core[i] = mixVec2(center, points[i], 0.67f);
    }
    //draw inner core
    drawList->AddConvexPolyFilled(core, kBlobSegments, dynamicInner);
}
