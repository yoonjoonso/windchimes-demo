#pragma once
#include <glm/glm.hpp>
#include "engine/mesh.hpp"
#include "chimeObject.hpp"
#include "physics/hangingBody.hpp"
#include "physics/hangable.hpp"
#include "physics/collidable.hpp"

class Rod : public ChimeObject, public Hangable, public Collidable
{
public:
    Rod(const Mesh& mesh, glm::vec3 color, glm::vec3 position, float length, float radius)
         : ChimeObject(mesh, color, position, length, radius), body(position, bottomPosition, 2) {}
    void hangStep(glm::vec3 windForce) override;
    glm::vec3 getPosition() const override { return position; }
    float getRadius() const override { return radius; }

private:
    HangingBody body;
};