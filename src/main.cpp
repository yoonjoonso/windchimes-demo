//Following mostly guide from https://www.opengl-tutorial.org

#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "shader.hpp"
#include "shapes.hpp"
#include "mesh.hpp"
#include "window.hpp"
#include "controls.hpp"

using namespace std;
using namespace glm;


int main()
{
    try
    {
        Window window(1280, 720, "Wind Chimes Demo");
        Controls controls(window.get());

        GLuint programID = LoadShaders(SHADER_DIR "SimpleVertexShader.vertexshader",
                                    SHADER_DIR "SimpleFragmentShader.fragmentshader");

        GLuint MatrixID = glGetUniformLocation(programID, "MVP");
        GLuint ColorID = glGetUniformLocation(programID, "objectColor");

        Mesh triangle(triangleVertices, sizeof(triangleVertices), glm::vec3(1.0f, 0.0f, 0.0f));
        Mesh plane(planeVertices, sizeof(planeVertices), glm::vec3(0.2f, 0.6f, 0.1f));
        Mesh cube(cubeVertices, sizeof(cubeVertices), glm::vec3(0.2f, 0.2f, 0.8f));


        while (window.isOpen())
        {
            controls.computeMatricesFromInputs();
            mat4 Projection = controls.getProjectionMatrix();
            mat4 View       = controls.getViewMatrix();

            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            glUseProgram(programID);

            triangle.draw(Projection * View * translate(mat4(1.0f), vec3(-3, 0, 0)), MatrixID, ColorID);
            plane.draw(Projection * View * translate(mat4(1.0f), vec3(0, -1, 0)) * scale(mat4(1.0f), vec3(10, 10, 10)), MatrixID, ColorID);
            cube.draw(Projection * View * translate(mat4(1.0f), vec3(3, 0.1f, 0)), MatrixID, ColorID);

            window.swap();
        }

        glDeleteProgram(programID);
    }
    catch (const std::exception& e)
    {
        cerr << "Error: " << e.what() << '\n';
        return -1;
    }
    return 0;
}