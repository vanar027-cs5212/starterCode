#ifndef EMITTERSHADER_H
#define EMITTERSHADER_H

#include <algorithm>
#include "Shader.h"

class EmitterShader : public Shader {
  public:
    EmitterShader() : emission(1.f, 1.f, 1.f) {}
    explicit EmitterShader(const Color &emission) : emission(emission) {}

    const Color getColor(const HitRecord &, int = 1) const override {
      double maxComp = std::max({ emission.x(), emission.y(), emission.z(), 1.0 });
      return Color(emission.x() / maxComp, emission.y() / maxComp, emission.z() / maxComp);
    }

    bool isEmitter() const override { return true; }
    Color getEmission() const { return emission; }

  private:
    Color emission;
};

#endif// EMITTERSHADER_H
