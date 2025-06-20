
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
        ${CMAKE_SOURCE_DIR}/cmake-build-debug/_deps/implot-src
)

target_sources(Master_AI PRIVATE
    ${CMAKE_SOURCE_DIR}/cmake-build-debug/_deps/implot-src/implot.cpp
    ${CMAKE_SOURCE_DIR}/cmake-build-debug/_deps/implot-src/implot_items.cpp
    ${CMAKE_SOURCE_DIR}/cmake-build-debug/_deps/implot-src/implot_demo.cpp
)

target_link_libraries(Master_AI
        PRIVATE
        ImGui-SFML::ImGui-SFML
        nlohmann_json::nlohmann_json
        )
if(WIN32)
    target_link_libraries(Master_AI PRIVATE ws2_32)
endif()

include(Install.cmake)