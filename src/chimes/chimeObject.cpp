#include "chimeObject.hpp"
#include <glm/gtc/matrix_transform.hpp>

void ChimeObject::draw(const glm::mat4& viewProjection, GLuint matrixID, GLuint colorID) const
{
    glm::vec3 bottom = position - glm::vec3(0, length, 0);
    glm::mat4 model = glm::translate(glm::mat4(1.0f), bottom)
                    * glm::scale(glm::mat4(1.0f), glm::vec3(radius, length, radius));

    mesh.draw(viewProjection * model, color, matrixID, colorID);
}
