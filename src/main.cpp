//Following mostly guide from https://www.opengl-tutorial.org

#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "shader.hpp"
#include "shapes.hpp"
#include "mesh.hpp"

using namespace std;
using namespace glm;


int main()
{
    if(!glfwInit())
    {
        cerr << "Failed to initialize GLFW\n";
        return -1;
    }

    glfwWindowHint(GLFW_SAMPLES, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(1280, 720, "Wind Chimes", nullptr, nullptr);
    if(!window)
    {
        cerr << "Failed to create GLFW window\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
    {
        cerr << "Failed to initialize GLAD\n";
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);  


    GLuint programID = LoadShaders(SHADER_DIR "SimpleVertexShader.vertexshader",
                                   SHADER_DIR "SimpleFragmentShader.fragmentshader");

    GLuint MatrixID = glGetUniformLocation(programID, "MVP");
    GLuint ColorID = glGetUniformLocation(programID, "objectColor");

    mat4 Projection = perspective(radians(45.0f), 16.0f / 9.0f, 0.1f, 100.0f);
    mat4 View       = lookAt(vec3(0, 4, 10),
                             vec3(0, 0, 0),
                             vec3(0, 1, 0));

    Mesh triangle(triangleVertices, sizeof(triangleVertices), glm::vec3(1.0f, 0.0f, 0.0f));
    Mesh plane(planeVertices, sizeof(planeVertices), glm::vec3(0.3f, 0.7f, 0.2f));
    Mesh cube(cubeVertices, sizeof(cubeVertices), glm::vec3(0.2f, 0.2f, 0.8f));


    while (!glfwWindowShouldClose(window))
    {
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        {
            glfwSetWindowShouldClose(window, GLFW_TRUE);
        }

        glClearColor(0.5f, 0.8f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glUseProgram(programID);
        glEnableVertexAttribArray(0);

        triangle.draw(Projection * View * translate(mat4(1.0f), vec3(-3, 0, 0)), MatrixID, ColorID);
        plane.draw(Projection * View * mat4(1.0f), MatrixID, ColorID);
        cube.draw(Projection * View * translate(mat4(1.0f), vec3(3, 0, 0)), MatrixID, ColorID);

        glDisableVertexAttribArray(0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteProgram(programID);
    glfwTerminate();
    return 0;
}