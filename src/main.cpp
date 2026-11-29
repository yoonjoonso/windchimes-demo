//Following mostly guide from https://www.opengl-tutorial.org

#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "engine/shader.hpp"
#include "engine/shapes.hpp"
#include "engine/mesh.hpp"
#include "engine/window.hpp"
#include "engine/controls.hpp"
#include "chimes/rod.hpp"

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

        Mesh plane(planeVertices, sizeof(planeVertices));
        Mesh tube(tubeVertices, sizeof(tubeVertices));
        Rod rod(tube, vec3(0.5f, 0.5f, 0.5f), vec3(0, 2, 0), 3.0f, 1.0f);


        while (window.isOpen())
        {
            controls.computeMatricesFromInputs();
            mat4 Projection = controls.getProjectionMatrix();
            mat4 View       = controls.getViewMatrix();

            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            glUseProgram(programID);

            plane.draw(Projection * View * 
                translate(mat4(1.0f), vec3(0, -2, 0)) * scale(mat4(1.0f), vec3(10.0f)),
                vec3(0.2f, 0.6f, 0.1f), MatrixID, ColorID);
            rod.draw(Projection * View, MatrixID, ColorID);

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