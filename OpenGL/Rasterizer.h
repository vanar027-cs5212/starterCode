#ifndef RASTERIZER_H
#define RASTERIZER_H

#include <memory>
#include <string>
#include <vector>

#include <GL/glew.h>
#include "glm/glm.hpp"

#include "GLSL.h"
#include "Camera.h"
#include "Scene.h"

class Rasterizer {
  public:
    static constexpr int MAX_LIGHTS = 16;

    enum class ShaderKind {
      Lambertian = 0,
      BlinnPhong = 1,
      Normal = 2,
      Emissive = 3
    };

    Rasterizer() = default;
    ~Rasterizer();

    void init(const std::string &shaderDir = "shaders");
    void loadScene(const std::shared_ptr<Scene> scene, int sphereDepth = 3);
    void render(const Camera &camera,
      const glm::mat4 &projMatrix,
      const glm::mat4 &modelMatrix = glm::mat4(1.0f)) const;
    void clearBatches();

    void exportRT(std::string filename = "output.png", int width = 800, int height = 600, int depth = 1) const;

    void setWireframe(bool enabled) const;

  private:
    struct ShaderProgram {
        sivelab::GLSLObject glsl;
        GLint projMatrixID = -1;
        GLint viewMatrixID = -1;
        GLint modelMatrixID = -1;
        GLint normalMatrixID = -1;
        GLint numLightsID = -1;
        GLint lightPositionsID = -1;
        GLint lightIntensitiesID = -1;
        GLint camPosWorldID = -1;
        GLint diffuseComponentID = -1;
        GLint specularComponentID = -1;
        GLint phongExpID = -1;

        static ShaderProgram load(const std::string &vertPath, const std::string &fragPath);
    };

    struct RenderBatch {
        GLuint vao = 0;
        GLuint vbo = 0;
        GLsizei vertexCount = 0;
        ShaderKind shaderKind = ShaderKind::Normal;
        glm::vec3 diffuseColor = glm::vec3(0.8f, 0.8f, 0.8f);
        glm::vec3 specularColor = glm::vec3(1.0f, 1.0f, 1.0f);
        float phongExp = 32.0f;
    };

    ShaderProgram m_shaders[4];
    std::vector<RenderBatch> m_batches;
    glm::vec4 m_bgColor = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);
    std::vector<glm::vec3> m_lightPositions;
    std::vector<glm::vec3> m_lightIntensities;

    std::shared_ptr<Scene> scene;
};

#endif// RASTERIZER_H
