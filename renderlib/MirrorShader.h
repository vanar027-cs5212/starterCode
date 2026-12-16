#ifndef MIRRORSHADER_H
#define MIRRORSHADER_H

#include "Shader.h"
#include "Scene.h"

class MirrorShader : public Shader {
  public:
    MirrorShader() = default;

    const Color getColor(const HitRecord &hitRecord, int depth = 1) const override {
      if (hitRecord.scene == nullptr) {
        return Color(0.f, 0.f, 0.f);
      }

      // Normalize the incoming ray direction (d) and surface normal (n)
      Vec3 d = unit_vector(hitRecord.viewDirection);
      Vec3 n = unit_vector(hitRecord.normal);

      // Compute reflected ray direction and create a new Ray from the hit point
      Vec3 reflectedDir = d - 2.0 * dot(d, n) * n;
      Ray reflectedRay(hitRecord.point, reflectedDir);

      // This depth is already decremented from the scene computeRayColor call, so we don't need to change it here
      Color reflectedColor = hitRecord.scene->computeRayColor(reflectedRay, depth);

      // Attenuate reflected color by the fraction of unoccluded lights at the hit point
      if (hitRecord.lights != nullptr && !hitRecord.lights->empty()) {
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
        reflectedColor *= shadowFactor;
      }

      return reflectedColor;
    }
};

#endif// MIRRORSHADER_H
