#include "particle.hpp"

// Default constructor
Particle::Particle(Vector2 position, float lifeTime, ParticleType particleType) {

    this->position = position;
    this->particleType = particleType;

    assert(lifeTime >= 0.0f);

    this->lifeTime = lifeTime;
    lifeTimeRemaining = lifeTime;

    isAlive = false;
}

Particle::Particle(
    Vector2 position, float lifeTime, Vector2 velocity, ParticleType particleType,
    Color startingColor, Color endingColor
) {

    this->position = position;
    this->velocity = velocity;
    this->lifeTime = lifeTime;
    this->particleType = particleType;

    this->startingColor = startingColor;
    this->endingColor = endingColor;

    currentColor = startingColor;

    colorDifference = Utils::subtractColorsExcludeAlpha(startingColor, endingColor);

    lifeTimeRemaining = lifeTime;
    isAlive = true;
}

Particle::~Particle() {

}

void Particle::update() {

    if(lifeTime - lifeTimeRemaining > 1.5f) {

        currentColor = ColorLerp(startingColor, endingColor, lifeTimeRemaining);
        currentColor.a -= 1 / lifeTimeRemaining;
    }



    position.x += velocity.x * GetFrameTime();
    position.y += velocity.y * GetFrameTime();
}

void Particle::draw() {

    DrawRectanglePro(
        {
            position.x,
            position.y,
            8, 8
        },
        {2.5, 2.5},
        RAD2DEG * atan2f(velocity.x, velocity.y),
        currentColor
    );
}
