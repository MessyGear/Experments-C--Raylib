#version 420 core

uniform sampler2D texture0;
uniform vec2 iResolution;
uniform float iTime;

in vec2 fragTexCoord;

out vec4 outputColor;

void main() {

    outputColor = vec4(fragTexCoord.x + sin(iTime), fragTexCoord.y + sin(iTime), (1.0 / (fragTexCoord.x + fragTexCoord.y)) - cos(iTime), 1.0);
}