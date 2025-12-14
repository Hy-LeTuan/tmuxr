cmake_minimum_required(VERSION 3.28)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(tmuxr VERSION 1.0)

set(TMUXR_SOURCES
    src/main.cpp;
    src/tmux_control.cpp
)

add_executable(${PROJECT_NAME} ${TMUXR_SOURCES})

# include TermOx
add_subdirectory(external/TermOx)
target_link_libraries(${PROJECT_NAME} PRIVATE TermOx)
target_include_directories(${PROJECT_NAME} PRIVATE TermOx)

target_include_directories(${PROJECT_NAME} PRIVATE include)
