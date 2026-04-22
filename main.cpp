#include <iostream>
#include <GLFW/glfw3.h>
#include "imgui/imgui.h"
#include "imgui/imgui_impl_glfw.h"
#include "imgui/imgui_impl_opengl3.h"
#include "src/utils/SetupStyles.h"
#include "view/library/LibraryView.h"


class PlayerView;
class LibraryView;

int main() {
    if (!glfwInit()) return 1;
    //something for apple devices
#if defined(__APPLE__)
    const char *glsl_version = "#version 150";
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 2);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE); //3.2+ only
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

#else
    // GL 3.0 + GLSL 130
    const char *glsl_version = "#version 130";
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
#endif

    GLFWwindow *window = glfwCreateWindow(1280, 720, "Kanava", NULL, NULL);
    glfwMakeContextCurrent(window);

    //setup context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init(glsl_version);

    SetupStyles();

    //init LibraryView
    std::unique_ptr<LibraryView> libraryView;
    try {
        libraryView = std::make_unique<LibraryView>("../assets/player.csv");
    } catch (const std::exception &e) {
        std::cerr << "Error initializing LibraryView: " << e.what() << std::endl;
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();
        glfwDestroyWindow(window);
        glfwTerminate();
        return 1;
    }

    //main loop of the app
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        //start frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // Render LibraryView
        libraryView->render();

        // Debug: Show selected media info
        int selectedIndex = libraryView->getSelectedMediaIndex();
        if (selectedIndex >= 0) {
            std::string selectedPath = libraryView->getSelectedMediaPath();
        }

        // ImVec2 displaySize = ImGui::GetIO().DisplaySize;
        // ImGuiWindowFlags windowFlags = ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize |
        //                                ImGuiWindowFlags_NoMove
        //                                | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoBringToFrontOnFocus;

        //rendering
        ImGui::Render();
        glClearColor(0.06f, 0.07f, 0.15f, 1.0f); // Bright background outside ImGui
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window);
    }
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
