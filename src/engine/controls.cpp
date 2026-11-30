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

    verticalAngle = clamp(verticalAngle, -0.35f, 0.8f);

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

    double mouseX, mouseY;
    glfwGetCursorPos(window, &mouseX, &mouseY);
    int width, height;
    glfwGetWindowSize(window, &width, &height);

    // Create a ray based on mouse position and blow wind based on how far that ray is from each object
    vec4 viewport(0, 0, width, height);
    vec3 nearPoint = unProject(vec3(mouseX, height - mouseY, 0.0f), ViewMatrix, ProjectionMatrix, viewport);
    vec3 farPoint  = unProject(vec3(mouseX, height - mouseY, 1.0f), ViewMatrix, ProjectionMatrix, viewport);

    wind.position = nearPoint;
    wind.direction = normalize(farPoint - nearPoint);
    wind.radius = 1.0f;

    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS)
    {
        wind.force = windStrength * wind.direction;
    }
    else
    {
        wind.force = vec3(0.0f);
    }

    // For the next frame, the "last time" will be "now"
    lastTime = currentTime;
}