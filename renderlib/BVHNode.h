#ifndef BVHNODE_H
#define BVHNODE_H

#include <memory>
#include <vector>
#include "Shape.h"
#include "AABB.h"

class BVHNode : public Shape {
  public:
    BVHNode(std::vector<std::shared_ptr<Shape>> &objects, size_t start, size_t end);
    explicit BVHNode(std::vector<std::shared_ptr<Shape>> objects);

    bool hit(const Ray &r, double t_min, double t_max, HitRecord &hitRecord) const override;
    AABB boundingBox() const override;
    void to_triangles(std::vector<Triangle> &triangles, int depth) const override;

  private:
    std::shared_ptr<Shape> left = nullptr;
    std::shared_ptr<Shape> right = nullptr;
    AABB box;
};

#endif// BVHNODE_H
