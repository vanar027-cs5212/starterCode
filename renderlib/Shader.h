#ifndef SHADER_H
#define SHADER_H

#include "Color.h"
#include "Shape.h"
struct HitRecord;
class Shader {
  public:
    Shader() {};
    virtual ~Shader() = default;
    virtual const Color getColor(const HitRecord &hitRecord, int depth = 1) const = 0;
    virtual bool isEmitter() const { return false; }
};

#endif// SHADER_H
