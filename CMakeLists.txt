
cmake_minimum_required(VERSION 3.20)

project(BlockFalls LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

# Python: localizar antes de configurar o GLAD
find_package(Python3 REQUIRED COMPONENTS Interpreter)

# Verificar se o Jinja2 está instalado
execute_process(
    COMMAND "${Python3_EXECUTABLE}" -c "import jinja2"
    RESULT_VARIABLE JINJA_RESULT
)

if(NOT JINJA_RESULT EQUAL 0)
    message(FATAL_ERROR
        "Jinja2 nao encontrado. Instale com: python -m pip install jinja2"
    )
endif()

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

# GLAD
FetchContent_Declare(
    glad
    GIT_REPOSITORY https://github.com/Dav1dde/glad.git
    GIT_TAG v2.0.8
)

FetchContent_MakeAvailable(glfw glm glad)

# Configuração do GLAD
add_subdirectory(
    "${glad_SOURCE_DIR}/cmake"
    "${glad_BINARY_DIR}/cmake"
)

glad_add_library(
    glad_gl_core_33
    STATIC
    REPRODUCIBLE
    API gl:core=3.3
)

# Executável do jogo
add_executable(BlockFalls
    src/main.cpp
)

# Bibliotecas
target_link_libraries(BlockFalls PRIVATE
    glfw
    glm::glm
    glad_gl_core_33
)

# OpenGL do Windows
if(WIN32)
    target_link_libraries(BlockFalls PRIVATE opengl32)
endif()

# Incluir runtime do GCC e C++ no executável
if(MINGW)
    target_link_options(BlockFalls PRIVATE
        -static-libgcc
        -static-libstdc++
    )
endif()
