
cmake_minimum_required(VERSION 3.20)

project(BlockFalls LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# GLFW
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.4
)

# GLM
FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG 1.0.1
)

FetchContent_MakeAvailable(glfw glm)

# GLAD 2 - download pre-generated source files
FetchContent_Declare(
    glad_files
    URL https://github.com/Dav1dde/glad/releases/download/v2.0.8/glad.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

FetchContent_MakeAvailable(glad_files)

# Find generated GLAD files
find_path(GLAD_INCLUDE_DIR
    glad/gl.h
    PATHS ${glad_files_SOURCE_DIR}/include
    NO_DEFAULT_PATH
)

find_file(GLAD_SOURCE
    gl.c
    PATHS ${glad_files_SOURCE_DIR}/src
    NO_DEFAULT_PATH
)

if(NOT GLAD_INCLUDE_DIR OR NOT GLAD_SOURCE)
    message(FATAL_ERROR "GLAD generated files were not found.")
endif()

add_library(glad STATIC ${GLAD_SOURCE})
target_include_directories(glad PUBLIC ${GLAD_INCLUDE_DIR})

# Game
add_executable(BlockFalls
    src/main.cpp
)

target_link_libraries(BlockFalls PRIVATE
    glfw
    glm::glm
    glad
)

if(WIN32)
    target_link_libraries(BlockFalls PRIVATE opengl32)
endif()
