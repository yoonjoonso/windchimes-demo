// Source: https://medium.com/@szewczyk.franciszek02/rope-simulator-in-c-a595a3ef956c
#pragma once
#include <vector>
#include <glm/glm.hpp>
#include "physics/wind.hpp"

constexpr float GRAVITY = -9.81f;             // constant force applied to all particles
constexpr float TIMESTEP = 0.01f;             // Δt in our equations
constexpr unsigned JAKOBSEN_ITERATIONS = 50; // Number of times we will enforce the distance constraint
constexpr float DAMP = 0.995f;                // Damping factor to reduce energy over time


struct Particle {
    glm::vec3 position;
    glm::vec3 previous;

    // Whether or not particle is able to move
    bool fixed;
};



class HangingBody {
  public:

    void step(Wind wind) {
        verletIntegration(wind);
        enforceConstraints();
    }
    
    void addPoint(glm::vec3 position)
    {
        Particle p;
        p.position = position;
        p.previous = position;
        p.fixed = _particles.empty(); // We fix only the first point

        if (!_particles.empty())
            _lengths.push_back(glm::length(position - _particles.back().position));

        _particles.push_back(p);
    }

    glm::vec3 getPosition(size_t i) const { return _particles[i].position; }
    void movePoint(size_t i, glm::vec3 offset) { _particles[i].position += offset; }

  private:
    void verletIntegration(Wind wind){
        std::vector<float> strength(_particles.size(), 0.0f);

        for (size_t i = 1; i < _particles.size(); i++){
            for (int s = 0; s <= 4; s++){
                glm::vec3 point = glm::mix(_particles[i-1].position, _particles[i].position, s / 4.0f);
                float rayDistance = glm::length(glm::cross(point - wind.position, wind.direction));
                float hit = (rayDistance < wind.radius) ? 1.0f - rayDistance / wind.radius : 0.0f;
                strength[i-1] = glm::max(strength[i-1], hit);
                strength[i]   = glm::max(strength[i], hit);
            }
        }

        for (size_t i = 0; i < _particles.size(); i++){
            Particle &p = _particles[i];
            if(p.fixed)
                continue; // We do not want to move fixed particles
            glm::vec3 copy = p.position;

            // Updating particle's position
            glm::vec3 acceleration = glm::vec3(0.0f, GRAVITY, 0.0f) + wind.force * strength[i];
            p.position = p.position + (p.position - p.previous) * DAMP + acceleration * TIMESTEP * TIMESTEP;

            p.previous = copy;
        }
    }

    void enforceConstraints(){
        // We perform the enforcement multiple times
        for (unsigned iteration = 0; iteration < JAKOBSEN_ITERATIONS; iteration++){
            // We iterate over each pair of particles
            for (size_t i = 1; i < _particles.size(); i++) {
                Particle &p1 = _particles[i-1];
                Particle &p2 = _particles[i];

                // The direction in which particles should be pulled or pushed
                glm::vec3 difference = p2.position - p1.position;

                // Calculating distance between the particles
                float distance = glm::length(difference);
                float distanceError = distance - _lengths[i-1];


                // We need to make it a unit vector
                // This will allow us to easily scale the impact we have
                // on each particle's position.
                glm::vec3 direction = difference / distance;

                // Finally, we can update particles' positions
                // We need to remember that fixed particles should stay in place
                if (p1.fixed && !p2.fixed) {
                    p2.position -= direction * distanceError;
                } else if (p2.fixed && !p1.fixed) {
                    p1.position += direction * distanceError;
                } else if (!p1.fixed && !p2.fixed){
                    p2.position -= 0.5f * direction * distanceError;
                    p1.position += 0.5f * direction * distanceError;
                }
            }
        }
    }


    // We need to store our particles somewhere
    std::vector<Particle> _particles;

    // Target distance of a single segment
    std::vector<float> _lengths;
};