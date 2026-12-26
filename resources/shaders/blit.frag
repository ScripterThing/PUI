#version 460 core

uniform sampler2D atlasTex;

uniform vec3 color;

in vec2 texCoord;

out vec4 fragColor;

void main() {
    fragColor = vec4(color, 1.0) * texture(atlasTex, texCoord);
}
