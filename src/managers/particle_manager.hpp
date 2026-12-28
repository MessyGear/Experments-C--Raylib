#pragma once
#include <raylib.h>
#include <vector>
#include "../graphics/particle.hpp"

class ParticleManager {

    public:

        ParticleManager();

        ~ParticleManager();

        void update();
        void draw();

        void emit(const Particle newParticle);

    private:

        std::vector<Particle> particles = std::vector<Particle>(MAX_PARTICLES);
};