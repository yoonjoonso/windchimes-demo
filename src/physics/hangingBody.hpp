// Source: https://medium.com/@szewczyk.franciszek02/rope-simulator-in-c-a595a3ef956c
#pragma once
#include <vector>
#include <glm/glm.hpp>

constexpr float GRAVITY = -9.81f;             // constant force applied to all particles
constexpr float TIMESTEP = 0.01f;             // Δt in our equations
constexpr unsigned JAKOBSEN_ITERATIONS = 50; // Number of times we will enforce the distance constraint
constexpr float DAMP = 0.99f;                // Damping factor to reduce energy over time


struct Particle {
    glm::vec3 position;
    glm::vec3 previous;

    // Whether or not particle is able to move
    bool fixed;
};

class HangingBody {
  public:
    HangingBody(glm::vec3 start, glm::vec3 end, unsigned nParticles) {
        for (unsigned i = 0; i < nParticles; i++) {
            // How close are we to the last point?
            float w = (float)i / (nParticles - 1);
            glm::vec3 position = w * end + (1 - w) * start;

            Particle p;
            p.position = position;
            p.previous = position;
            p.fixed = i == 0; // We fix only the first point

            _particles.push_back(p);
        }

        // There is one less segment than there are particles
        unsigned numberOfSegments = nParticles - 1;
        float ropeLength = glm::length(end - start);

        _desiredDistance = ropeLength / numberOfSegments;
    }

    void step(glm::vec3 windForce) {
        verletIntegration(windForce);
        enforceConstraints();
    }

    glm::vec3 getPosition(size_t i) const { return _particles[i].position; }

  private:
    void verletIntegration(glm::vec3 windForce){
        for (Particle &p : _particles){
            if(p.fixed)
                continue; // We do not want to move fixed particles
            glm::vec3 copy = p.position;

            // Updating particle's position
            glm::vec3 acceleration = glm::vec3(0.0f, GRAVITY, 0.0f) + windForce;
            p.position = p.position + (p.position - p.previous) * DAMP + acceleration * TIMESTEP * TIMESTEP;

            p.previous = copy;
        }
    }

    void enforceConstraints(){
        // We perform the enforcement multiple times
        for (unsigned iteration = 0; iteration < JAKOBSEN_ITERATIONS; iteration++){
            // We iterate over each pair of pa
            for (size_t i = 1; i < _particles.size(); i++) {
                Particle &p1 = _particles[i-1];
                Particle &p2 = _particles[i];

                // The direction in which particles should be pulled or pushed
                glm::vec3 difference = p2.position - p1.position;

                // Calculating distance between the particles
                float distance = glm::length(difference);
                float distanceError = distance - _desiredDistance;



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
    float _desiredDistance;
};