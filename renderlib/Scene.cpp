#include <random>
#include "Scene.h"
#include "NormalShader.h"
#include "EmitterShader.h"
#include "Shader.h"
#include "BVHNode.h"
#include "Triangle.h"

// Initialize fallbackShader in Scene.cpp to avoid circular header dependency with NormalShader.h
Scene::Scene() : bgColor(0, 0, 0, 1), fallbackShader(std::make_shared<NormalShader>()) {}
Scene::Scene(const Color &bgColor) : bgColor(bgColor), fallbackShader(std::make_shared<NormalShader>()) {}

Scene *Scene::addShape(std::shared_ptr<Shape> shape) {
  shapes.push_back(shape);
  if (shape && shape->getShader())
    if (auto emitter = std::dynamic_pointer_cast<EmitterShader>(shape->getShader()))
      lights.emplace_back(shape->boundingBox().centroid(), emitter->getEmission());
  bvhRoot = nullptr;
  return this;
}

Scene *Scene::addLight(const PointLight &light) {
  lights.push_back(light);
  return this;
}

Scene *Scene::addCamera(std::shared_ptr<Camera> camera) {
  cameras.push_back(camera);
  return this;
}

Scene *Scene::setBgColor(const Color &color) {
  bgColor = color;
  return this;
}

Scene *Scene::setAntialiasSampleCount(int count) {
  antialias_sample_count = count;
  return this;
}

Scene *Scene::setFallbackShader(std::shared_ptr<Shader> shader) {
  fallbackShader = shader;
  return this;
}


Scene *Scene::setBgGradient(const Color &bottomColor, const Color &topColor) {
  bgUseGradient = true;
  bgBottom = bottomColor;
  bgTop = topColor;
  return this;
}


Scene *Scene::setUseBVH(bool enable) {
  bvhRoot = !enable || shapes.empty() ? nullptr : std::make_shared<BVHNode>(shapes);
  return this;
}

std::vector<std::shared_ptr<Shape>> Scene::getShapeList() const { return shapes; }

std::vector<std::shared_ptr<Camera>> Scene::getCameraList() const { return cameras; }

std::vector<PointLight> Scene::getLightList() const { return lights; }

int Scene::getAntialiasSampleCount() const { return antialias_sample_count; }

std::shared_ptr<Shader> Scene::getFallbackShader() const { return fallbackShader; }

bool Scene::getUseBVH() const { return !(bvhRoot == nullptr); }

std::shared_ptr<Shape> Scene::getBvhRoot() const { return bvhRoot; }


bool Scene::hit(const Ray &r, double t_min, double t_max, HitRecord &hitRecord) const {
  if (bvhRoot != nullptr) {
    if (bvhRoot->hit(r, t_min, t_max, hitRecord)) {
      hitRecord.lights = &lights;
      hitRecord.scene = this;
      return true;
    }
    return false;
  }

  // printf("n shapes: %zu, n lights: %zu\n", shapes.size(), lights.size());
  HitRecord closestHit;
  closestHit.t = t_max;
  bool _hit = false;

  for (const auto &shape : shapes) {
    HitRecord tempHit;
    // printf("checking hit for shape: %p, ray: origin: %s, direction: %s\n",
    // shape.get(), r.origin().toString().c_str(),
    // r.direction().toString().c_str());
    if (shape->hit(r, t_min, closestHit.t, tempHit)) {
      if (tempHit.t < closestHit.t) {
        _hit = true;
        closestHit = tempHit;
        closestHit.shape = shape.get();
      }
    }
  }
  hitRecord = closestHit;
  hitRecord.lights = &lights;
  hitRecord.scene = this;

  return _hit;
}

Color Scene::computeRayColor(const Ray &r, int depth) const {
  if (depth <= 0) { return bgColor; }

  float t_min = 0.001f;// Avoid self-intersection
  float t_max = std::numeric_limits<float>::max();// No upper limit for now

  HitRecord sceneHit;
  if (!hit(r, t_min, t_max, sceneHit)) {// If no hit, return background color
    if (bgUseGradient) {
      Vec3 unitDirection = r.direction().normalized();
      double t = 0.5 * (unitDirection.y() + 1.0);
      return (1.0 - t) * bgBottom + t * bgTop;
    }
    return bgColor;
  }

  std::shared_ptr<Shader> shader = sceneHit.shape->getShader();
  if (shader == nullptr) { shader = fallbackShader; }

  return shader->getColor(sceneHit, depth - 1);
}


float randomOffset() {
  thread_local std::uniform_real_distribution<double> distribution(0.0, 1.0);
  thread_local std::mt19937 generator(std::random_device{}());
  return distribution(generator);
}

void Scene::render(Framebuffer &fb, Camera *cam, int maxDepth) const {
#pragma omp parallel for
  for (int y = 0; y < fb.getHeight(); y++) {
    for (int x = 0; x < fb.getWidth(); x++) {
      Color c(0.f, 0.f, 0.f);
      if (antialias_sample_count <= 1) {
        Ray r = cam->generateRay(x + 0.5f, y + 0.5f);
        c = computeRayColor(r, maxDepth);
      } else {
        for (int p = 0; p < antialias_sample_count; ++p) {
          for (int q = 0; q < antialias_sample_count; ++q) {

            float pOffset = (p + randomOffset()) / antialias_sample_count;
            float qOffset = (q + randomOffset()) / antialias_sample_count;
            Ray r = cam->generateRay(x + pOffset, y + qOffset);
            c += computeRayColor(r, maxDepth);
          }
        }
        c /= (antialias_sample_count * antialias_sample_count);
      }
      // printf("Color: %f, %f, %f\n", c.x(), c.y(), c.z());
      fb.setPixelColor(x, y, c);
    }
  }
}

void Scene::to_triangles(std::vector<Triangle> &triangles, int depth) const {
  for (const auto &shape : shapes) {
    if (shape) shape->to_triangles(triangles, depth);
  }
}

void Scene::getModelData(std::vector<VertexData> *modelData, int depth) const {
  if (!modelData) return;
  std::vector<Triangle> tris;
  to_triangles(tris, depth);

  modelData->clear();
  modelData->reserve(tris.size() * 3);
  for (const auto &t : tris) {
    modelData->push_back({ t.getA().to_glm(), t.getNA().to_glm() });
    modelData->push_back({ t.getB().to_glm(), t.getNB().to_glm() });
    modelData->push_back({ t.getC().to_glm(), t.getNC().to_glm() });
  }
}
