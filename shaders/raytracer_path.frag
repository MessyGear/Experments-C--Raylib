#version 420 core

uniform vec2 iResolution;
uniform float iTime;
in vec2 fragTexCoord;
out vec4 outputColor;

// Burrowed from github

#define MAX_STEPS 100
#define MAX_DIST 100.0
#define SURF_DIST 0.01

// 1. Define objects in the scene using Signed Distance Functions (SDF)
float getDist(vec3 p) {
    // Example: A sphere centered at (0, 1, 6) with radius 1.0
    vec4 sphere = vec4(0.0, 1.0, 6.0, 1.0);
    float sphereDist = length(p - sphere.xyz) - sphere.w;
    
    // Example: Ground plane at y = 0
    float planeDist = p.y;
    
    // Return the minimum distance to any object
    return min(sphereDist, planeDist);
}

// 2. Ray Marching Loop
float rayMarch(vec3 ro, vec3 rd) {
    float dO = 0.0;
    
    for(int i = 0; i < MAX_STEPS; i++) {
        vec3 p = ro + rd * dO;
        float dS = getDist(p);
        dO += dS;
        if(dO > MAX_DIST || abs(dS) < SURF_DIST) break;
    }
    
    return dO;
}

// 3. Calculate Surface Normals for Lighting
vec3 getNormal(vec3 p) {
    float d = getDist(p);
    vec2 e = vec2(0.01, 0.0);
    
    vec3 n = d - vec3(
        getDist(p - e.xyy),
        getDist(p - e.yxy),
        getDist(p - e.yyx)
    );
    
    return normalize(n);
}

// 4. Simple Lighting Calculation
float getLight(vec3 p) {
    vec3 lightPos = vec3(0.0, 5.0, 3.0);
    lightPos.xz += vec2(sin(iTime), cos(iTime)) * 2.0; // Move light around
    
    vec3 l = normalize(lightPos - p);
    vec3 n = getNormal(p);
    
    float diff = clamp(dot(n, l), 0.0, 1.0);
    
    // Shadow ray (Simple Ray Marching towards light)
    float d = rayMarch(p + n * SURF_DIST * 2.0, l);
    if(d < length(lightPos - p)) diff *= 0.1; // In shadow
    
    return diff;
}

void main() {
    
    // Normalize coordinates to [-1, 1], aspect-correcting X
    vec2 uv = (fragTexCoord * iResolution - 0.5 * iResolution) / iResolution.y;
    
    vec3 ro = vec3(0.0, 1.0, 0.0); // Ray Origin (Camera)
    vec3 rd = normalize(vec3(uv.x, uv.y, 1.0)); // Ray Direction
    
    float d = rayMarch(ro, rd);
    
    vec3 p = ro + rd * d;
    float col = getLight(p);
    
    outputColor = vec4(vec3(col), 1.0);
}