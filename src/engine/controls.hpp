// Source: https://github.com/opengl-tutorials/ogl
#pragma once
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

class Controls
{
public:
    explicit Controls(GLFWwindow* window);

    void computeMatricesFromInputs();
    glm::mat4 getViewMatrix() const { return ViewMatrix; }
    glm::mat4 getProjectionMatrix() const { return ProjectionMatrix; }
    glm::vec3 getWindForce() const { return windForce; }

private:
    GLFWwindow* window;

    glm::mat4 ViewMatrix;
    glm::mat4 ProjectionMatrix;

    // Initial horizontal angle
    float horizontalAngle = 0.3f;
    // Initial vertical angle
    float verticalAngle = 0.1f;
    float distance = 10.0f;
    // Initial Field of View
    float initialFoV = 45.0f;
    float speed = 1.5f; // radians / second

    double lastTime;

    glm::vec3 windForce = glm::vec3(0.0f);
    float windStrength = 5.0f;
};