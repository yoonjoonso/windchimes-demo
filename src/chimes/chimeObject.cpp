#define GLM_ENABLE_EXPERIMENTAL
#include "chimeObject.hpp"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/quaternion.hpp>

void ChimeObject::draw(const glm::mat4& viewProjection) const
{
    glm::vec3 direction = glm::normalize(position - bottomPosition);
    glm::mat4 model = glm::translate(glm::mat4(1.0f), bottomPosition)
        * glm::toMat4(glm::rotation(glm::vec3(0, 1, 0), direction))
        * glm::scale(glm::mat4(1.0f), glm::vec3(radius, length, radius));

    mesh.draw(viewProjection * model, model, color);
}
