#ifndef SOLIDSHADER_H
#define SOLIDSHADER_H
#include "Shader.h"

class SolidShader : public Shader {
  public:
    SolidShader() {};
    SolidShader(const Color &c) : color(c) {};

    const Color getColor(const HitRecord &, int = 1) const override {
      // std::cout << "Getting solid color: " << color.toString() << std::endl;
      return color;
    };


    Color getColor() const { return color; }

  private:
    Color color;
};

#endif// SOLIDSHADER_H
