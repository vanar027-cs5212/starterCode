#ifndef OBJMESH_H
#define OBJMESH_H

#include "model_obj.h"
#include "Shape.h"

class OBJMesh : public Shape {
  public:
    OBJMesh(const std::string &filename, std::shared_ptr<Shader> defaultShader);

    bool hit(const Ray &r, double t_min, double t_max, HitRecord &hitRecord) const override;
    AABB boundingBox() const override;
    void to_triangles(std::vector<Triangle> &triangles, int depth) const override;

  private:
    std::shared_ptr<Shape> m_modelRoot = nullptr;
};

#endif// OBJMESH_H
