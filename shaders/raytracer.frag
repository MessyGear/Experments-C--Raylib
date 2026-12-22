#version 420 core

uniform vec2 iResolution;
uniform vec2 iMousePos;
uniform float iTime;

in vec2 fragTexCoord;
out vec4 outputColor;

// the more, the less softer 

#define SOFTNESS 45.0
#define BRIGHTNESS 1.2

// you can overload this by passing color values great than 1
#define SIZE 0.06

#define NUM_OF_MARCHES 32
#define BASE_AMBIENT vec3(0.005)

// Lights!

#define MAX_LIGHTS 8

struct LightSource {

    vec2 position;
    vec3 color;
};

uniform int iNumOfLights;
uniform LightSource iLightSources[MAX_LIGHTS];

// Objects

#define MAX_OBJECTS 8

uniform int iNumOfObjects;
uniform vec4 iObjects[MAX_OBJECTS];

float rectSDF(const vec2 point, const vec4 rect) {

    const vec2 halfSize = rect.zw * 0.5;
    const vec2 centre = rect.xy + halfSize;

    const vec2 direction = abs(point - centre) - halfSize;

    return length(max(direction, 0.0)) + min(max(direction.x, direction.y), 0.0);
}

float localSceneObjectsDistance(const vec2 point) {

    // Does magic with numbers

    float minDistance = 1e10;

    for(int i = 0; i < iNumOfObjects; i++) {

        minDistance = min(minDistance, rectSDF(point, iObjects[i])); 
    }

    return minDistance;
}

float raymarch(const vec2 rayOrigin, const vec2 rayDir, const float maxDistance) {

    float brightness = 1.0;
    float travelDistance = 0.02;
    
    for(int i = 0; i < NUM_OF_MARCHES; i++) {

        if(travelDistance >= maxDistance)
            return 1.0;

        vec2 currentPos = rayOrigin + rayDir * travelDistance;
        float distance = localSceneObjectsDistance(currentPos);
        float shadowFactor = SOFTNESS * distance / travelDistance * 2;

        brightness = min(brightness, shadowFactor);

        travelDistance += distance;
    }
    
    return clamp(brightness, 0.0, 1.0);
}

float aspect = iResolution.x / max(iResolution.y, 1.0);


void main() {
    
    // First time realising OpenGL has a built-in distance funcs.

    vec3 totalColor = vec3(0.0);

    if(totalColor == vec3(0.0)){

        int i = 0;
    }

    // Very practical stuff

    for(int i = 0; i < iNumOfLights; i++) {
        
        const float distanceToLight = length(fragTexCoord - iLightSources[i].position * aspect);
        const vec2 directionToLight = normalize(iLightSources[i].position - fragTexCoord);

        const float shadow = raymarch(
            fragTexCoord, 
            directionToLight, 
            distanceToLight
        );

        const float normalDistance = distanceToLight / SIZE;
        const float light = 1.0 / (BRIGHTNESS + normalDistance * normalDistance);

        totalColor += light * shadow * iLightSources[i].color;
    }

    outputColor = vec4(vec3(BASE_AMBIENT + totalColor), 1.0);
}