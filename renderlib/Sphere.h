#ifndef SPHERE_H
#define SPHERE_H

#include "Shape.h"

class Sphere : public Shape {
  public:
    Sphere(const Point3 &center, double radius) : center(center), radius(radius), Shape(nullptr) {};
    Sphere(const Point3 &center, double radius, std::shared_ptr<Shader> shader) : center(center), radius(radius), Shape(shader) {};

    bool hit(const Ray &r, double ray_tmin, double ray_tmax, HitRecord &hitRecord) const override;
    AABB boundingBox() const override;
    void to_triangles(std::vector<Triangle> &triangles, int depth = 3) const override;

  public:
    Point3 center;
    double radius;

  private:
    void subdivide(const Vec3 &v0, const Vec3 &v1, const Vec3 &v2, int depth, std::vector<Triangle> &triangles) const;
};

#endif// SPHERE_H
