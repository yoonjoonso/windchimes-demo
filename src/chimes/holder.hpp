#pragma once
#include <glm/glm.hpp>
#include "chimePart.hpp"
#include "engine/mesh.hpp"
#include "physics/collidable.hpp"

class Holder : public ChimePart, public Collidable
{
public:
    Holder(const Mesh& mesh, const Mesh& diskMesh, glm::vec3 color, glm::vec3 position, float length, float radius)
        : ChimePart(mesh, color, position, length, radius), diskMesh(diskMesh) {}

    void draw(const glm::mat4& viewProjection) const override;
    glm::vec3 getPosition() const override { return position; }
    float getRadius() const override { return radius; }

private:
    const Mesh& diskMesh;
};