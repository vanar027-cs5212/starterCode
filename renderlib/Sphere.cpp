#include "Sphere.h"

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

