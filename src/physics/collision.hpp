// Source: https://wickedengine.net/category/devblog/2020/04/26/capsule-collision-detection/index.html
#pragma once
#include <glm/glm.hpp>
#include "collidable.hpp"

glm::vec3 closestPointOnLineSegment(glm::vec3 a, glm::vec3 b, glm::vec3 point);
bool intersects(const Collidable& a, const Collidable& b, glm::vec3& normal, float& depth);