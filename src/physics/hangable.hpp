#pragma once
#include <glm/glm.hpp>

class Hangable
{
public:
    virtual ~Hangable() = default;
    virtual void hangStep(glm::vec3 windForce) = 0;
};