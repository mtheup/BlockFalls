#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>
#include <algorithm>

static const char* vertexShaderSource = R"(
#version 330 core
layout (location = 0) in vec3 aPos;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    gl_Position = projection * view * model * vec4(aPos, 1.0);
}
)";

static const char* fragmentShaderSource = R"(
#version 330 core
out vec4 FragColor;
uniform vec3 objectColor;

void main()
{
    FragColor = vec4(objectColor, 1.0);
}
)";

static const float cubeVertices[] = {
    // Back
    -0.5f,-0.5f,-0.5f,  0.5f,-0.5f,-0.5f,  0.5f, 0.5f,-0.5f,
     0.5f, 0.5f,-0.5f, -0.5f, 0.5f,-0.5f, -0.5f,-0.5f,-0.5f,
    // Front
    -0.5f,-0.5f, 0.5f,  0.5f,-0.5f, 0.5f,  0.5f, 0.5f, 0.5f,
     0.5f, 0.5f, 0.5f, -0.5f, 0.5f, 0.5f, -0.5f,-0.5f, 0.5f,
    // Left
    -0.5f, 0.5f, 0.5f, -0.5f, 0.5f,-0.5f,
    -0.5f,-0.5f,-0.5f, -0.5f,-0.5f, 0.5f,
    // Right
     0.5f, 0.5f, 0.5f,  0.5f, 0.5f,-0.5f,
     0.5f,-0.5f,-0.5f,  0.5f,-0.5f, 0.5f,
    // Bottom
    -0.5f,-0.5f,-0.5f,  0.5f,-0.5f,-0.5f,
     0.5f,-0.5f, 0.5f, -0.5f,-0.5f, 0.5f,
    // Top
    -0.5f, 0.5f,-0.5f,  0.5f, 0.5f,-0.5f,
     0.5f, 0.5f, 0.5f, -0.5f, 0.5f, 0.5f
};

unsigned int compileShader(unsigned int type, const char* source)
{
    unsigned int shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    int success = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char log[1024] = {};
        glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
        std::cerr << "Falha ao compilar shader:\n" << log << '\n';
    }
    return shader;
}

unsigned int createShaderProgram()
{
    unsigned int vertex = compileShader(GL_VERTEX_SHADER, vertexShaderSource);
    unsigned int fragment = compileShader(GL_FRAGMENT_SHADER, fragmentShaderSource);

    unsigned int program = glCreateProgram();
    glAttachShader(program, vertex);
    glAttachShader(program, fragment);
    glLinkProgram(program);

    int success = 0;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        char log[1024] = {};
        glGetProgramInfoLog(program, sizeof(log), nullptr, log);
        std::cerr << "Falha ao vincular shaders:\n" << log << '\n';
    }

    glDeleteShader(vertex);
    glDeleteShader(fragment);
    return program;
}

