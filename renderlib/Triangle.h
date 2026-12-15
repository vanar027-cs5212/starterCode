#ifndef TRIANGLE_H
#define TRIANGLE_H
#include "Shape.h"

class Triangle : public Shape {
  public:
    Triangle(const Point3 &a, const Point3 &b, const Point3 &c, std::shared_ptr<Shader> shader = nullptr) : a(a), b(b), c(c), Shape(shader) {
      Vec3 fn = unit_vector(cross((b - a), (c - a)));
      na = nb = nc = fn;
    }

    Triangle(const Point3 &a, const Point3 &b, const Point3 &c, const Vec3 &na, const Vec3 &nb, const Vec3 &nc, std::shared_ptr<Shader> shader = nullptr) : a(a), b(b), c(c), na(unit_vector(na)), nb(unit_vector(nb)), nc(unit_vector(nc)), Shape(shader) {}

    bool hit(const Ray &r, double ray_tmin, double ray_tmax, HitRecord &hitRecord) const override;
    AABB boundingBox() const override;
    void to_triangles(std::vector<Triangle> &triangles, int depth = 3) const override {
      triangles.push_back(*this);
    }

    const Point3 &getA() const { return a; }
    const Point3 &getB() const { return b; }
    const Point3 &getC() const { return c; }
    const Vec3 &getNA() const { return na; }
    const Vec3 &getNB() const { return nb; }
    const Vec3 &getNC() const { return nc; }

  protected:
    // float a, b, c;
    Point3 a, b, c;
    Vec3 na, nb, nc;
};

class CramerTriangle : public Triangle {
  public:
    CramerTriangle(const Point3 &a, const Point3 &b, const Point3 &c, std::shared_ptr<Shader> shader = nullptr) : Triangle(a, b, c, shader) {}
    CramerTriangle(const Point3 &a, const Point3 &b, const Point3 &c, const Vec3 &na, const Vec3 &nb, const Vec3 &nc, std::shared_ptr<Shader> shader = nullptr) : Triangle(a, b, c, na, nb, nc, shader) {}

    bool hit(const Ray &r, double ray_tmin, double ray_tmax, HitRecord &hitRecord) const override;
};


#endif// TRIANGLE_H

