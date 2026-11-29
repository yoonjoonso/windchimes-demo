#pragma once
#include <glm/glm.hpp>
#include "engine/mesh.hpp"

class ChimeObject
{
public:
    ChimeObject(const Mesh& mesh, glm::vec3 color, glm::vec3 position, float length, float radius)
        : mesh(mesh), color(color), position(position), length(length), radius(radius) {}
    virtual ~ChimeObject() = default;

    virtual void draw(const glm::mat4& viewProjection, GLuint matrixID, GLuint colorID) const;

protected:
    const Mesh& mesh;
    glm::vec3 color;
    glm::vec3 position;
    float length;
    float radius;
};