int main()
{
    if (!glfwInit()) {
        std::cerr << "Nao foi possivel iniciar o GLFW.\n";
        return 1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    GLFWwindow* window = glfwCreateWindow(1280, 720, "Mini Brick Hill", nullptr, nullptr);
    if (!window) {
        std::cerr << "Nao foi possivel criar a janela OpenGL.\n";
        glfwTerminate();
        return 1;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    if (!gladLoadGL(reinterpret_cast<GLADloadfunc>(glfwGetProcAddress))) {
        std::cerr << "Nao foi possivel carregar as funcoes OpenGL.\n";
        glfwDestroyWindow(window);
        glfwTerminate();
        return 1;
    }

    glEnable(GL_DEPTH_TEST);

    unsigned int vao = 0, vbo = 0;
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(cubeVertices), cubeVertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
    glEnableVertexAttribArray(0);

    const unsigned int shader = createShaderProgram();
    const int modelLoc = glGetUniformLocation(shader, "model");
    const int viewLoc = glGetUniformLocation(shader, "view");
    const int projectionLoc = glGetUniformLocation(shader, "projection");
    const int colorLoc = glGetUniformLocation(shader, "objectColor");

    glm::vec3 player(0.0f, 0.0f, 0.0f);
    float verticalVelocity = 0.0f;
    bool spaceWasDown = false;
    float lastFrame = 0.0f;

    auto drawCube = [&](const glm::vec3& position,
                        const glm::vec3& scale,
                        const glm::vec3& color) {
        glm::mat4 model(1.0f);
        model = glm::translate(model, position);
        model = glm::scale(model, scale);
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
        glUniform3fv(colorLoc, 1, glm::value_ptr(color));
        glDrawArrays(GL_TRIANGLES, 0, 36);
    };

    while (!glfwWindowShouldClose(window)) {
        const float currentFrame = static_cast<float>(glfwGetTime());
        const float deltaTime = std::min(currentFrame - lastFrame, 0.05f);
        lastFrame = currentFrame;

        glfwPollEvents();
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, true);

        const float speed = 5.0f * deltaTime;
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) player.z -= speed;
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) player.z += speed;
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) player.x -= speed;
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) player.x += speed;

        const bool spaceDown = glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS;
        if (spaceDown && !spaceWasDown && player.y <= 0.001f)
            verticalVelocity = 7.0f;
        spaceWasDown = spaceDown;

        verticalVelocity -= 18.0f * deltaTime;
        player.y += verticalVelocity * deltaTime;
        if (player.y < 0.0f) {
            player.y = 0.0f;
            verticalVelocity = 0.0f;
        }

        int width = 0, height = 0;
        glfwGetFramebufferSize(window, &width, &height);
        if (height == 0) height = 1;
        glViewport(0, 0, width, height);

        glClearColor(0.45f, 0.70f, 0.95f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        const glm::vec3 cameraPosition = player + glm::vec3(0.0f, 4.0f, 7.0f);
        const glm::mat4 view = glm::lookAt(
            cameraPosition,
            player + glm::vec3(0.0f, 1.0f, 0.0f),
            glm::vec3(0.0f, 1.0f, 0.0f)
        );
        const glm::mat4 projection = glm::perspective(
            glm::radians(60.0f),
            static_cast<float>(width) / static_cast<float>(height),
            0.1f, 200.0f
        );

        glUseProgram(shader);
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));
        glBindVertexArray(vao);

        // Chao
        drawCube({0.0f, -0.6f, 0.0f}, {30.0f, 1.0f, 30.0f}, {0.25f, 0.65f, 0.25f});

        // Personagem blocado
        drawCube(player + glm::vec3(0.0f, 1.0f, 0.0f),
                 {0.8f, 0.9f, 0.4f}, {0.1f, 0.3f, 0.9f}); // corpo
        drawCube(player + glm::vec3(0.0f, 1.8f, 0.0f),
                 {0.65f, 0.65f, 0.65f}, {1.0f, 0.75f, 0.4f}); // cabeca
        drawCube(player + glm::vec3(-0.55f, 1.0f, 0.0f),
                 {0.3f, 0.9f, 0.35f}, {1.0f, 0.75f, 0.4f}); // braco esquerdo
        drawCube(player + glm::vec3(0.55f, 1.0f, 0.0f),
                 {0.3f, 0.9f, 0.35f}, {1.0f, 0.75f, 0.4f}); // braco direito
        drawCube(player + glm::vec3(-0.22f, 0.25f, 0.0f),
                 {0.35f, 0.5f, 0.4f}, {0.15f, 0.15f, 0.2f}); // perna esquerda
        drawCube(player + glm::vec3(0.22f, 0.25f, 0.0f),
                 {0.35f, 0.5f, 0.4f}, {0.15f, 0.15f, 0.2f}); // perna direita

        // Alguns blocos decorativos
        drawCube({3.0f, 0.0f, -3.0f}, {2.0f, 2.0f, 2.0f}, {0.9f, 0.25f, 0.2f});
        drawCube({-4.0f, 0.0f, -2.0f}, {2.0f, 2.0f, 2.0f}, {0.95f, 0.75f, 0.15f});

        glfwSwapBuffers(window);
    }

    glDeleteProgram(shader);
    glDeleteBuffers(1, &vbo);
    glDeleteVertexArrays(1, &vao);
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
