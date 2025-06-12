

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


