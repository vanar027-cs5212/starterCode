#ifndef NORMALSHADER_H
#define NORMALSHADER_H
#include "Shader.h"

class NormalShader : public Shader {
  public:
    NormalShader() {};
    const Color getColor(const HitRecord &hitRecord, int = 1) const override {
      Color clr = getColor(hitRecord.normal);

      // Attenuate normal color by the fraction of unoccluded lights
      if (hitRecord.scene != nullptr && hitRecord.lights != nullptr && !hitRecord.lights->empty()) {
        int litCount = 0;
        for (const PointLight &light : *hitRecord.lights) {
          Vec3 toLight = light.position - hitRecord.point;
          double lightDist = toLight.length();
          Ray shadowRay(hitRecord.point, toLight / lightDist);
          HitRecord shadowHit;
          if (!hitRecord.scene->hit(shadowRay, 0.001, lightDist, shadowHit)) {
            bool occluded = hitRecord.scene->hit(shadowRay, 0.001, lightDist, shadowHit) && (!shadowHit.shape || !shadowHit.shape->getShader() || !shadowHit.shape->getShader()->isEmitter());
            if (!occluded) litCount++;
          }
        }
        double shadowFactor = static_cast<double>(litCount) / hitRecord.lights->size();
        clr *= shadowFactor;
      }

      return clr;
    };

    const Color getColor(const Vec3 &normal) const {
      // normalize ray direction
      Color clr = normal.normalized();
      // printf("NormalShader::getColor: normal: %s\n", normal.toString().c_str());

      // shift into color space
      clr = (clr + Vec3(1.f, 1.f, 1.f)) * 0.5;

      // return for use
      // printf("NormalShader::getColor: returning color: %s\n", clr.toString().c_str());
      return clr;
    };
};

#endif// NORMALSHADER_H
