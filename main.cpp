#include <iostream>
#include <memory>
#include <GLFW/glfw3.h>

#include "controller/State.h"
#include "imgui/imgui.h"
#include "imgui/imgui_impl_glfw.h"
#include "imgui/imgui_impl_opengl3.h"
#include "src/utils/SetupStyles.h"
#include "view/library/LibraryView.h"
#include "view/player_bar/PlayerView.h"
#include "view/visuals/VisualizerView.h"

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

    //state
    //multiple pointers can own the copy of the object at the same time
    std::shared_ptr<State> appState = std::make_shared<State>();

    //init views via unique pointers so main have only 1 instance of each
    std::unique_ptr<LibraryView> libraryView;
    std::unique_ptr<PlayerView> playerView;
    std::unique_ptr<VisualizerView> visualizerView;

    try {
        //returns unique_ptr that owns this object
        libraryView = std::make_unique<LibraryView>(appState, "../assets/player.csv");
        playerView = std::make_unique<PlayerView>(appState);
        visualizerView = std::make_unique<VisualizerView>(appState);
    } catch (const std::exception &e) {
        std::cerr << "Error initializing view: " << e.what() << std::endl;
        //clean up graphics resources before exiting
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();
        glfwDestroyWindow(window);
        glfwTerminate();
        return 1; //err code
    }

    //main loop of the app
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        //start frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        //draw each view
        libraryView->render();
        playerView->render();
        visualizerView->render();

        //rendering
        ImGui::Render();
        glClearColor(0.06f, 0.07f, 0.15f, 1.0f);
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
