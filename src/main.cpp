//Following mostly guide from https://www.opengl-tutorial.org

#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "shader.hpp"
#include "shapes.hpp"

using namespace std;
using namespace glm;

GLuint makeBuffer(const GLfloat* data, GLsizeiptr size)
{
    GLuint buffer;
    glGenBuffers(1, &buffer);
    glBindBuffer(GL_ARRAY_BUFFER, buffer);
    glBufferData(GL_ARRAY_BUFFER, size, data, GL_STATIC_DRAW);
    return buffer;
}

void drawShape(GLuint buffer, int vertexCount, const mat4& mvp, GLuint matrixID)
{
    glUniformMatrix4fv(matrixID, 1, GL_FALSE, &mvp[0][0]);
    glBindBuffer(GL_ARRAY_BUFFER, buffer);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);
    glDrawArrays(GL_TRIANGLES, 0, vertexCount);
}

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

    GLuint VertexArrayID;
    glGenVertexArrays(1, &VertexArrayID);
    glBindVertexArray(VertexArrayID);

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);  

    GLuint triangleBuffer = makeBuffer(triangleVertices, sizeof(triangleVertices));
    GLuint planeBuffer    = makeBuffer(planeVertices,    sizeof(planeVertices));
    GLuint cubeBuffer     = makeBuffer(cubeVertices,     sizeof(cubeVertices));

    GLuint programID = LoadShaders(SHADER_DIR "SimpleVertexShader.vertexshader",
                                   SHADER_DIR "SimpleFragmentShader.fragmentshader");

    GLuint MatrixID = glGetUniformLocation(programID, "MVP");

    mat4 Projection = perspective(radians(45.0f), 16.0f / 9.0f, 0.1f, 100.0f);
    mat4 View       = lookAt(vec3(0, 4, 10),
                             vec3(0, 0, 0),
                             vec3(0, 1, 0));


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

        GLuint ColorID = glGetUniformLocation(programID, "objectColor");
        glUniform3f(ColorID, 1.0f, 0.0f, 0.0f);
        drawShape(triangleBuffer, 3,  Projection * View * translate(mat4(1.0f), vec3(-3, 0, 0)), MatrixID);

        glUniform3f(ColorID, 0.3f, 0.7f, 0.2f);
        drawShape(planeBuffer,    6,  Projection * View * mat4(1.0f),                             MatrixID);

        glUniform3f(ColorID, 0.2f, 0.2f, 0.8f);
        drawShape(cubeBuffer,     36, Projection * View * translate(mat4(1.0f), vec3( 3, 0, 0)), MatrixID);

        glDisableVertexAttribArray(0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteBuffers(1, &triangleBuffer);
    glDeleteBuffers(1, &planeBuffer);
    glDeleteBuffers(1, &cubeBuffer);
    glDeleteVertexArrays(1, &VertexArrayID);
    glDeleteProgram(programID);
    glfwTerminate();
    return 0;
}