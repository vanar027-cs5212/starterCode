#version 330 core

#define MAX_LIGHTS 16

layout(location=0) out vec4 fragmentColor;

uniform vec3 diffuseComponent;
uniform vec3 specularComponent;
uniform float phongExp;
uniform int numLights;
uniform vec3 lightPositions[MAX_LIGHTS];
uniform vec3 lightIntensities[MAX_LIGHTS];

in vec4 normal;
in vec3 fragPosWorld;
in vec4 viewDir;

void main(void) {
  vec3 n = normalize(normal.xyz);
  vec3 v = normalize(viewDir.xyz);
  vec3 result = vec3(0.0);

  for (int i = 0; i < numLights; i++) {
    vec3 l = normalize(lightPositions[i] - fragPosWorld);
    float diff = max(0.0, dot(n, l));
    float spec = 0.0;
    if (diff > 0.0) {
      vec3 h = normalize(l + v);
      spec = pow(max(0.0, dot(n, h)), phongExp);
    }
    result += lightIntensities[i] * (diffuseComponent * diff + specularComponent * spec);
  }

  fragmentColor = vec4(clamp(result, 0.0, 1.0), 1.0);
}
