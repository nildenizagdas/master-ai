
add_executable(Master_AI
        main.cpp
        Board.cpp
        MasterAI.cpp
        gui/Gui.cpp
        gui/GuiState.cpp
        gui/StateManager.cpp
        Benchmarks.cpp
        gameserver/Client.cpp
)
target_include_directories(Master_AI PRIVATE
        ${CMAKE_SOURCE_DIR}/include
        ${CMAKE_SOURCE_DIR}/cmake-build-debug/_deps/asio-src/asio/include
)


target_link_libraries(Master_AI
        PUBLIC
        ImGui-SFML::ImGui-SFML
        nlohmann_json::nlohmann_json
        ws2_32
)


include(Install.cmake)