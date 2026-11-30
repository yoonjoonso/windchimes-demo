#pragma once
#include <glm/glm.hpp>
#include "engine/mesh.hpp"
#include "chimePart.hpp"

class Wire : public ChimePart
{
public:
    Wire(const Mesh& mesh, glm::vec3 color, glm::vec3 position, float length, float radius)
        : ChimePart(mesh, color, position, length, radius) {}
};