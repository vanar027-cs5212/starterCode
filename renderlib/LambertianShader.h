#ifndef LAMBERTIANSHADER_H
#define LAMBERTIANSHADER_H
#include "Shader.h"
#include "Scene.h"

class LambertianShader : public Shader {
  public:
    LambertianShader() {};
    LambertianShader(const Color &kd) : kd(kd) {};

    const Color getColor(const HitRecord &hitRecord, int = 1) const override {
      Vec3 normal = hitRecord.normal.normalized();
      Color result(0, 0, 0);
      if (hitRecord.lights == nullptr) return result;
      for (const PointLight &light : *hitRecord.lights) {
        // vector and distance from hitpoint to light
        Vec3 toLight = light.position - hitRecord.point;
        double lightDist = toLight.length();
        Vec3 l = toLight / lightDist;

        // Cast shadow ray toward light; skip contribution if occluded
        if (hitRecord.scene != nullptr) {
          Ray shadowRay(hitRecord.point, l);
          HitRecord shadowHit;
          if (hitRecord.scene->hit(shadowRay, 0.001, lightDist, shadowHit))
            if (!shadowHit.shape || !shadowHit.shape->getShader() || !shadowHit.shape->getShader()->isEmitter())
              continue;
        }

        // cosine of angle between n and l; clamp so surfaces
        // facing away from the light get 0, not negative light
        double nDotL = std::max(0.0, dot(normal, l));

        // Component-wise multiple of material color and light color
        // printf("intensity: %s", light.intensity.toString().c_str());
        result += kd * light.intensity * nDotL;
      }
      // printf("LambertianShader::getColor: result: %s\n", result.toString().c_str());
      result.e[0] = std::max(0.0, std::min(1.0, result.x()));
      result.e[1] = std::max(0.0, std::min(1.0, result.y()));
      result.e[2] = std::max(0.0, std::min(1.0, result.z()));
      // printf("LambertianShader::getColor: clamped result: %s\n", result.toString().c_str());

      return result;
    };


    Color getDiffuse() const { return kd; }

  private:
    Color kd;// diffuse color of the material
};
#endif// LAMBERTIANSHADER_H
