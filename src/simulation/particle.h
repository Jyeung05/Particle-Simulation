#ifndef PARTICLE_H
#define PARTICLE_H

#include <glm/glm.hpp>
#include <vector>
class Particle {
public:
    Particle(glm::vec2 position, glm::vec2 velocity, float mass) {
        this->pos = position;
        this->vel = velocity;
        this->mass = mass;
    }

    glm::vec2 getPosition() const {
        return pos;
    }

    glm::vec2 getVelocity() const {
        return vel;
    }

    void setPosition(const glm::vec2& position) {
        pos = position;
    }

    void setVelocity(const glm::vec2& velocity) {
        vel = velocity;
    }

    float getMass() const {
        return mass;
    }

    void addVelocity(glm::vec2 dv) {
        vel += dv;
    }

    void update(float dt) {
        pos += vel * dt;
    }

    bool equals(const Particle& other) const {
        return this == &other;
    }

private:
    glm::vec2 pos;
    glm::vec2 vel;
    float mass;

};

#endif // PARTLICLE_H
