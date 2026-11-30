#pragma once
#include <glm/glm.hpp>

struct Wind
{
    glm::vec3 force;
    glm::vec3 position;
    glm::vec3 direction;
    float radius;
};