
add_executable(Master_AI
        main.cpp
        Board.cpp
        MasterAI.cpp
        gui/Gui.cpp
        gui/GuiState.cpp
        gui/StateManager.cpp
        Benchmarks.cpp
)
target_include_directories(Master_AI PRIVATE ${CMAKE_SOURCE_DIR}/include)


target_link_libraries(Master_AI
        PUBLIC
        ImGui-SFML::ImGui-SFML
)


include(Install.cmake)