//
// Created by alexa on 21/04/2026.
//
#include "../src/utils/SetupStyles.h"
#include "../../imgui/imgui.h"

//setup theme colors and styles for imgui
void SetupStyles() {

    ImGuiStyle& style = ImGui::GetStyle();

    //set rounding for UI elements
    style.WindowRounding = 4.0f;
    style.ChildRounding = 3.0f;
    style.FrameRounding = 3.0f;
    style.PopupRounding = 3.0f;
    style.ScrollbarRounding = 3.0f;
    style.GrabRounding = 3.0f;
    style.TabRounding = 3.0f;

    //set padding around elements
    style.WindowPadding = ImVec2(12, 12);
    style.FramePadding = ImVec2(8, 6);
    style.ItemSpacing = ImVec2(10, 8);
    style.ItemInnerSpacing = ImVec2(6, 6);

    //get color array
    ImVec4* colors = style.Colors;

    //text colors
    colors[ImGuiCol_Text]                   = ImVec4(0.00f, 0.85f, 1.00f, 1.00f);
    colors[ImGuiCol_TextDisabled]           = ImVec4(0.30f, 0.40f, 0.60f, 1.00f);

    //background colors
    colors[ImGuiCol_WindowBg]               = ImVec4(0.06f, 0.07f, 0.15f, 1.00f);
    colors[ImGuiCol_ChildBg]                = ImVec4(0.08f, 0.09f, 0.18f, 1.00f);
    colors[ImGuiCol_PopupBg]                = ImVec4(0.08f, 0.09f, 0.18f, 0.98f);
    colors[ImGuiCol_Border]                 = ImVec4(1.00f, 0.00f, 0.56f, 0.50f);
    colors[ImGuiCol_BorderShadow]           = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);

    //frame colors
    colors[ImGuiCol_FrameBg]                = ImVec4(0.10f, 0.12f, 0.22f, 1.00f);
    colors[ImGuiCol_FrameBgHovered]         = ImVec4(0.15f, 0.20f, 0.35f, 1.00f);
    colors[ImGuiCol_FrameBgActive]          = ImVec4(0.20f, 0.28f, 0.45f, 1.00f);

    //title bar colors
    colors[ImGuiCol_TitleBg]                = ImVec4(0.06f, 0.07f, 0.15f, 1.00f);
    colors[ImGuiCol_TitleBgActive]          = ImVec4(1.00f, 0.00f, 0.56f, 0.80f);
    colors[ImGuiCol_TitleBgCollapsed]       = ImVec4(0.06f, 0.07f, 0.15f, 1.00f);

    //menu bar colors
    colors[ImGuiCol_MenuBarBg]              = ImVec4(0.08f, 0.09f, 0.18f, 1.00f);

    //scrollbar colors
    colors[ImGuiCol_ScrollbarBg]            = ImVec4(0.06f, 0.07f, 0.15f, 1.00f);
    colors[ImGuiCol_ScrollbarGrab]          = ImVec4(1.00f, 0.00f, 0.56f, 0.60f);
    colors[ImGuiCol_ScrollbarGrabHovered]   = ImVec4(1.00f, 0.00f, 0.56f, 0.80f);
    colors[ImGuiCol_ScrollbarGrabActive]    = ImVec4(1.00f, 0.00f, 0.56f, 1.00f);

    //checkbox and slider colors
    colors[ImGuiCol_CheckMark]              = ImVec4(0.00f, 0.85f, 1.00f, 1.00f);
    colors[ImGuiCol_SliderGrab]             = ImVec4(0.00f, 0.85f, 1.00f, 1.00f);
    colors[ImGuiCol_SliderGrabActive]       = ImVec4(1.00f, 0.76f, 0.03f, 1.00f);

    //button colors
    colors[ImGuiCol_Button]                 = ImVec4(1.00f, 0.00f, 0.56f, 0.60f);
    colors[ImGuiCol_ButtonHovered]          = ImVec4(1.00f, 0.00f, 0.56f, 0.85f);
    colors[ImGuiCol_ButtonActive]           = ImVec4(1.00f, 0.76f, 0.03f, 1.00f);

    //header colors
    colors[ImGuiCol_Header]                 = ImVec4(1.00f, 0.00f, 0.56f, 0.40f);
    colors[ImGuiCol_HeaderHovered]          = ImVec4(1.00f, 0.00f, 0.56f, 0.65f);
    colors[ImGuiCol_HeaderActive]           = ImVec4(1.00f, 0.00f, 0.56f, 0.90f);

    //separator colors
    colors[ImGuiCol_Separator]              = ImVec4(0.00f, 0.85f, 1.00f, 0.30f);
    colors[ImGuiCol_SeparatorHovered]       = ImVec4(0.00f, 0.85f, 1.00f, 0.60f);
    colors[ImGuiCol_SeparatorActive]        = ImVec4(0.00f, 0.85f, 1.00f, 1.00f);

    //text selection colors
    colors[ImGuiCol_TextSelectedBg]         = ImVec4(1.00f, 0.00f, 0.56f, 0.40f);

    //plot colors
    colors[ImGuiCol_PlotLines]              = ImVec4(0.00f, 0.85f, 1.00f, 1.00f);
    colors[ImGuiCol_PlotLinesHovered]       = ImVec4(1.00f, 0.76f, 0.03f, 1.00f);
    colors[ImGuiCol_PlotHistogram]          = ImVec4(1.00f, 0.00f, 0.56f, 1.00f);
    colors[ImGuiCol_PlotHistogramHovered]   = ImVec4(1.00f, 0.76f, 0.03f, 1.00f);

    //tab colors
    colors[ImGuiCol_Tab]                    = ImVec4(0.10f, 0.12f, 0.22f, 1.00f);
    colors[ImGuiCol_TabHovered]             = ImVec4(1.00f, 0.00f, 0.56f, 0.60f);
    colors[ImGuiCol_TabActive]              = ImVec4(1.00f, 0.00f, 0.56f, 1.00f);
    colors[ImGuiCol_TabUnfocused]           = ImVec4(0.10f, 0.12f, 0.22f, 1.00f);
    colors[ImGuiCol_TabUnfocusedActive]     = ImVec4(0.20f, 0.25f, 0.40f, 1.00f);

    //resize grip colors
    colors[ImGuiCol_ResizeGrip]             = ImVec4(0.00f, 0.85f, 1.00f, 0.40f);
    colors[ImGuiCol_ResizeGripHovered]      = ImVec4(0.00f, 0.85f, 1.00f, 0.70f);
    colors[ImGuiCol_ResizeGripActive]       = ImVec4(1.00f, 0.76f, 0.03f, 1.00f);
}
