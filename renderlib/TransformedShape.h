#ifndef TRANSFORMEDSHAPE_H
#define TRANSFORMEDSHAPE_H

#include <limits>
#include <memory>
#include <vector>

#include "glm/glm.hpp"
#include "Shape.h"
#include "Triangle.h"

class TransformedShape : public Shape {
  public:
    TransformedShape(std::shared_ptr<Shape> child, const glm::mat4 &xform)
      : Shape(child ? child->getShader() : nullptr),
        m_child(std::move(child)),
        m_xform(xform),
        m_invXForm(glm::inverse(xform)),
        m_normalMatrix(glm::transpose(glm::inverse(glm::mat3(xform)))) {
      if (!m_child) return;

      AABB localBox = m_child->boundingBox();
      glm::vec3 bmin(std::numeric_limits<float>::max());
      glm::vec3 bmax(std::numeric_limits<float>::lowest());

      for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
          for (int k = 0; k < 2; ++k) {
            glm::vec4 corner(
              i ? localBox.maxPt.x() : localBox.minPt.x(),
              j ? localBox.maxPt.y() : localBox.minPt.y(),
              k ? localBox.maxPt.z() : localBox.minPt.z(),
              1.0f);
            glm::vec3 worldCorner = glm::vec3(m_xform * corner);
            bmin = glm::min(bmin, worldCorner);
            bmax = glm::max(bmax, worldCorner);
          }
        }
      }
      m_worldBox = AABB(Vec3::from_glm(bmin), Vec3::from_glm(bmax));
    }

    bool hit(const Ray &r, double t_min, double t_max, HitRecord &hitRecord) const override {
      if (!m_child) return false;

      // Transform ray into local space without normalizing direction so t stays in world units
      glm::vec3 localOrig = glm::vec3(m_invXForm * glm::vec4(r.origin().to_glm(), 1.0f));
      glm::vec3 localDir = glm::vec3(m_invXForm * glm::vec4(r.direction().to_glm(), 0.0f));
      Ray localRay(Vec3::from_glm(localOrig), Vec3::from_glm(localDir));

      if (!m_child->hit(localRay, t_min, t_max, hitRecord)) {
        return false;
      }

      hitRecord.point = Vec3::from_glm(glm::vec3(m_xform * glm::vec4(hitRecord.point.to_glm(), 1.0f)));
      hitRecord.normal = Vec3::from_glm(glm::normalize(m_normalMatrix * hitRecord.normal.to_glm()));
      hitRecord.viewDirection = r.direction();
      return true;
    }

    AABB boundingBox() const override { return m_worldBox; }

    void to_triangles(std::vector<Triangle> &triangles, int depth = 3) const override {
      if (!m_child) return;

      std::vector<Triangle> localTris;
      m_child->to_triangles(localTris, depth);
      triangles.reserve(triangles.size() + localTris.size());

      for (const auto &t : localTris) {
        Point3 a = Point3::from_glm(glm::vec3(m_xform * glm::vec4(t.getA().to_glm(), 1.0f)));
        Point3 b = Point3::from_glm(glm::vec3(m_xform * glm::vec4(t.getB().to_glm(), 1.0f)));
        Point3 c = Point3::from_glm(glm::vec3(m_xform * glm::vec4(t.getC().to_glm(), 1.0f)));
        Vec3 na = Vec3::from_glm(glm::normalize(m_normalMatrix * t.getNA().to_glm()));
        Vec3 nb = Vec3::from_glm(glm::normalize(m_normalMatrix * t.getNB().to_glm()));
        Vec3 nc = Vec3::from_glm(glm::normalize(m_normalMatrix * t.getNC().to_glm()));
        triangles.push_back(Triangle(a, b, c, na, nb, nc, t.getShader()));
      }
    }

  private:
    std::shared_ptr<Shape> m_child;
    glm::mat4 m_xform;
    glm::mat4 m_invXForm;
    glm::mat3 m_normalMatrix;
    AABB m_worldBox;
};

#endif// TRANSFORMEDSHAPE_H
