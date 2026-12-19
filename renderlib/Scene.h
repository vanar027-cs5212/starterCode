#ifndef SCENE_H
#define SCENE_H

#include <vector>
#include <memory>
#include "Shape.h"
#include "Framebuffer.h"
#include "Camera.h"
#include "glm/glm.hpp"


class SceneLoader;

struct VertexData {
    glm::vec3 pos;
    glm::vec3 normal;
};

class Scene {
    friend class SceneLoader;

  public:
    Scene();
    Scene(const Color &bgColor);

    Scene *addShape(std::shared_ptr<Shape> shape);
    Scene *addCamera(std::shared_ptr<Camera> camera);
    Scene *addLight(const PointLight &light);
    Scene *setFallbackShader(std::shared_ptr<Shader> shader);
    Scene *setBgColor(const Color &bgColor);
    Scene *setBgGradient(const Color &bottomColor, const Color &topColor);
    Scene *setAntialiasSampleCount(int count);
    Scene *setUseBVH(bool enable);

    int getAntialiasSampleCount() const { return antialias_sample_count; };
    Color getBgColor() const { return bgColor; }
    bool getUseBVH() const { return !(bvhRoot == nullptr); };
    std::vector<std::shared_ptr<Shape>> getShapeList() const { return shapes; }
    std::vector<std::shared_ptr<Camera>> getCameraList() const { return cameras; }
    std::vector<PointLight> getLightList() const { return lights; }
    std::shared_ptr<Shape> getBvhRoot() const { return bvhRoot; }
    std::shared_ptr<Shader> getFallbackShader() const { return fallbackShader; }
    AABB getBoundingBox() const;

    bool hit(const Ray &r, double t_min, double t_max, HitRecord &hitRecord) const;
    Color computeRayColor(const Ray &r, int depth = 1) const;
    void render(Framebuffer &fb, Camera *cam, int maxDepth = 1) const;
    void to_triangles(std::vector<Triangle> &triangles, int depth = 3) const;
    void getModelData(std::vector<VertexData> *modelData, int depth = 3) const;

  private:
    Color bgColor;
    bool bgUseGradient = false;
    Color bgTop = Color(0.5f, 0.7f, 1.0f);
    Color bgBottom = Color(1.f, 1.f, 1.f);

    int antialias_sample_count = 4;

    std::vector<std::shared_ptr<Shape>> shapes;
    std::vector<std::shared_ptr<Camera>> cameras;
    std::vector<PointLight> lights;
    std::shared_ptr<Shader> fallbackShader;
    std::shared_ptr<Shape> bvhRoot = nullptr;
};

#endif// SCENE_H
