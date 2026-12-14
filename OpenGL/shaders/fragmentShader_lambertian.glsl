#version 330 core

layout(location=0) out vec4 fragmentColor;

uniform vec3 diffuseComponent;

in vec4 normal;
in vec4 lightDir;

void main(void) {
  vec3 n = normalize(normal.xyz);
  vec3 l = normalize(lightDir.xyz);
  float val = max(0.0, dot(n, l));
  vec3 diffuseShading = diffuseComponent * val;
  fragmentColor = vec4(diffuseShading, 1.0);
}
