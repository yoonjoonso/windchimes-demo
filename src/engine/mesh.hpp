#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>

struct ShaderIDs
{
    GLuint matrix;
    GLuint model;
    GLuint color;
};

class Mesh
{
public:
    Mesh(const GLfloat* vertices, const GLfloat* normals, GLsizeiptr size, const ShaderIDs& ids);
    ~Mesh();

    void draw(const glm::mat4& mvp, const glm::mat4& model, const glm::vec3& color) const;

private:
    ShaderIDs shaderIDs;
    GLuint vao = 0;
    GLuint vertexBuffer = 0;
    GLuint normalBuffer = 0;
    GLsizei vertexCount = 0;
};