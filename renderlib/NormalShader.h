#ifndef NORMALSHADER_H
#define NORMALSHADER_H
#include "Shader.h"

class NormalShader : public Shader {
  public:
    NormalShader() {};
    const Color getColor(const HitRecord &hitRecord, int = 1) const override { return getColor(hitRecord.normal); };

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
