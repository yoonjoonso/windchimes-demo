#include "holder.hpp"
#include <glm/gtc/matrix_transform.hpp>

void Holder::draw(const glm::mat4& viewProjection) const
{
    ChimeObject::draw(viewProjection);

    glm::mat4 top = glm::translate(glm::mat4(1.0f), position)
                  * glm::scale(glm::mat4(1.0f), glm::vec3(radius, 1.0f, radius));
    diskMesh.draw(viewProjection * top, top, color);

    glm::mat4 bottom = glm::translate(glm::mat4(1.0f), position - glm::vec3(0, length, 0))
                     * glm::rotate(glm::mat4(1.0f), glm::radians(180.0f), glm::vec3(1, 0, 0))
                     * glm::scale(glm::mat4(1.0f), glm::vec3(radius, 1.0f, radius));
    diskMesh.draw(viewProjection * bottom, bottom, color);
}