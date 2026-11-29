#include "mesh.hpp"

Mesh::Mesh(const GLfloat* data, GLsizeiptr size, glm::vec3 color) : color(color)
{
    //Each vertices made of 3 floats
    vertexCount = static_cast<GLsizei>(size / (3 * sizeof(GLfloat)));

    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    glGenBuffers(1, &buffer);
    glBindBuffer(GL_ARRAY_BUFFER, buffer);
    glBufferData(GL_ARRAY_BUFFER, size, data, GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);
}

Mesh::~Mesh()
{
    glDeleteBuffers(1, &buffer);
    glDeleteVertexArrays(1, &vao);
}

void Mesh::draw(const glm::mat4& mvp, GLuint matrixID, GLuint colorID) const
{
    glUniformMatrix4fv(matrixID, 1, GL_FALSE, &mvp[0][0]);
    glUniform3f(colorID, color.r, color.g, color.b);
    glBindVertexArray(vao);
    glDrawArrays(GL_TRIANGLES, 0, vertexCount);
}