#include "particle_manager.hpp"

ParticleManager::ParticleManager() {

}

ParticleManager::~ParticleManager() {

}

void ParticleManager::update() {

    for(auto it = particles.begin(); it != particles.end(); it++) {

        if(it->isAlive) {

            it->lifeTimeRemaining -= GetFrameTime();

            if(it->lifeTimeRemaining < 0.0f)
                it->isAlive = false;

            it->update();
        }
    }
}

void ParticleManager::draw() {

    for(auto &particle : particles) {

        if(particle.isAlive)
            particle.draw();
    }
}

void ParticleManager::emit(const Particle newParticle) {
    
    for(auto &particle : particles) {

        if(!particle.isAlive) {

            particle = newParticle;

            return;
        }
            
    }
}
