#version 420 core

uniform sampler2D texture0;
uniform vec2 iResolution;
uniform float iTime;

in vec2 fragTexCoord;

out vec4 outputColor;

void main() {

    const vec2 position = vec2(fragTexCoord.x + sin(iTime) * 0.2, fragTexCoord.y + cos(iTime) * 0.2);

    vec4 textureColor = texture(texture0, position);

    textureColor.xy *= fragTexCoord;

    outputColor = textureColor;
}