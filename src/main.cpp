//Following mostly guide from https://www.opengl-tutorial.org

#include <iostream>
#include <vector>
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
#include "chimes/holder.hpp"
#include "chimes/wire.hpp"

using namespace std;
using namespace glm;


int main()
{
    try
    {
        Window window(1280, 720, "Wind Chimes Demo");
        Controls controls(window.get());

        GLuint programID = LoadShaders(SHADER_DIR "StandardShading.vertexshader",
                                    SHADER_DIR "StandardShading.fragmentshader");

        GLuint MatrixID = glGetUniformLocation(programID, "MVP");
        GLuint ModelMatrixID = glGetUniformLocation(programID, "M");
        GLuint ViewMatrixID  = glGetUniformLocation(programID, "V");
        GLuint ColorID = glGetUniformLocation(programID, "objectColor");
        GLuint LightID       = glGetUniformLocation(programID, "LightPosition_worldspace");

        ShaderIDs ids{ MatrixID, ModelMatrixID, ColorID };

        Mesh plane(planeVertices, planeNormals, sizeof(planeVertices), ids);
        Mesh tube(tubeVertices, tubeNormals, sizeof(tubeVertices), ids);
        Mesh disk(diskVertices, diskNormals, sizeof(diskVertices), ids);
        
        Holder holder(tube, disk, vec3(0.6f), vec3(0, 3, 0), 0.1f, 1.0f);
        vector<Wire> wires;
        vector<Rod> rods;
        float rodLengths[5] = { 2.0f, 2.5f, 3.0f, 3.5f, 4.0f };

        for (int i = 0; i < 5; i++)
        {
            float angle = radians(72.0f * i);
            vec3 corner = 0.6f * vec3(cos(angle), 0, sin(angle));
            vec3 wireTop = vec3(0, 2.9f, 0) + corner;
            float wireLength = 1.0f;

            wires.emplace_back(tube, vec3(0.0f), wireTop, wireLength, 0.02f);
            rods.emplace_back(tube, vec3(0.6f), wireTop - vec3(0, wireLength, 0), rodLengths[i], 0.17f);
        }

        vector<Hangable*> hangables;
        for (Rod& r : rods)
        {
            hangables.push_back(&r);
        }
        for (Wire& w : wires)
        {
            hangables.push_back(&w);
        }


        while (window.isOpen())
        {
            controls.computeMatricesFromInputs();
            for (Hangable* h : hangables)
            {
                h->hangStep(controls.getWindForce());
            }

            mat4 Projection = controls.getProjectionMatrix();
            mat4 View       = controls.getViewMatrix();

            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            glUseProgram(programID);

            glUniformMatrix4fv(ViewMatrixID, 1, GL_FALSE, &View[0][0]);

            vec3 lightPos = vec3(10, 6, 10);
            glUniform3f(LightID, lightPos.x, lightPos.y, lightPos.z);

            mat4 planeModel = translate(mat4(1.0f), vec3(0, -2, 0)) * scale(mat4(1.0f),vec3(10.0f));

            plane.draw(Projection * View * planeModel, planeModel, vec3(0.2f, 0.6f, 0.1f));
            holder.draw(Projection * View);
            for (const Wire& w : wires)
            {
                w.draw(Projection * View);
            }
            for (const Rod& r : rods)
            {
                r.draw(Projection * View);
            }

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