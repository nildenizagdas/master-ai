
add_executable(Master_AI
        main.cpp
        board/Board.cpp
        ai/MasterAI.cpp
        gui/Gui.cpp
        benchmarks/Benchmarks.cpp
        gameserver/Client.cpp
        gui/guiStates/BenchmarkState.cpp
        gui/guiStates/PvAIState.cpp
        gui/guiStates/MainMenuState.cpp
        gui/guiStates/PvPState.cpp
        gui/guiStates/AIvAIState.cpp
        gui/guiStates/ClientState.cpp
        ../include/gui/ClientState.hpp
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