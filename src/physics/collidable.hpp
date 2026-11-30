#pragma once
#include <glm/glm.hpp>

class Collidable
{
public:
    virtual ~Collidable() = default;
    virtual glm::vec3 getPosition() const = 0;
    virtual float getRadius() const = 0;
};