#include "Mesh.h"
#include "BlinnPhongShader.h"
#include "Triangle.h"
#include "BVHNode.h"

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
  std::vector<std::shared_ptr<Shape>> triList;// list of triangles in a mesh

  // Create a vector of BVH Nodes... each triangle Mesh within the OBJ
  // will become a BVH itself.  We can then use the list of BVH's to
  // construct a BVH.  There may be better ways to do this, but this was easy
  // and works reasonably well.
  std::vector<std::shared_ptr<Shape>> bvhNodeList;

  const int *idxBuffer = mOBJ.getIndexBuffer();
  for (int mIdx = 0; mIdx < mOBJ.getNumberOfMeshes(); mIdx++) {

    // Clear the triangle list for each mesh so we can keep adding
    // separate BVHs for the different meshes that exist.
    triList.clear();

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

      // m_bbox.update(ptA);
      // m_bbox.update(ptB);
      // m_bbox.update(ptC);

      // My Triangles take a normal vector specified at each vertex, hence
      // the 3 extra Vec3s that are supplied to the constructor.
      auto tPtr = std::make_shared<Triangle>(ptA, ptB, ptC, nA, nB, nC, shaderPtr);

      // Add the triangle to the mesh's triangle list
      triList.push_back(tPtr);
    }

    // Add the triangle list from the mesh as a BVH to our list of BVHs for
    // the entire model
    if (!triList.empty())
      bvhNodeList.push_back(std::make_shared<BVHNode>(triList));
  }


  // Finally, create one BVH for all the BVH's in the list
  if (!bvhNodeList.empty())
    m_modelRoot = std::make_shared<BVHNode>(bvhNodeList);
}


bool OBJMesh::hit(const Ray &r, double t_min, double t_max, HitRecord &hitRecord) const {
  return m_modelRoot ? m_modelRoot->hit(r, t_min, t_max, hitRecord) : false;
}

AABB OBJMesh::boundingBox() const {
  return m_modelRoot ? m_modelRoot->boundingBox() : AABB();
}

void OBJMesh::to_triangles(std::vector<Triangle> &triangles, int depth) const {
  if (m_modelRoot) m_modelRoot->to_triangles(triangles, depth);
}
