#pragma once
#include <raylib.h>
#include "../utility/utils.hpp"
#include "../global/global_all.hpp"

class Particle {

    public:

        // Default constructor
        Particle(
            Vector2 position = {100, 0}, 
            float lifeTime = 5.0f, ParticleType particleType = ParticleType::NORMAL
        );
        
        Particle(
            Vector2 position, float lifeTime, Vector2 velocity,
            ParticleType particleType = ParticleType::NORMAL,
            Color startingColor = RED, Color endingColor = DARKPURPLE
        );

        ~Particle();

        void update();
        void draw();

        void setAliveState(bool newAliveState) { isAlive = newAliveState; };

        Vector2 velocity = {500.0f, 500.0f};

        Vector2 position;
        ParticleType particleType;

        float lifeTime;
        float lifeTimeRemaining;

        bool isAlive = false;
        
        Color currentColor;

        Color colorDifference;

        Color startingColor;
        Color endingColor;

};