#include "Rasterizer.h"

#include <iostream>
#include <unordered_map>
#include <chrono>

#include "glm/gtc/type_ptr.hpp"

#include "BlinnPhongShader.h"
#include "DiffuseShader.h"
#include "EmitterShader.h"
#include "LambertianShader.h"
#include "NormalShader.h"
#include "SolidShader.h"
#include "Triangle.h"

Rasterizer::ShaderProgram Rasterizer::ShaderProgram::load(const std::string &vertPath, const std::string &fragPath) {
  ShaderProgram sp;
  sp.glsl.addShader(vertPath, sivelab::GLSLObject::VERTEX_SHADER);
  sp.glsl.addShader(fragPath, sivelab::GLSLObject::FRAGMENT_SHADER);
  sp.glsl.createProgram();

  sp.projMatrixID = sp.glsl.createUniform("projMatrix");
  sp.viewMatrixID = sp.glsl.createUniform("viewMatrix");
  sp.modelMatrixID = sp.glsl.createUniform("modelMatrix");
  sp.normalMatrixID = sp.glsl.createUniform("normalMatrix");
  sp.numLightsID = sp.glsl.createUniform("numLights");
  sp.lightPositionsID = sp.glsl.createUniform("lightPositions");
  sp.lightIntensitiesID = sp.glsl.createUniform("lightIntensities");
  sp.camPosWorldID = sp.glsl.createUniform("camPosWorld");
  sp.diffuseComponentID = sp.glsl.createUniform("diffuseComponent");
  sp.specularComponentID = sp.glsl.createUniform("specularComponent");
  sp.phongExpID = sp.glsl.createUniform("phongExp");
  return sp;
}

Rasterizer::~Rasterizer() {
  clearBatches();
}

void Rasterizer::init(const std::string &shaderDir) {
  const std::string vert = shaderDir + "/vertexShader_prepForPerFragment.glsl";
  m_shaders[static_cast<int>(ShaderKind::Lambertian)] =
    ShaderProgram::load(vert, shaderDir + "/fragmentShader_lambertian.glsl");
  m_shaders[static_cast<int>(ShaderKind::BlinnPhong)] =
    ShaderProgram::load(vert, shaderDir + "/fragmentShader_blinnPhong.glsl");
  m_shaders[static_cast<int>(ShaderKind::Normal)] =
    ShaderProgram::load(vert, shaderDir + "/fragmentShader_normal.glsl");
  m_shaders[static_cast<int>(ShaderKind::Emissive)] =
    ShaderProgram::load(vert, shaderDir + "/fragmentShader_emissive.glsl");
}

void Rasterizer::clearBatches() {
  for (auto &batch : m_batches) {
    if (batch.vao != 0) glDeleteVertexArrays(1, &batch.vao);
    if (batch.vbo != 0) glDeleteBuffers(1, &batch.vbo);
  }
  m_batches.clear();
}

void Rasterizer::loadScene(const std::shared_ptr<Scene> scene, int sphereDepth) {
  clearBatches();
  this->scene = scene;

  Color bg = scene->getBgColor();
  m_bgColor = glm::vec4(static_cast<float>(bg.x()),
    static_cast<float>(bg.y()),
    static_cast<float>(bg.z()),
    1.0f);

  m_lightPositions.clear();
  m_lightIntensities.clear();
  auto lights = scene->getLightList();
  for (size_t i = 0; i < lights.size() && i < MAX_LIGHTS; i++) {
    m_lightPositions.push_back(lights[i].position.to_glm());
    m_lightIntensities.push_back(lights[i].intensity.to_glm());
  }
  if (lights.size() > MAX_LIGHTS) {
    std::cerr << "Warning: scene has " << lights.size()
              << " lights; clamping to MAX_LIGHTS (" << MAX_LIGHTS << ").\n";
  }

  std::vector<Triangle> tris;
  scene->to_triangles(tris, sphereDepth);

  // Group triangles by shader pointer so each material gets its own VAO/VBO batch
  std::unordered_map<const Shader *, std::vector<VertexData>> grouped;
  std::shared_ptr<Shader> fallback = scene->getFallbackShader();

  for (const auto &t : tris) {
    const Shader *key = t.getShader() ? t.getShader().get() : fallback.get();
    auto &verts = grouped[key];
    verts.push_back({ t.getA().to_glm(), t.getNA().to_glm() });
    verts.push_back({ t.getB().to_glm(), t.getNB().to_glm() });
    verts.push_back({ t.getC().to_glm(), t.getNC().to_glm() });
  }

  m_batches.reserve(grouped.size());
  for (auto &[shaderPtr, verts] : grouped) {
    if (verts.empty()) continue;

    RenderBatch batch;
    batch.vertexCount = static_cast<GLsizei>(verts.size());

    if (const auto *bp = dynamic_cast<const BlinnPhongShader *>(shaderPtr)) {
      batch.shaderKind = ShaderKind::BlinnPhong;
      batch.diffuseColor = bp->getDiffuse().to_glm();
      batch.specularColor = bp->getSpecular().to_glm();
      batch.phongExp = bp->getShininess();
    } else if (const auto *lamb = dynamic_cast<const LambertianShader *>(shaderPtr)) {
      batch.shaderKind = ShaderKind::Lambertian;
      batch.diffuseColor = lamb->getDiffuse().to_glm();
    } else if (const auto *diff = dynamic_cast<const DiffuseShader *>(shaderPtr)) {
      batch.shaderKind = ShaderKind::Lambertian;
      batch.diffuseColor = diff->getAlbedo().to_glm();
    } else if (const auto *solid = dynamic_cast<const SolidShader *>(shaderPtr)) {
      batch.shaderKind = ShaderKind::Lambertian;
      batch.diffuseColor = solid->getColor().to_glm();
    } else if (const auto *emitter = dynamic_cast<const EmitterShader *>(shaderPtr)) {
      batch.shaderKind = ShaderKind::Emissive;
      batch.diffuseColor = emitter->getEmission().to_glm();
    } else {
      batch.shaderKind = ShaderKind::Normal;
    }

    glGenVertexArrays(1, &batch.vao);
    glGenBuffers(1, &batch.vbo);

    glBindVertexArray(batch.vao);
    glBindBuffer(GL_ARRAY_BUFFER, batch.vbo);
    glBufferData(GL_ARRAY_BUFFER,
      static_cast<GLsizeiptr>(verts.size() * sizeof(VertexData)),
      verts.data(),
      GL_STATIC_DRAW);

    // attr 0: position
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(VertexData), reinterpret_cast<const GLvoid *>(0));
    // attr 1: normal
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(VertexData), reinterpret_cast<const GLvoid *>(sizeof(glm::vec3)));

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    m_batches.push_back(batch);
  }
}

