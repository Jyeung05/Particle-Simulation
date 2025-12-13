#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <rendering/circle.h>
#include <simulation/particle.h>
#include <simulation/gravity.h>
#include <vector>
#include <random>
#include <string>
#include <cmath>

const char* vertexShaderSource = R"(
#version 330 core
layout (location = 0) in vec2 aPos;

uniform mat4 model;
uniform mat4 projection;

void main()
{
    gl_Position = projection * model * vec4(aPos, 0.0, 1.0);
}
)";

const char* fragmentShaderSource = R"(
#version 330 core
out vec4 FragColor;

uniform vec3 color;

void main()
{
    FragColor = vec4(color, 1.0);
}
)";

GLuint gShaderProgram = 0;
GLint gModelLoc = -1;
GLint gProjLoc  = -1;
GLint gColorLoc = -1;


void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
    if (gShaderProgram != 0 && gProjLoc != -1) {
        float aspect = static_cast<float>(width) / static_cast<float>(height);
        glm::mat4 projection = glm::ortho(
            -aspect, aspect,   // left, right
            -1.0f,  1.0f,      // bottom, top
            -1.0f,  1.0f       // near, far
        );

        glUseProgram(gShaderProgram);
        glUniformMatrix4fv(gProjLoc, 1, GL_FALSE, glm::value_ptr(projection));
    }
}

GLuint compileShader(GLenum type, const char* source) {
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        GLint logLen = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLen);
        std::string log(logLen, '\0');
        glGetShaderInfoLog(shader, logLen, nullptr, log.data());
        std::cerr << "Shader compilation error: " << log << std::endl;
    }
    return shader;
}

GLuint createShaderProgram() {
    GLuint vs = compileShader(GL_VERTEX_SHADER, vertexShaderSource);
    GLuint fs = compileShader(GL_FRAGMENT_SHADER, fragmentShaderSource);
    GLuint program = glCreateProgram();
    glAttachShader(program, vs);
    glAttachShader(program, fs);
    glLinkProgram(program);

    GLint success = 0;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        GLint logLen = 0;
        glGetProgramiv(program, GL_INFO_LOG_LENGTH, &logLen);
        std::string log(logLen, '\0');
        glGetProgramInfoLog(program, logLen, nullptr, log.data());
        std::cerr << "Program linking error: " << log << std::endl;
    }
    
    glDeleteShader(vs);
    glDeleteShader(fs);
    return program;
}

int main()
{   
    Circle circle;
    int particleCount = 100;
    GravitySimulator simulator;
    std::vector<Particle> particles;

    for (int i = 0; i < particleCount; ++i) {
        float x = static_cast<float>(rand()) / RAND_MAX * 2.0f - 1.0f;
        float y = static_cast<float>(rand()) / RAND_MAX * 2.0f - 1.0f;
        float vx = static_cast<float>(rand()) / RAND_MAX * 0.01f - 0.005f;
        float vy = static_cast<float>(rand()) / RAND_MAX * 0.01f - 0.005f;
        float mass = static_cast<float>(rand()) / RAND_MAX * 10.0f + 1.0f;
        Particle p(glm::vec2(x, y), glm::vec2(vx, vy), mass);
        particles.push_back(p);
    }
    
    // Initialize GLFW5
    if (!glfwInit())
    {
        std::cerr << "Failed to initialize GLFW\n";
        return -1;
    }

    // Request OpenGL 3.3 core
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Create window
    GLFWwindow* window = glfwCreateWindow(800, 600, "OpenGL Test", nullptr, nullptr);
    if (!window)
    {
        std::cerr << "Failed to create GLFW window\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    // Load OpenGL function pointers (GLAD)
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cerr << "Failed to initialize GLAD\n";
        glfwTerminate();
        return -1;
    }

    glViewport(0, 0, 800, 600);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    gShaderProgram = createShaderProgram();
    glUseProgram(gShaderProgram);
    glm::mat4 projection = glm::ortho(-1.0f, 1.0f, -1.0f, 1.0f, -1.0f, 1.0f);
    gProjLoc = glGetUniformLocation(gShaderProgram, "projection");
    gModelLoc = glGetUniformLocation(gShaderProgram, "model");
    gColorLoc = glGetUniformLocation(gShaderProgram, "color");

    glUniformMatrix4fv(gProjLoc, 1, GL_FALSE, glm::value_ptr(projection));
    circle.createCircleMesh(64);

    // Render loop
    while (!glfwWindowShouldClose(window))
    {
        // Close window on ESC
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, true);

        float dt = 0.016f * 0.25f;
        simulator.applyGravity(particles, dt);
        int fbWidth, fbHeight;
    glfwGetFramebufferSize(window, &fbWidth, &fbHeight);
    float aspect = static_cast<float>(fbWidth) / static_cast<float>(fbHeight);

    // World box: x in [-aspect, aspect], y in [-1, 1]
    float xLimit = aspect;
    float yLimit = 1.0f;

    for (auto& particle : particles) {
        glm::vec2 pos = particle.getPosition();
        glm::vec2 vel = particle.getVelocity();

        if (pos.x < -xLimit) {
            pos.x = -xLimit;
            vel.x = -vel.x;
        } else if (pos.x > xLimit) {
            pos.x = xLimit;
            vel.x = -vel.x;
        }

        if (pos.y < -yLimit) {
            pos.y = -yLimit;
            vel.y = -vel.y;
        } else if (pos.y > yLimit) {
            pos.y = yLimit;
            vel.y = -vel.y;
        }

        particle.setPosition(pos);
        particle.setVelocity(vel);
    }
        // Background color (black)
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(gShaderProgram);
        glBindVertexArray(circle.gCircleVAO);

        glUniform3f(gColorLoc, 1.0f, 1.0f, 1.0f); // White color for particles

        for (const auto& particle : particles) {
            glm::vec2 pos = particle.getPosition();
            float radius = 0.01f * std::cbrt(particle.getMass());
            glm::mat4 model = glm::mat4(1.0f);
            model = glm::translate(model, glm::vec3(pos, 0.0f));
            model = glm::scale(model, glm::vec3(radius, radius, 1.0f));
            glUniformMatrix4fv(gModelLoc, 1, GL_FALSE, glm::value_ptr(model));
            glDrawArrays(GL_TRIANGLE_FAN, 0, circle.gCircleVertexCount);
        }

        

        glfwSwapBuffers(window);
        glfwPollEvents();

    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
