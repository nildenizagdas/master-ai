cmake_minimum_required(VERSION 3.28)
project(Master_AI)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(Master_AI
        src/main.cpp
        src/Board.cpp
        src/MasterAI.cpp
)

target_include_directories(Master_AI PRIVATE ${CMAKE_SOURCE_DIR}/include)

# GoogleTest stuff

include(FetchContent)
FetchContent_Declare(
        googletest
        # Specify the commit you depend on and update it regularly.
        URL https://github.com/google/googletest/archive/5376968f6948923e2411081fd9372e71a59d8e77.zip
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Now simply link against gtest or gtest_main as needed. Eg
add_executable(TestMaster_AI
        tests/TestBoard.cpp
        src/Board.cpp
        tests/TestMasterAI.cpp
        src/MasterAI.cpp
)

target_link_libraries(TestMaster_AI PRIVATE gtest gtest_main)
target_include_directories(TestMaster_AI PRIVATE ${CMAKE_SOURCE_DIR}/include)

enable_testing()
add_test(NAME BoardTests COMMAND TestMaster_AI)