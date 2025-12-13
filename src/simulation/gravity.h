#ifndef GRAVITY_H
#define GRAVITY_H

#include <glm/glm.hpp>
#include "particle.h"
#include <vector>

class GravitySimulator {
public:

    void applyGravity(std::vector<Particle>& particles, float dt) {
        const float G = 0.001f; // Gravitational constant (scaled for simulation)        
        for (size_t i = 0; i < particles.size(); ++i) {
            glm::vec2 totalForce(0.0f, 0.0f);
            
            for (size_t j = 0; j < particles.size(); ++j) {
                if (i == j) continue;
                
                totalForce += getForce(particles[i], particles[j]);
            }
            
            glm::vec2 acceleration = totalForce / particles[i].getMass();
            particles[i].addVelocity(acceleration * dt);
        }
        
        // Update positions after all forces are calculated
        for (auto& particle : particles) {
            particle.update(dt);
        }
    }

private:
    glm::vec2 getForce(const Particle& a, const Particle& b) {
        const float G = 0.001f;
        const float epsilon = 0.05f; // Prevent division by zero and limit extreme forces
        glm::vec2 distanceBetween = b.getPosition() - a.getPosition();
        float distance = glm::length(distanceBetween);
        
        if (distance < epsilon) {
            return glm::vec2(0.0f, 0.0f);
        }
        
        glm::vec2 direction = glm::normalize(distanceBetween);
        float forceMagnitude = (G * a.getMass() * b.getMass()) / (distance * distance);
        return direction * forceMagnitude;
    }

};


#endif // GRAVITY_H