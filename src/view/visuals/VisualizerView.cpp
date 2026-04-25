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
constexpr float kVisualizerSize = 500.0f;
constexpr int kBlobSegments = 56;

ImVec2 mixVec2(const ImVec2& a, const ImVec2& b, float t) {
    return ImVec2(a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t);
}

float fractf(float v) {
    return v - std::floor(v);
}

float hash01(float seed) {
    return fractf(std::sin(seed) * 43758.5453f);
}

ImVec4 randomRichColor(float seed, float alpha) {
    float h = hash01(seed);
    float s = 0.8f + hash01(seed + 1.23f) * 0.2f; // Very high saturation, 0.8-1.0
    float v = 1.0f; // Maximum brightness
    float r, g, b;
    ImGui::ColorConvertHSVtoRGB(h, s, v, r, g, b);
    return ImVec4(r, g, b, alpha);
}

ImVec4 mixColor(const ImVec4& a, const ImVec4& b, float t) {
    return ImVec4(a.x + (b.x - a.x) * t,
                  a.y + (b.y - a.y) * t,
                  a.z + (b.z - a.z) * t,
                  a.w + (b.w - a.w) * t);
}
}

VisualizerView::VisualizerView(std::shared_ptr<State> appState)
    : state(std::move(appState)) {
    if (!state) {
        throw std::runtime_error("VisualizerView requires valid shared State");
    }
}

void VisualizerView::render() const {
    renderVisualizerWindow();
}

void VisualizerView::renderVisualizerWindow() const {
    const ImGuiIO& io = ImGui::GetIO();
    const ImVec2 windowSize(kVisualizerSize, kVisualizerSize);
    const ImVec2 windowPos((io.DisplaySize.x - windowSize.x) * 0.5f,
                           (io.DisplaySize.y - windowSize.y) * 0.5f - 20.0f);

    ImGui::SetNextWindowPos(windowPos, ImGuiCond_Always);
    ImGui::SetNextWindowSize(windowSize, ImGuiCond_Always);

    const ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar |
                                   ImGuiWindowFlags_NoResize |
                                   ImGuiWindowFlags_NoCollapse |
                                   ImGuiWindowFlags_NoScrollbar |
                                   ImGuiWindowFlags_NoMove |
                                   ImGuiWindowFlags_NoBackground;

    if (!ImGui::Begin("Visualizer", nullptr, flags)) {
        ImGui::End();
        return;
    }

    const ImVec2 regionTopLeft = ImGui::GetCursorScreenPos();
    renderBlobGrid(regionTopLeft, ImVec2(kVisualizerSize, kVisualizerSize), ImGui::GetTime(), state->getIsPlaying());

    ImGui::Dummy(ImVec2(kVisualizerSize, kVisualizerSize));
    ImGui::End();
}

void VisualizerView::renderBlobGrid(const ImVec2& topLeft, const ImVec2& size, double t, bool playing) const {
    const ImVec2 center(topLeft.x + size.x * 0.5f, topLeft.y + size.y * 0.5f);
    const float baseRadius = std::min(size.x, size.y) * 0.24f;

    const ImColor innerColor(108, 99, 255, 220);
    const ImColor outerColor(76, 69, 218, 180);

    drawBlob(center, baseRadius, innerColor, outerColor, t, 0.35f, playing);
}

