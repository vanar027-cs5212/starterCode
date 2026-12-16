// DiffuseShader.h
#ifndef DIFFUSESHADER_H
#define DIFFUSESHADER_H

#include <random>
#include "Shader.h"
#include "Scene.h"

class DiffuseShader : public Shader {
  public:
    DiffuseShader() : albedo(0.5f, 0.5f, 0.5f) {}
    DiffuseShader(const Color &albedo) : albedo(albedo) {}

    const Color getColor(const HitRecord &hitRecord, int depth = 1) const override {
      if (hitRecord.scene == nullptr) {
        return Color(0.f, 0.f, 0.f);
      }

      // Ensure normal faces against the incoming ray (helpful for double-sided triangles)
      Vec3 n = unit_vector(hitRecord.normal);
      if (dot(hitRecord.viewDirection, n) > 0.0) {
        n = -n;
      }

      // True Lambertian (cosine-weighted) scatter direction: normal + random unit vector
      Vec3 scatterDir = n + randomUnitVector();

      // Catch degenerate scatter direction (when random vector is opposite the normal)
      if (scatterDir.length_squared() < 1e-12) {
        scatterDir = n;
      }

      Ray scatteredRay(hitRecord.point, scatterDir);

      // depth is already decremented by Scene::computeRayColor
      Color incoming = hitRecord.scene->computeRayColor(scatteredRay, depth);
      Color result = albedo * incoming;

      // Attenuate scattered color by the fraction of unoccluded lights at the hit point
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
        result *= shadowFactor;
      }

      return result;
    }

    Color getAlbedo() const { return albedo; }

  private:
    Color albedo;

    // Thread-safe random unit vector generator (compatible with OpenMP in Scene::render)
    static Vec3 randomUnitVector() {
      thread_local std::mt19937 generator(std::random_device{}());
      thread_local std::uniform_real_distribution<double> dist(-1.0, 1.0);

      while (true) {
        Vec3 p(dist(generator), dist(generator), dist(generator));
        double lenSq = p.length_squared();
        if (lenSq > 1e-12 && lenSq <= 1.0) {
          return p / std::sqrt(lenSq);
        }
      }
    }
};

#endif// DIFFUSESHADER_H
