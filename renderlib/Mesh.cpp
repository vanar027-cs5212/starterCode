#include "Mesh.h"
#include "BlinnPhongShader.h"
#include "Triangle.h"
#include "BVHNode.h"
#include <algorithm>
#include <limits>

OBJMesh::OBJMesh(const std::string &filename, std::shared_ptr<Shader> defaultShader) : Shape(defaultShader) {
  std::vector<int> indexList;
  std::vector<Vec3> vertexList;

  std::cerr << "Parsing render file: " << filename << "..." << std::endl;

  ModelOBJ mOBJ;
  if (mOBJ.import(filename.c_str()))
    std::cout << "...loading successful." << std::endl;
  else {
    std::cout << "...unsuccessful! Exiting!" << std::endl;
    exit(EXIT_FAILURE);
  }

  std::cout << "Number of meshes contained within OBJ: " << mOBJ.getNumberOfMeshes() << std::endl;
  std::cout << "Number of triangles contained within OBJ: " << mOBJ.getNumberOfTriangles() << std::endl;

  const ModelOBJ::Mesh *pMesh = 0;
  const ModelOBJ::Material *pMaterial = 0;
  const ModelOBJ::Vertex *pVertices = 0;

  m_triangles.reserve(mOBJ.getNumberOfTriangles());

  double inf = std::numeric_limits<double>::infinity();
  Point3 minPt(inf, inf, inf);
  Point3 maxPt(-inf, -inf, -inf);
  bool hasVerts = false;

  const int *idxBuffer = mOBJ.getIndexBuffer();
  for (int mIdx = 0; mIdx < mOBJ.getNumberOfMeshes(); mIdx++) {


    pMesh = &mOBJ.getMesh(mIdx);
    pMaterial = pMesh->pMaterial;
    pVertices = mOBJ.getVertexBuffer();

    // We use a BlinnPhong shader here because the materials within
    // the OBJ file provide diffuse, specular and phong (shininess)
    // components.
    std::shared_ptr<Shader> shaderPtr = nullptr;
    if (pMaterial) {
      Color bpDiffuse(pMaterial->diffuse[0], pMaterial->diffuse[1], pMaterial->diffuse[2]), bpSpecular(pMaterial->specular[0], pMaterial->specular[1], pMaterial->specular[2]);
      shaderPtr = std::make_shared<BlinnPhongShader>(bpDiffuse, bpSpecular, pMaterial->shininess);
    } else {
      shaderPtr = defaultShader;
    }

    for (int i = pMesh->startIndex; i < (pMesh->startIndex + pMesh->triangleCount * 3); i += 3) {
      ModelOBJ::Vertex v0, v1, v2;
      v0 = pVertices[idxBuffer[i]];
      v1 = pVertices[idxBuffer[i + 1]];
      v2 = pVertices[idxBuffer[i + 2]];

      // Update the estimate of the bounding box based on the most recent triangle
      Vec3 ptA(v0.position[0], v0.position[1], v0.position[2]);
      Vec3 ptB(v1.position[0], v1.position[1], v1.position[2]);
      Vec3 ptC(v2.position[0], v2.position[1], v2.position[2]);

      // Normals
      Vec3 nA(v0.normal[0], v0.normal[1], v0.normal[2]);
      Vec3 nB(v1.normal[0], v1.normal[1], v1.normal[2]);
      Vec3 nC(v2.normal[0], v2.normal[1], v2.normal[2]);

      for (const Vec3 &pt : { ptA, ptB, ptC }) {
        minPt[0] = std::min(minPt[0], pt.x());
        minPt[1] = std::min(minPt[1], pt.y());
        minPt[2] = std::min(minPt[2], pt.z());
        maxPt[0] = std::max(maxPt[0], pt.x());
        maxPt[1] = std::max(maxPt[1], pt.y());
        maxPt[2] = std::max(maxPt[2], pt.z());
      }
      hasVerts = true;

      m_triangles.emplace_back(ptA, ptB, ptC, nA, nB, nC, shaderPtr);
    }
  }
  if (hasVerts) {
    m_bbox = AABB(minPt, maxPt);
  }
}

void OBJMesh::ensureBVH() const {
  std::call_once(m_bvhOnce, [this]() {
    if (m_triangles.empty()) return;
    std::vector<std::shared_ptr<Shape>> triPtrs;
    triPtrs.reserve(m_triangles.size());
    for (const auto &t : m_triangles) {
      triPtrs.push_back(std::make_shared<Triangle>(t));
    }
    m_modelRoot = std::make_shared<BVHNode>(triPtrs);
  });
}

bool OBJMesh::hit(const Ray &r, double t_min, double t_max, HitRecord &hitRecord) const {
  ensureBVH();
  return m_modelRoot ? m_modelRoot->hit(r, t_min, t_max, hitRecord) : false;
}

AABB OBJMesh::boundingBox() const {
  return m_bbox;
}

void OBJMesh::to_triangles(std::vector<Triangle> &triangles, int depth) const {
  triangles.insert(triangles.end(), m_triangles.begin(), m_triangles.end());
}
