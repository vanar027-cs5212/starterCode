#include "BVHNode.h"
#include <algorithm>

BVHNode::BVHNode(std::vector<std::shared_ptr<Shape>> objects)
  : BVHNode(objects, 0, objects.size()) {}

BVHNode::BVHNode(std::vector<std::shared_ptr<Shape>> &objects, size_t start, size_t end)
  : Shape(nullptr) {
  size_t shapeCount = end - start;
  if (shapeCount == 0) return;

  if (shapeCount == 1) {
    left = objects[start];
    right = nullptr;
    box = left->boundingBox();
    return;
  }

  if (shapeCount == 2) {
    left = objects[start];
    right = objects[start + 1];
    box = AABB(left->boundingBox(), right->boundingBox());
    return;
  }

  // Merge all bounding boxes to find the longest axis
  AABB bounds = objects[start]->boundingBox();
  for (size_t i = start + 1; i < end; i++) {
    bounds = AABB(bounds, objects[i]->boundingBox());
  }
  int axis = bounds.longestAxis();

  auto comparator = [axis](const std::shared_ptr<Shape> &a, const std::shared_ptr<Shape> &b) {
    return a->boundingBox().centroid()[axis] < b->boundingBox().centroid()[axis];
  };

  size_t mid = start + shapeCount / 2;
  std::nth_element(objects.begin() + start, objects.begin() + mid, objects.begin() + end, comparator);

  left = std::make_shared<BVHNode>(objects, start, mid);
  right = std::make_shared<BVHNode>(objects, mid, end);
  box = AABB(left->boundingBox(), right->boundingBox());
}

bool BVHNode::hit(const Ray &r, double t_min, double t_max, HitRecord &hitRecord) const {
  if (!box.hit(r, t_min, t_max)) {
    return false;
  }

  bool hitLeft = left && left->hit(r, t_min, t_max, hitRecord);
  bool hitRight = right && right->hit(r, t_min, hitLeft ? hitRecord.t : t_max, hitRecord);

  return hitLeft || hitRight;
}

AABB BVHNode::boundingBox() const {
  return box;
}

void BVHNode::to_triangles(std::vector<Triangle> &triangles, int depth) const {
  if (left) left->to_triangles(triangles, depth);
  if (right) right->to_triangles(triangles, depth);
}
