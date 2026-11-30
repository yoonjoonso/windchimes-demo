//Following mostly guide from https://www.opengl-tutorial.org

#include <iostream>
#include <vector>
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <miniaudio.h>
#include "engine/shader.hpp"
#include "engine/shapes.hpp"
#include "engine/mesh.hpp"
#include "engine/window.hpp"
#include "engine/controls.hpp"
#include "chimes/holder.hpp"
#include "chimes/chime.hpp"
#include "physics/collision.hpp"

using namespace std;
using namespace glm;


int main()
{
    try
    {
        Window window(1280, 720, "Wind Chimes Demo");
        Controls controls(window.get());

        ma_engine engine;
        ma_engine_init(NULL, &engine);

        bool wasTouching[5][5] = {};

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
        
        Holder holder(tube, disk, vec3(0.6f), vec3(0, 3, 0), 0.1f, 1.0f); //color, top, thickness, radius
        vector<Chime> chimes;
        chimes.reserve(5);
        float wireLength = 1.0f;
        int wireSegments = 4;
        float rodLengths[5] = { 2.0f, 2.5f, 3.0f, 3.5f, 4.0f };

        for (int i = 0; i < 5; i++)
        {
            float angle = radians(72.0f * i);
            vec3 corner = 0.55f * vec3(cos(angle), 0, sin(angle));
            vec3 wireTop = vec3(0, 2.9f, 0) + corner;

            chimes.emplace_back(tube, wireTop, wireLength, wireSegments, rodLengths[i], 0.17f, engine);
        }

        vector<Hangable*> hangables;
        for (Chime& c : chimes)
        {
            hangables.push_back(&c);
        }

        while (window.isOpen())
        {
            controls.computeMatricesFromInputs();
            for (Hangable* h : hangables)
            {
                h->hangStep(controls.getWind());
            }

            for (size_t a = 0; a < chimes.size(); a++)
            {
                for (size_t b = a + 1; b < chimes.size(); b++)
                {
                    vec3 normal;
                    float depth;
                    bool intersecting = intersects(chimes[a].getRod(), chimes[b].getRod(), normal, depth);
                    if (intersecting)
                    {
                        chimes[a].push(normal * depth * 0.5f);
                        chimes[b].push(-normal * depth * 0.5f);

                        if(!wasTouching[a][b])
                        {
                            chimes[a].playSound();
                            chimes[b].playSound();
                        }
                    }

                    wasTouching[a][b] = intersecting;
                }
            }

            mat4 Projection = controls.getProjectionMatrix();
            mat4 View       = controls.getViewMatrix();

            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            glUseProgram(programID);

            glUniformMatrix4fv(ViewMatrixID, 1, GL_FALSE, &View[0][0]);

            vec3 lightPos = vec3(10, 6, 10);
            glUniform3f(LightID, lightPos.x, lightPos.y, lightPos.z);

            mat4 planeModel = translate(mat4(1.0f), vec3(0, -4, 0)) * scale(mat4(1.0f),vec3(10.0f));

            plane.draw(Projection * View * planeModel, planeModel, vec3(0.2f, 0.6f, 0.1f));
            holder.draw(Projection * View);
            for (const Chime& c : chimes)
            {
                c.draw(Projection * View);
            }

            window.swap();
        }

        for (Chime& c : chimes)
            c.uninitSound();

        ma_engine_uninit(&engine);
        glDeleteProgram(programID);
    }
    catch (const std::exception& e)
    {
        cerr << "Error: " << e.what() << '\n';
        return -1;
    }
    return 0;
}