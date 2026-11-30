#pragma once
#include <glm/glm.hpp>
#include "engine/mesh.hpp"

// Base part, a 5 edged 'cylinder', usable for all parts of chime
class ChimePart
{
public:
    ChimePart(const Mesh& mesh, glm::vec3 color, glm::vec3 position, float length, float radius)
        : mesh(mesh), color(color), position(position), length(length), radius(radius), 
        bottomPosition(position - glm::vec3(0, length, 0)) {}
    virtual ~ChimePart() = default;

    virtual void draw(const glm::mat4& viewProjection) const;
    void setEnds(glm::vec3 top, glm::vec3 bottom) { position = top; bottomPosition = bottom; }

protected:
    const Mesh& mesh;
    glm::vec3 color;
    glm::vec3 position;
    float length;
    float radius;
    glm::vec3 bottomPosition;
};