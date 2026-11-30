#include "rod.hpp"

void Rod::hangStep(glm::vec3 windForce)
{
    body.step(windForce);
    bottomPosition = body.getPosition(1);
}