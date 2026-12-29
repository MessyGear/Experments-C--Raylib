#version 420 core

uniform sampler2D texture0;

in vec2 fragTexCoord;

out vec4 outputColor;

void main() {

    vec4 textureColor = texture(texture0, fragTexCoord);

    // Remove dark / near-black pixels
    float brightness = dot(textureColor.rgb, vec3(0.299, 0.587, 0.114));

    if (brightness < 0.1)
        discard;

    outputColor = textureColor;
}