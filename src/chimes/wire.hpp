#pragma once
#include <glm/glm.hpp>
#include "engine/mesh.hpp"
#include "chimeObject.hpp"

class Wire : public ChimeObject
{
public:
    Wire(const Mesh& mesh, glm::vec3 color, glm::vec3 position, float length, float radius)
        : ChimeObject(mesh, color, position, length, radius) {}
};