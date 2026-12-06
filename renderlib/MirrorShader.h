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
      return hitRecord.scene->computeRayColor(reflectedRay, depth);
    }
};

#endif// MIRRORSHADER_H