void Rasterizer::setWireframe(bool enabled) const {
  glPolygonMode(GL_FRONT_AND_BACK, enabled ? GL_LINE : GL_FILL);
}

void Rasterizer::render(const Camera &camera, const glm::mat4 &projMatrix, const glm::mat4 &modelMatrix) const {
  glClearColor(m_bgColor.r, m_bgColor.g, m_bgColor.b, m_bgColor.a);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  glm::mat4 viewMatrix = camera.getViewMatrix();
  glm::mat4 normalMatrix = glm::transpose(glm::inverse(modelMatrix));
  glm::vec4 camPosWorld(camera.getOrigin().to_glm(), 1.0f);
  int numLights = static_cast<int>(m_lightPositions.size());

  for (const auto &batch : m_batches) {
    const ShaderProgram &sp = m_shaders[static_cast<int>(batch.shaderKind)];
    const_cast<sivelab::GLSLObject &>(sp.glsl).activate();

    glUniformMatrix4fv(sp.projMatrixID, 1, GL_FALSE, glm::value_ptr(projMatrix));
    glUniformMatrix4fv(sp.viewMatrixID, 1, GL_FALSE, glm::value_ptr(viewMatrix));
    glUniformMatrix4fv(sp.modelMatrixID, 1, GL_FALSE, glm::value_ptr(modelMatrix));
    if (sp.normalMatrixID != -1)
      glUniformMatrix4fv(sp.normalMatrixID, 1, GL_FALSE, glm::value_ptr(normalMatrix));
    if (sp.numLightsID != -1)
      glUniform1i(sp.numLightsID, numLights);
    if (sp.lightPositionsID != -1 && numLights > 0)
      glUniform3fv(sp.lightPositionsID, numLights, glm::value_ptr(m_lightPositions[0]));
    if (sp.lightIntensitiesID != -1 && numLights > 0)
      glUniform3fv(sp.lightIntensitiesID, numLights, glm::value_ptr(m_lightIntensities[0]));
    if (sp.camPosWorldID != -1)
      glUniform4fv(sp.camPosWorldID, 1, glm::value_ptr(camPosWorld));
    if (sp.diffuseComponentID != -1)
      glUniform3fv(sp.diffuseComponentID, 1, glm::value_ptr(batch.diffuseColor));
    if (sp.specularComponentID != -1)
      glUniform3fv(sp.specularComponentID, 1, glm::value_ptr(batch.specularColor));
    if (sp.phongExpID != -1)
      glUniform1f(sp.phongExpID, batch.phongExp);

    glBindVertexArray(batch.vao);
    glDrawArrays(GL_TRIANGLES, 0, batch.vertexCount);
    glBindVertexArray(0);

    const_cast<sivelab::GLSLObject &>(sp.glsl).deactivate();
  }
}

void Rasterizer::exportRT(std::string filename, int width, int height, int depth) const {
  if (!scene) {
    std::cerr << "No scene loaded, cannot export." << std::endl;
    return;
  }
  Framebuffer fb(width, height);
  std::chrono::time_point<std::chrono::high_resolution_clock> start = std::chrono::high_resolution_clock::now(), end;
  std::chrono::duration<double> elapsed;
  scene->setUseBVH(true);
  scene->render(fb, scene->getCameraList()[0].get(), depth);
  fb.exportAsPNG(filename);
  end = std::chrono::high_resolution_clock::now();
  elapsed = end - start;
  printf("Exported scene to %s (%dx%d, depth=%d) in %.2f seconds\n", filename.c_str(), width, height, depth, elapsed.count());
}
