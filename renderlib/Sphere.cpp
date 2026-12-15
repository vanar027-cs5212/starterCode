#include "Sphere.h"
#include "Triangle.h"
#include <array>
#include <cmath>

bool Sphere::hit(const Ray &r, double ray_tmin, double ray_tmax, HitRecord &hitRecord) const {
  Vec3 oc = center - r.origin();
  auto a = r.direction().length_squared();
  auto h = dot(r.direction(), oc);
  auto c = oc.length_squared() - radius * radius;

  auto discriminant = h * h - a * c;
  if (discriminant < 0)
    return false;

  auto sqrtd = std::sqrt(discriminant);

  // Find the nearest root that lies in the acceptable range.
  auto root = (h - sqrtd) / a;
  if (root <= ray_tmin || ray_tmax <= root) {
    root = (h + sqrtd) / a;
    if (root <= ray_tmin || ray_tmax <= root)
      return false;
  }


  hitRecord.t = root;
  hitRecord.point = r.at(hitRecord.t);
  hitRecord.normal = (hitRecord.point - center) / radius;
  hitRecord.viewDirection = r.direction();
  hitRecord.shape = this;

  return true;
}

AABB Sphere::boundingBox() const {
  Vec3 rvec(radius, radius, radius);
  return AABB(center - rvec, center + rvec);
}

void Sphere::subdivide(const Vec3 &v0, const Vec3 &v1, const Vec3 &v2, int depth, std::vector<Triangle> &triangles) const {
  if (depth <= 0) {
    triangles.emplace_back(
      center + v0, center + v1, center + v2, v0.normalized(), v1.normalized(), v2.normalized(), shader);
    return;
  }

  Vec3 v0v1 = ((v0 + v1) * 0.5).normalized() * radius;
  Vec3 v1v2 = ((v1 + v2) * 0.5).normalized() * radius;
  Vec3 v2v0 = ((v2 + v0) * 0.5).normalized() * radius;

  subdivide(v0, v0v1, v2v0, depth - 1, triangles);
  subdivide(v0v1, v1, v1v2, depth - 1, triangles);
  subdivide(v2v0, v1v2, v2, depth - 1, triangles);
  subdivide(v0v1, v1v2, v2v0, depth - 1, triangles);
}

void Sphere::to_triangles(std::vector<Triangle> &triangles, int depth) const {
  if (depth < 0) depth = 0;

  if (depth <= 10) {
    triangles.reserve(triangles.size() + 20ULL * (1ULL << (2 * depth)));
  }

  // Base icosahedron (12 vertices, 20 equilateral faces) scaled to sphere radius
  const double phi = (1.0 + std::sqrt(5.0)) * 0.5;
  const std::array<Vec3, 12> verts = { {
    Vec3(-1.0, phi, 0.0).normalized() * radius,
    Vec3(1.0, phi, 0.0).normalized() * radius,
    Vec3(-1.0, -phi, 0.0).normalized() * radius,
    Vec3(1.0, -phi, 0.0).normalized() * radius,
    Vec3(0.0, -1.0, phi).normalized() * radius,
    Vec3(0.0, 1.0, phi).normalized() * radius,
    Vec3(0.0, -1.0, -phi).normalized() * radius,
    Vec3(0.0, 1.0, -phi).normalized() * radius,
    Vec3(phi, 0.0, -1.0).normalized() * radius,
    Vec3(phi, 0.0, 1.0).normalized() * radius,
    Vec3(-phi, 0.0, -1.0).normalized() * radius,
    Vec3(-phi, 0.0, 1.0).normalized() * radius,
  } };

  // 20 outward-facing counter-clockwise faces
  static constexpr std::array<std::array<int, 3>, 20> faces = { {
    { 0, 11, 5 },
    { 0, 5, 1 },
    { 0, 1, 7 },
    { 0, 7, 10 },
    { 0, 10, 11 },
    { 1, 5, 9 },
    { 5, 11, 4 },
    { 11, 10, 2 },
    { 10, 7, 6 },
    { 7, 1, 8 },
    { 3, 9, 4 },
    { 3, 4, 2 },
    { 3, 2, 6 },
    { 3, 6, 8 },
    { 3, 8, 9 },
    { 4, 9, 5 },
    { 2, 4, 11 },
    { 6, 2, 10 },
    { 8, 6, 7 },
    { 9, 8, 1 },
  } };

  for (const auto &f : faces) {
    subdivide(verts[f[0]], verts[f[1]], verts[f[2]], depth, triangles);
  }
}
