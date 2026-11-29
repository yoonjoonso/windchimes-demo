#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>

class Mesh
{
public:
    Mesh(const GLfloat* data, GLsizeiptr size, glm::vec3 color);
    ~Mesh();

    void draw(const glm::mat4& mvp, GLuint matrixID, GLuint colorID) const;

private:
    GLuint vao;
    GLuint buffer;
    GLsizei vertexCount;
    glm::vec3 color;
};