#version 330 core

layout(location=0) out vec4 fragmentColor;

in vec4 normal;

void main(void) {
  vec3 normalColor = (normalize(normal.xyz) + vec3(1.0)) * 0.5;
  fragmentColor = vec4(normalColor, 1.0);
}
