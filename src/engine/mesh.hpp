#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>

class Mesh
{
public:
    Mesh(const GLfloat* data, GLsizeiptr size);
    ~Mesh();

    void draw(const glm::mat4& mvp, glm::vec3 color, GLuint matrixID, GLuint colorID) const;

private:
    GLuint vao = 0;
    GLuint buffer = 0;
    GLsizei vertexCount = 0;
};