void VisualizerView::drawBlob(const ImVec2& center,
                              float baseRadius,
                              const ImColor& innerColor,
                              const ImColor& outerColor,
                              double t,
                              float phase,
                              bool playing) const {
    ImDrawList* drawList = ImGui::GetWindowDrawList();

    const float tf = static_cast<float>(t);
    const float audioLevel = std::clamp(state->getCurrentAudioLevel(), 0.0f, 1.0f);

    // Constant frequency to prevent phase shifts that were causing severe jerking when audioLevel changes
    const float stateCycle = playing ? 2.0f : 4.6f;
    const float cycle = tf / stateCycle;
    const float stepA = std::floor(cycle);
    const float stepB = stepA + 1.0f;
    const float blend = cycle - stepA;
    const float smoothBlend = blend * blend * (3.0f - 2.0f * blend);

    // Smoothly transition between random rich colors. Full opacity (alpha = 1.0f)
    const ImVec4 innerA = randomRichColor(stepA * 1.73f + phase * 13.0f, 1.0f);
    const ImVec4 innerB = randomRichColor(stepB * 1.73f + phase * 13.0f, 1.0f);
    const ImVec4 outerA = randomRichColor(stepA * 2.11f + phase * 17.0f, 1.0f);
    const ImVec4 outerB = randomRichColor(stepB * 2.11f + phase * 17.0f, 1.0f);

    const ImColor dynamicInner(mixColor(innerA, innerB, smoothBlend));
    const ImColor dynamicOuter(mixColor(outerA, outerB, smoothBlend));

    // Randomized morph profile per cycle with smooth interpolation.
    const float freq1 = (2.0f + std::floor(hash01(stepA + phase * 5.0f) * 5.0f));
    const float freq2 = (3.0f + std::floor(hash01(stepA + phase * 7.0f + 19.0f) * 6.0f));
    const float freq1Next = (2.0f + std::floor(hash01(stepB + phase * 5.0f) * 5.0f));
    const float freq2Next = (3.0f + std::floor(hash01(stepB + phase * 7.0f + 19.0f) * 6.0f));

    const float w1A = 0.35f + hash01(stepA + phase * 31.0f) * 0.55f;
    const float w2A = 0.35f + hash01(stepA + phase * 37.0f + 7.0f) * 0.55f;
    const float w1B = 0.35f + hash01(stepB + phase * 31.0f) * 0.55f;
    const float w2B = 0.35f + hash01(stepB + phase * 37.0f + 7.0f) * 0.55f;

    const float f1 = freq1 + (freq1Next - freq1) * smoothBlend;
    const float f2 = freq2 + (freq2Next - freq2) * smoothBlend;
    const float w1 = w1A + (w1B - w1A) * smoothBlend;
    const float w2 = w2A + (w2B - w2A) * smoothBlend;

    const float rhythmicBoost = playing ? (0.35f + audioLevel * 1.5f) : 0.0f;
    const float amp = playing ? (0.2f + hash01(stepA + 101.0f) * 0.05f + audioLevel * 0.25f) : 0.08f;
    const float pulseStrength = playing ? (0.08f + audioLevel * 0.35f) : 0.05f;

    // Fixed multiplier for time to prevent harsh sin wave jumps
    const float pulseRate = playing ? 2.6f : 1.0f;
    const float pulse = 1.0f + std::sin(tf * pulseRate + phase) * pulseStrength;

    ImVec2 points[kBlobSegments];
    for (int i = 0; i < kBlobSegments; ++i) {
        const float a = static_cast<float>(i) / static_cast<float>(kBlobSegments) * 6.28318530718f;
        const float n1 = std::sin(a * f1 + tf * (playing ? 3.8f : 1.6f) + phase) * w1;
        const float n2 = std::cos(a * f2 - tf * (playing ? 2.8f : 1.2f) + phase * 0.6f) * w2;
        const float r = baseRadius * pulse * (1.0f + (n1 + n2) * (amp + rhythmicBoost * 0.09f) * 0.5f);
        points[i] = ImVec2(center.x + std::cos(a) * r, center.y + std::sin(a) * r);
    }

    drawList->AddConvexPolyFilled(points, kBlobSegments, dynamicOuter);

    ImVec2 core[kBlobSegments];
    for (int i = 0; i < kBlobSegments; ++i) {
        core[i] = mixVec2(center, points[i], 0.67f);
    }
    drawList->AddConvexPolyFilled(core, kBlobSegments, dynamicInner);
}
