#ifndef SCENE_H
#define SCENE_H

#include <vector>
#include <memory>
#include "Shape.h"
#include "Framebuffer.h"
#include "Camera.h"


class Scene {
  public:
    Scene();
    Scene(const Color &bgColor);

    Scene *addShape(std::shared_ptr<Shape> shape);
    Scene *addLight(const PointLight &light);
    Scene *setAntialiasSampleCount(int count);
    Scene *setFallbackShader(std::shared_ptr<Shader> shader);
    Scene *setSkyGradient(const Color &bottomColor, const Color &topColor);

    std::vector<std::shared_ptr<Shape>>
      getShapeList() const;
    std::vector<PointLight> getLightList() const;
    int getAntialiasSampleCount() const;
    std::shared_ptr<Shader> getFallbackShader() const;

    bool hit(const Ray &r, double t_min, double t_max, HitRecord &hitRecord) const;
    Color computeRayColor(const Ray &r, int depth = 1) const;
    void render(Framebuffer &fb, Camera *cam, int maxDepth = 1) const;

  private:
    Color bgColor;
    bool useSkyGradient = false;
    Color skyBottomColor = Color(1.f, 1.f, 1.f);
    Color skyTopColor = Color(0.5f, 0.7f, 1.0f);
    std::vector<std::shared_ptr<Shape>> shapes;
    std::vector<PointLight> lights;
    std::shared_ptr<Shader> fallbackShader;
    int antialias_sample_count = 4;
};

#endif// SCENE_H
