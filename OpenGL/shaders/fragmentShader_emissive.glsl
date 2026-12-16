#version 330 core

layout(location=0) out vec4 fragmentColor;

uniform vec3 diffuseComponent;

void main(void) {
  float maxComp = max(max(diffuseComponent.r, max(diffuseComponent.g, diffuseComponent.b)), 1.0);
fragmentColor = vec4(diffuseComponent / maxComp, 1.0);
}