#ifndef CIRCLE_H
#define CIRCLE_H

#include <vector>
#include <cmath>
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class Circle {
public:
    void createCircleMesh(int segments = 32) {
        std::vector<GLfloat> vertices;

        vertices.push_back(0.0f); // Center x
        vertices.push_back(0.0f); // Center y

        const float PI = 3.14159265359f;
        for (int i = 0; i <= segments; ++i) {
            float angle = 2.0f * PI * i / segments;
            vertices.push_back(std::cos(angle)); // x
            vertices.push_back(std::sin(angle)); // y
        }
        gCircleVertexCount = static_cast<GLsizei>(vertices.size() / 2);
        glGenVertexArrays(1, &gCircleVAO);
        glGenBuffers(1, &gCircleVBO);
        glBindVertexArray(gCircleVAO);
        glBindBuffer(GL_ARRAY_BUFFER, gCircleVBO);
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(GLfloat), vertices.data(), GL_STATIC_DRAW);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(GLfloat), (GLvoid*)0);
        glBindVertexArray(0);
    }   

public:
    GLuint gCircleVAO = 0, gCircleVBO = 0;
    GLsizei gCircleVertexCount = 0;

};

#endif // CIRCLE_H
