#ifndef AABB_H
#define AABB_H

#include <algorithm>
#include <cmath>
#include "Ray.h"
#include "Vec3.h"

class AABB {
  public:
    Point3 minPt;
    Point3 maxPt;

    AABB() = default;

    AABB(const Point3 &a, const Point3 &b) {
      minPt = Point3(std::min(a.x(), b.x()), std::min(a.y(), b.y()), std::min(a.z(), b.z()));
      maxPt = Point3(std::max(a.x(), b.x()), std::max(a.y(), b.y()), std::max(a.z(), b.z()));
      padToMinimums();
    }

    AABB(const AABB &box0, const AABB &box1) {
      minPt = Point3(
        std::min(box0.minPt.x(), box1.minPt.x()),
        std::min(box0.minPt.y(), box1.minPt.y()),
        std::min(box0.minPt.z(), box1.minPt.z()));
      maxPt = Point3(
        std::max(box0.maxPt.x(), box1.maxPt.x()),
        std::max(box0.maxPt.y(), box1.maxPt.y()),
        std::max(box0.maxPt.z(), box1.maxPt.z()));
    }

    Point3 centroid() const {
      return 0.5 * (minPt + maxPt);
    }

    int longestAxis() const {
      double dx = maxPt.x() - minPt.x();
      double dy = maxPt.y() - minPt.y();
      double dz = maxPt.z() - minPt.z();
      if (dx > dy) return dx > dz ? 0 : 2;
      return dy > dz ? 1 : 2;
    }

    bool hit(const Ray &r, double t_min, double t_max) const {
      const Point3 &orig = r.origin();
      const Vec3 &dir = r.direction();

      for (int axis = 0; axis < 3; ++axis) {
        double invD = 1.0 / dir[axis];
        double t0 = (minPt[axis] - orig[axis]) * invD;
        double t1 = (maxPt[axis] - orig[axis]) * invD;

        if (invD < 0.0) std::swap(t0, t1);

        if (t0 > t_min) t_min = t0;
        if (t1 < t_max) t_max = t1;

        if (t_max <= t_min) return false;
      }
      return true;
    }

  private:
    // Make sure boxes have a minimum size > 0
    void padToMinimums() {
      constexpr double delta = 1e-4;
      for (int axis = 0; axis < 3; axis++) {
        if (maxPt[axis] - minPt[axis] < delta) {
          minPt[axis] -= delta * 0.5;
          maxPt[axis] += delta * 0.5;
        }
      }
    }
};

#endif// AABB_H
