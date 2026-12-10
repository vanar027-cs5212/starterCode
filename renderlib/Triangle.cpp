#include "Triangle.h"
#include <algorithm>
#include <cmath>


bool Triangle::hit(const Ray &r, double ray_tmin, double ray_tmax, HitRecord &hitRecord) const {
  constexpr double EPSILON = 1e-8;

  Vec3 edge1 = b - a;
  Vec3 edge2 = c - a;

  Vec3 pvec = cross(r.direction(), edge2);
  double det = dot(edge1, pvec);

  // Ray is parallel to the triangle plane (use det < EPSILON for backface culling)
  if (std::fabs(det) < EPSILON)
    return false;

  double inv_det = 1.0 / det;

  // Calculate beta (barycentric weight for vertex b)
  Vec3 tvec = r.origin() - a;
  double beta = dot(tvec, pvec) * inv_det;
  if (beta < 0.0 || beta > 1.0)
    return false;

  // Calculate gamma (barycentric weight for vertex c)
  Vec3 qvec = cross(tvec, edge1);
  double gamma = dot(r.direction(), qvec) * inv_det;
  if (gamma < 0.0 || beta + gamma > 1.0)
    return false;

  // Calculate ray parameter t
  double t = dot(edge2, qvec) * inv_det;
  if (t < ray_tmin || t > ray_tmax)
    return false;

  double alpha = 1.0 - beta - gamma;

  // Set the hit record
  hitRecord.t = t;
  hitRecord.point = r.at(t);
  hitRecord.normal = unit_vector(alpha * na + beta * nb + gamma * nc);
  hitRecord.viewDirection = r.direction();
  hitRecord.shape = this;

  return true;
};

AABB Triangle::boundingBox() const {
  Point3 minPt(
    std::min({ a.x(), b.x(), c.x() }),
    std::min({ a.y(), b.y(), c.y() }),
    std::min({ a.z(), b.z(), c.z() }));
  Point3 maxPt(
    std::max({ a.x(), b.x(), c.x() }),
    std::max({ a.y(), b.y(), c.y() }),
    std::max({ a.z(), b.z(), c.z() }));
  return AABB(minPt, maxPt);
}

bool CramerTriangle::hit(const Ray &r, double ray_tmin, double ray_tmax, HitRecord &hitRecord) const {
  /** keeping this for posterity  */
  // ⃗p = ⃗a + β(⃗b −⃗a) + γ(⃗c −⃗a)
  // ⃗p(α, β, γ) = α⃗a + β⃗b + γ⃗c
  // Using the Cramer's rule method for ray-triangle intersection
  // Set up all the necessary variables
  float _a = a.x() - b.x(),
        _b = a.y() - b.y(),
        _c = a.z() - b.z(),
        _d = a.x() - c.x(),
        _e = a.y() - c.y(),
        _f = a.z() - c.z(),
        _g = r.direction().x(),
        _h = r.direction().y(),
        _i = r.direction().z(),
        _j = a.x() - r.origin().x(),
        _k = a.y() - r.origin().y(),
        _l = a.z() - r.origin().z();
  // Combine units
  float _eihf = _e * _i - _h * _f,
        _gfdi = _g * _f - _d * _i,
        _dheg = _d * _h - _e * _g,
        _akjb = _a * _k - _j * _b,
        _jcal = _j * _c - _a * _l,
        _blkc = _b * _l - _k * _c;

  // Calculate the determinant
  float M = (_a * _eihf) + (_b * _gfdi) + (_c * _dheg);
  if (std::fabs(M) < 1e-8f)
    return false;

  // Calculate ray parameter & ensure it's in range
  float t = -(_f * _akjb + _e * _jcal + _d * _blkc) / M;
  if (t < ray_tmin || t > ray_tmax)
    return false;

  // Calculate barycentric coordinates & ensure they're in range
  // Calculate gamma
  float gamma = (_i * _akjb + _h * _jcal + _g * _blkc) / M;
  if (gamma < 0.0f || gamma > 1.0f)
    return false;

  // Calculate beta
  float beta = (_j * _eihf + _k * _gfdi + _l * _dheg) / M;
  if (beta < 0.0f || beta > 1.0f - gamma)
    return false;


  float alpha = 1.0f - beta - gamma;

  // Set the hit record
  hitRecord.point = r.at(t);
  hitRecord.normal = unit_vector(alpha * na + beta * nb + gamma * nc);
  hitRecord.t = t;
  hitRecord.viewDirection = r.direction();
  hitRecord.shape = this;

  return true;
};


