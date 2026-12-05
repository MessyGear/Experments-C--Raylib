#version 420 core

uniform vec2 iResolution;
uniform vec2 iMousePos;
uniform float iTime;

in vec2 fragTexCoord;
out vec4 outputColor;

#define SOFTNESS 16.0
#define NUM_OF_MARCHES 32

// Figures something called sigma?

float sdCircle(const vec2 point, const vec2 center, const float radius) {

    float c1 = length(point - vec2(0.5, 0.5)) - 0.15;
    
    // Shape 2: Another circle off to the side
    float c2 = length(point - vec2(0.3, 0.7)) - 0.1;
    
    // Shape 3: A box (using absolute distance components)
    vec2 boxCenter = vec2(0.7, 0.3);
    vec2 boxSize = vec2(0.1, 0.1);
    vec2 d = abs(point - boxCenter) - boxSize;
    float box = length(max(d, 0.0)) + min(max(d.x, d.y), 0.0);

    return min(c1, min(c2, box));
}

float raymarch(const vec2 rayOrigin, const vec2 rayDir, const float maxDistance) {

    float ouput = 1.0;
    float travelDistance = 0.01;
    
    vec2 circleCenter = vec2(0.5, 0.5); 
    float circleRadius = 0.15;
    
    for(int i = 0; i < NUM_OF_MARCHES; i++) {

        vec2 currentPos = rayOrigin + rayDir * travelDistance;
        float distance = sdCircle(currentPos, circleCenter, circleRadius);
         
        ouput = min(ouput, SOFTNESS * distance / travelDistance);
        
        travelDistance += distance;

        if(travelDistance >= maxDistance) {
            break;
        }
    }
    
    return clamp(ouput, 0.0, 1.0);
}

vec2 relativeMousePos = vec2(iMousePos / iResolution);

void main() {
    
    // First time realising OpenGL has a built-in distance func.

    float distToLight = distance(fragTexCoord, relativeMousePos);
    vec2 dirToLight = normalize(relativeMousePos - fragTexCoord);

    float shadow = raymarch(fragTexCoord, dirToLight, distToLight);
    
    float light = 1.0 / (1.0 + 10.0 * distToLight * distToLight);
    
    // Very practical stuff

    vec3 lightColor = vec3(fragTexCoord.xy, 0.5);
    float finalLight = light * shadow * 1.5;
    
    vec3 coloredLight = finalLight * lightColor;


    outputColor = vec4(vec3(coloredLight), 1.0);
}