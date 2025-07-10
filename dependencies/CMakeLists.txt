

# loads SFML from github
include(FetchContent)
FetchContent_Declare(SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.0.1
        GIT_SHALLOW ON
        EXCLUDE_FROM_ALL
        SYSTEM)

set(SFML_STATIC_LIBRARIES TRUE)         # Erzwingt statisches Linken auch für imgui-sfml
FetchContent_MakeAvailable(SFML)
set(SFML_DIR ${SFML_BINARY_DIR})


# loads ImGui from github
set(IMGUI_VERSION 1.91.9)
FetchContent_Declare(
        imgui
        URL "https://github.com/ocornut/imgui/archive/v${IMGUI_VERSION}.zip"
)
FetchContent_MakeAvailable(imgui)



# loads ImGui-SFML backend from github
FetchContent_Declare(
        imgui-sfml
        GIT_REPOSITORY https://github.com/SFML/imgui-sfml.git
        GIT_COMMIT 5e8f8fb857c8f3cff1096bf3e4402c64e3bcf6af
)

set(IMGUI_DIR ${imgui_SOURCE_DIR})
set(IMGUI_SFML_FIND_SFML OFF CACHE BOOL "" FORCE)
option(IMGUI_SFML_IMGUI_DEMO "Build imgui_demo.cpp" ON)
FetchContent_MakeAvailable(imgui-sfml)

FetchContent_Declare(
        implot
        GIT_REPOSITORY https://github.com/epezent/implot.git
        GIT_TAG v0.16
        GIT_SHALLOW ON
)
FetchContent_MakeAvailable(implot)

# loads nlohmann/json from github
FetchContent_Declare(json URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz)
FetchContent_MakeAvailable(json)

# loads boost/asio from github ---> for gamesever client
FetchContent_Declare(
        asio
        GIT_REPOSITORY https://github.com/chriskohlhoff/asio.git
        GIT_TAG asio-1-30-2
        GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(asio)


# Generate font_data.h from font.ttf
#set(FONT_FILE "${CMAKE_SOURCE_DIR}/resources/fonts/default.ttf")
#set(FONT_HEADER "${CMAKE_SOURCE_DIR}/include/font_data.h")
#set(XXD_PATH "C:/Program Files/Vim/vim91/xxd.exe")
#add_custom_command(
#        OUTPUT ${FONT_HEADER}
#        COMMAND xxd -i -n default_ttf ${FONT_FILE} > ${FONT_HEADER}
#        DEPENDS ${FONT_FILE}
#        COMMENT "Generating font_data.h"
#)
#add_custom_target(generate_font_data DEPENDS ${FONT_HEADER})

