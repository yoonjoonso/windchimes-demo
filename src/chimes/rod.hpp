#pragma once
#include <glm/glm.hpp>
#include "engine/mesh.hpp"
#include "chimePart.hpp"
#include "physics/collidable.hpp"

class Rod : public ChimePart, public Collidable
{
public:
    Rod(const Mesh& mesh, glm::vec3 color, glm::vec3 position, float length, float radius)
         : ChimePart(mesh, color, position, length, radius) {}
    glm::vec3 getPosition() const override { return position; }
    float getRadius() const override { return radius; }

private:
};