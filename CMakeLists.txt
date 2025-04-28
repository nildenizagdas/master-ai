cmake_minimum_required(VERSION 3.28)
project(Master_AI)

set(CMAKE_CXX_STANDARD 17)
include_directories(${CMAKE_SOURCE_DIR}/include)

add_executable(Master_AI
        src/main.cpp
        src/Board.cpp


)
