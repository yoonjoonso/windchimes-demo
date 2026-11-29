#pragma once
#include <glm/glm.hpp>
#include "engine/mesh.hpp"
#include "chimeObject.hpp"

class Holder : public ChimeObject
{
public:
    Holder(const Mesh& mesh, const Mesh& diskMesh, glm::vec3 color, glm::vec3 position, float length, float radius)
        : ChimeObject(mesh, color, position, length, radius), diskMesh(diskMesh) {}

    void draw(const glm::mat4& viewProjection, GLuint matrixID, GLuint colorID) const override;

private:
    const Mesh& diskMesh;
};