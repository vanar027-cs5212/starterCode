#version 330 core

#define MAX_LIGHTS 16

layout(location=0) out vec4 fragmentColor;

uniform vec3 diffuseComponent;
uniform int numLights;
uniform vec3 lightPositions[MAX_LIGHTS];
uniform vec3 lightIntensities[MAX_LIGHTS];

in vec4 normal;
in vec3 fragPosWorld;

void main(void) {
  vec3 n = normalize(normal.xyz);
  vec3 result = vec3(0.0);

  for (int i = 0; i < numLights; ++i) {
    vec3 l = normalize(lightPositions[i] - fragPosWorld);
    float diff = max(0.0, dot(n, l));
    result += diffuseComponent * lightIntensities[i] * diff;
  }

  fragmentColor = vec4(clamp(result, 0.0, 1.0), 1.0);
}
