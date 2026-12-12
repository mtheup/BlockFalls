
cmake_minimum_required(VERSION 3.20)

project(MiniBrickHill LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

# GLFW
FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.4
)
FetchContent_MakeAvailable(glfw)

# GLM
FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG 1.0.1
)
FetchContent_MakeAvailable(glm)

# GLAD 2
FetchContent_Declare(
    glad
    GIT_REPOSITORY https://github.com/Dav1dde/glad.git
    GIT_TAG v2.0.8
)

FetchContent_MakeAvailable(glad)

if(NOT TARGET glad_gl_core_33)
    add_subdirectory(
        ${glad_SOURCE_DIR}/cmake
        ${glad_BINARY_DIR}
    )

    glad_add_library(
        glad_gl_core_33
        REPRODUCIBLE
        API gl:core=3.3
    )
endif()

# Executavel
add_executable(
    MiniBrickHill
    src/main.cpp
)

target_link_libraries(
    MiniBrickHill
    PRIVATE
    glfw
    glm::glm
    glad_gl_core_33
    opengl32
)
