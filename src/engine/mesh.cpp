#include "mesh.hpp"

Mesh::Mesh(const GLfloat* vertices, const GLfloat* normals, GLsizeiptr size, const ShaderIDs& ids) : shaderIDs(ids)
{
    //Each vertices made of 3 floats
    vertexCount = static_cast<GLsizei>(size / (3 * sizeof(GLfloat)));

    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);
    
    glGenBuffers(1, &vertexBuffer);
    glBindBuffer(GL_ARRAY_BUFFER, vertexBuffer);
    glBufferData(GL_ARRAY_BUFFER, size, vertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);

    glGenBuffers(1, &normalBuffer);
    glBindBuffer(GL_ARRAY_BUFFER, normalBuffer);
    glBufferData(GL_ARRAY_BUFFER, size, normals, GL_STATIC_DRAW);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);
}

Mesh::~Mesh()
{
    glDeleteBuffers(1, &vertexBuffer);
    glDeleteBuffers(1, &normalBuffer);
    glDeleteVertexArrays(1, &vao);
}

void Mesh::draw(const glm::mat4& mvp, const glm::mat4& model, const glm::vec3& color) const
{
    glUniformMatrix4fv(shaderIDs.matrix, 1, GL_FALSE, &mvp[0][0]);
    glUniformMatrix4fv(shaderIDs.model, 1, GL_FALSE, &model[0][0]);
    glUniform3f(shaderIDs.color, color.r, color.g, color.b);
    glBindVertexArray(vao);
    glDrawArrays(GL_TRIANGLES, 0, vertexCount);
}