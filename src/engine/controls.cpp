// Source: https://github.com/opengl-tutorials/ogl
#include "controls.hpp"
#include <glm/gtc/matrix_transform.hpp>

using namespace glm;

Controls::Controls(GLFWwindow* window) : window(window), lastTime(glfwGetTime())
{
}

void Controls::computeMatricesFromInputs()
{
    // Compute time difference between current and last frame
    double currentTime = glfwGetTime();
    float deltaTime = float(currentTime - lastTime);

    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, GLFW_TRUE);

    // Turn left
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
    {
        horizontalAngle -= deltaTime * speed;
    }
    // Turn right
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
    {
        horizontalAngle += deltaTime * speed;
    }
    // Turn up
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
    {
        verticalAngle += deltaTime * speed;
    }
    // Turn down
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
    {
        verticalAngle -= deltaTime * speed;
    }
    
    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS)
    {
        windForce = -windStrength * vec3(sin(horizontalAngle), 0, cos(horizontalAngle));
    }
    else
    {
        windForce = vec3(0.0f);
    }

    verticalAngle = clamp(verticalAngle, -1.5f, 1.5f);

    vec3 position(
        distance * cos(verticalAngle) * sin(horizontalAngle),
        distance * sin(verticalAngle),
        distance * cos(verticalAngle) * cos(horizontalAngle)
    );

    float FoV = initialFoV;

    // Projection matrix : 45° Field of View, 16:9 ratio, display range : 0.1 unit <-> 100 units
    ProjectionMatrix = perspective(radians(FoV), 16.0f / 9.0f, 0.1f, 100.0f);
    // Camera matrix
    ViewMatrix = lookAt(
        position,       // Camera is here
        vec3(0, 0, 0),  // and looks at the center
        vec3(0, 1, 0)   // Head is up
    );

    // For the next frame, the "last time" will be "now"
    lastTime = currentTime;
}