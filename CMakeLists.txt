cmake_minimum_required(VERSION 4.1)
project(kanava)

set(CMAKE_CXX_STANDARD 23)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)

set(IMGUI_DIR ${CMAKE_CURRENT_SOURCE_DIR}/imgui)
set(IMGUI_SOURCES
        ${IMGUI_DIR}/imgui.cpp
        ${IMGUI_DIR}/imgui_demo.cpp
        ${IMGUI_DIR}/imgui_draw.cpp
        ${IMGUI_DIR}/imgui_tables.cpp
        ${IMGUI_DIR}/imgui_widgets.cpp
        ${IMGUI_DIR}/imgui_impl_glfw.cpp
        ${IMGUI_DIR}/imgui_impl_opengl3.cpp
)

add_executable(kanava
        main.cpp
        src/utils/SetupStyles.cpp
        src/utils/SetupStyles.h
        src/model/MediaResource.h
        src/model/Song.cpp
        src/model/Song.h
        src/model/Podcast.cpp
        src/model/Podcast.h
        src/model/Playlist.cpp
        src/model/Playlist.h
        src/controller/StatsManager.cpp
        src/controller/StatsManager.h
        src/controller/State.cpp
        src/controller/State.h
        src/controller/AudioEngine.cpp
        src/controller/AudioEngine.h
        src/vendor/miniaudio.h
        src/view/MainView.cpp
        src/view/MainView.h
        src/view/player_bar/PlayerView.cpp
        src/view/player_bar/PlayerView.h
        src/utils/Visualizer.cpp
        src/utils/Visualizer.h
        src/view/library/LibraryView.cpp
        src/view/library/LibraryView.h
        src/view/visuals/VisualizerView.cpp
        src/view/visuals/VisualizerView.h
        ${IMGUI_SOURCES}
)

target_include_directories(kanava PRIVATE ${IMGUI_DIR} ${CMAKE_CURRENT_SOURCE_DIR}/src ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(kanava PRIVATE glfw OpenGL::GL)

find_package(Threads REQUIRED)
target_link_libraries(kanava PRIVATE Threads::Threads)
