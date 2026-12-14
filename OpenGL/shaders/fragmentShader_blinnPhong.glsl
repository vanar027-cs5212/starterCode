#version 330 core

layout(location=0) out vec4 fragmentColor;

uniform vec3 diffuseComponent;
uniform vec3 specularComponent;
uniform float phongExp;

in vec4 normal;
in vec4 lightDir;
in vec4 viewDir;

void main(void) {
  vec3 n = normalize(normal.xyz);
  vec3 l = normalize(lightDir.xyz);
  vec3 v = normalize(viewDir.xyz);

  float diff = max(0.0, dot(n, l));
  vec3 h = normalize(l + v);
  float spec = (diff > 0.0) ? pow(max(0.0, dot(n, h)), phongExp) : 0.0;

  vec3 shadedColor = diffuseComponent * diff + specularComponent * spec;
  fragmentColor = vec4(shadedColor.x, shadedColor.y, shadedColor.z, 1.0);
}
