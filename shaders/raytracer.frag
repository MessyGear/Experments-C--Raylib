#version 420 core

uniform vec2 iResolution;
uniform vec2 iMousePos;
uniform float iTime;

in vec2 fragTexCoord;
out vec4 outputColor;

// the more, the less softer 

#define SOFTNESS 45.0

#define NUM_OF_MARCHES 32
#define BASE_AMBIENT vec3(0.000)

struct LightSource {

    vec2 position;
    vec3 color;
};

// Figures something called sigma?

float localSceneObjectsDistance(const vec2 point) {

    // Does magic numbers

    float c1 = length(point - vec2(sin(iTime) * 0.3, 0.5)) - 0.05;
    
    vec2 boxCenter = vec2(sin(iTime) * 0.3, cos(iTime) * 0.3);
    vec2 boxSize = vec2(0.01, 0.01);
    vec2 d = abs(point - boxCenter) - boxSize;
    float box = length(max(d, 0.0)) + min(max(d.x, d.y), 0.0);

    return min(c1, box);
}

float raymarch(const vec2 rayOrigin, const vec2 rayDir, const float maxDistance) {

    float ouput = 1.0;
    float travelDistance = 0.02;
    
    for(int i = 0; i < NUM_OF_MARCHES; i++) {

        if(travelDistance >= maxDistance) {
            break;
        }

        vec2 currentPos = rayOrigin + rayDir * travelDistance;
        float distance = localSceneObjectsDistance(currentPos);
        float shadowFactor = SOFTNESS * distance / travelDistance * 2;

        ouput = min(ouput, shadowFactor);

        travelDistance += distance;
    }
    
    return clamp(ouput, 0.0, 1.0);
}

vec2 relativeMousePos = vec2(iMousePos / iResolution);

void main() {
    
    // First time realising OpenGL has a built-in distance funcs.

    vec3 totalColor = vec3(0.0);

    LightSource lightSources[1];

    lightSources[0].position = relativeMousePos;
    lightSources[0].color = vec3(fragTexCoord.xy, 0.8);

    // lightSources[1].position = vec2(0.5, 0.5) + vec2(sin(iTime), cos(iTime)) * 0.3;
    // lightSources[1].color = vec3(0.0, 1.0, 0.2);

    // Very practical stuff

    for(int i = 0; i < 1; i++) {

        const float distanceToLight = distance(fragTexCoord, lightSources[i].position);
        const vec2 directionToLight = normalize(lightSources[i].position - fragTexCoord);
        const float shadow = raymarch(fragTexCoord, directionToLight, distanceToLight);
        const float light = 1.0 / (1.0 + 10.0 * distanceToLight * distanceToLight);

        totalColor += light * shadow * lightSources[i].color;
    }

    outputColor = vec4(vec3(BASE_AMBIENT + totalColor), 1.0);
}