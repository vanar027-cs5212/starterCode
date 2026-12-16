#ifndef SCENELOADER_H
#define SCENELOADER_H

#include <cmath>
#include <filesystem>
#include <iostream>
#include <memory>
#include <unordered_map>
#include "ISceneLoader.h"
#include "Scene.h"
#include "Camera.h"
#include "Mesh.h"
#include "Sphere.h"
#include "Triangle.h"
#include "LambertianShader.h"
#include "BlinnPhongShader.h"
#include "MirrorShader.h"
#include "DiffuseShader.h"
#include "EmitterShader.h"
#include "NormalShader.h"
#include "SolidShader.h"
#include "TransformedShape.h"

class SceneLoader : public ISceneLoader {
  private:
    std::shared_ptr<Scene> m_targetScene;// Reference to the external scene
    int m_pixelWidth;
    int m_pixelHeight;
    std::string m_basePath;
    std::unordered_map<std::string, std::shared_ptr<Shader>> m_shaders;

  public:
    // The caller provides the scene to be filled and target framebuffer dimensions
    SceneLoader(std::shared_ptr<Scene> sceneToPopulate, int pixelWidth = 1000, int pixelHeight = 1000, const std::string &basePath = "")
      : m_targetScene(sceneToPopulate),
        m_pixelWidth(pixelWidth),
        m_pixelHeight(pixelHeight),
        m_basePath(basePath),
        numShaders(0),
        numTextures(0) {}

    void reserveCameras(size_t count) override { m_targetScene->cameras.reserve(count); }

    void reserveLights(size_t count) override { m_targetScene->lights.reserve(count); }

    void reserveShapes(size_t count) override { m_targetScene->shapes.reserve(count); }

    void reserveShaders(size_t count) override {
      numShaders = static_cast<int>(count);
      m_shaders.reserve(count);
    }

    void reserveTextures(size_t count) override { numTextures = static_cast<int>(count); }

    void setSceneParams(const SceneParams &sparams) override {
      printf("Setting scene params.\n");
      m_targetScene->setBgColor(Color(sparams.bgColor.x, sparams.bgColor.y, sparams.bgColor.z));
    }

    void addCamera(const std::string &name, const std::string &type, const ISceneLoader::vec &pos, const ISceneLoader::vec &viewDir, float focalLength, float imagePlaneWidth) override {
      printf("Creating camera: %s, type: %s\n", name.c_str(), type.c_str());

      Point3 origin(pos.x, pos.y, pos.z);
      Vec3 dir(viewDir.x, viewDir.y, viewDir.z);
      Vec3 W = unit_vector(-dir);
      Vec3 up(0.0, 1.0, 0.0);
      if (std::fabs(dot(W, up)) > 0.999) {
        up = Vec3(0.0, 0.0, 1.0);
      }
      Vec3 U = unit_vector(cross(up, W));
      Vec3 V = cross(W, U);

      std::shared_ptr<Camera> cam;
      if (type == "orthographic") {
        cam = std::make_shared<OrthographicCamera>(
          origin, U, V, W, m_pixelWidth, m_pixelHeight, imagePlaneWidth);
      } else {
        cam = std::make_shared<PerspectiveCamera>(
          origin, U, V, W, m_pixelWidth, m_pixelHeight, imagePlaneWidth, focalLength);
      }
      m_targetScene->addCamera(cam);
    }

    void addPointLight(const ISceneLoader::vec &pos,
      const ISceneLoader::vec &intensity) override {
      // printf("Creating point light.\n");
      PointLight light(
        Point3(pos.x, pos.y, pos.z),
        Color(intensity.x, intensity.y, intensity.z));
      m_targetScene->addLight(light);
    }

    void addAreaLight(const ISceneLoader::vec &pos,
      const ISceneLoader::vec &color,
      const ISceneLoader::vec &normal,
      float width,
      float length) override {
      printf("Creating area light (approximated as point light).\n");
      PointLight light(
        Point3(pos.x, pos.y, pos.z),
        Color(color.x, color.y, color.z));
      m_targetScene->addLight(light);
    }

    void addShader(const ISceneLoader::ShaderDesc &shaderDesc) override {
      printf("Creating shader: name=%s, type=%s\n", shaderDesc.name.c_str(), shaderDesc.type.c_str());

      Color diffuse(shaderDesc.diffuse.data.x, shaderDesc.diffuse.data.y, shaderDesc.diffuse.data.z);
      Color specular(shaderDesc.specular.data.x, shaderDesc.specular.data.y, shaderDesc.specular.data.z);

      std::shared_ptr<Shader> shader = nullptr;
      if (shaderDesc.type == "Lambertian") {
        shader = std::make_shared<LambertianShader>(diffuse);
      } else if (shaderDesc.type == "Diffuse") {
        shader = std::make_shared<DiffuseShader>(diffuse);
      } else if (shaderDesc.type == "BlinnPhong" || shaderDesc.type == "Phong" || shaderDesc.type == "BlinnPhongMirrored") {
        shader = std::make_shared<BlinnPhongShader>(diffuse, specular, shaderDesc.phongExp);
      } else if (shaderDesc.type == "Mirror") {
        shader = std::make_shared<MirrorShader>();
      } else if (shaderDesc.type == "Metal") {
        // shader = std::make_shared<MirrorShader>();
        shader = std::make_shared<BlinnPhongShader>(diffuse, diffuse, 64.0f);
      } else if (shaderDesc.type == "Normal") {
        shader = std::make_shared<NormalShader>();
      } else if (shaderDesc.type == "Solid") {
        shader = std::make_shared<SolidShader>(diffuse);
      } else if (shaderDesc.type == "Emitter") {
        Color emission(shaderDesc.emission.data.x, shaderDesc.emission.data.y, shaderDesc.emission.data.z);
        shader = std::make_shared<EmitterShader>(emission);
      } else {
        printf("Unsupported shader type '%s', falling back to LambertianShader.\n", shaderDesc.type.c_str());
        shader = std::make_shared<LambertianShader>(diffuse);
      }

      m_shaders[shaderDesc.name] = shader;
    }

    void addShape(const ISceneLoader::ShapeDesc &shapeDesc) override {
      // printf("Creating shape: name=%s, type=%s\n", shapeDesc.name.c_str(), shapeDesc.type.c_str());

      std::shared_ptr<Shader> shader = nullptr;
      auto it = m_shaders.find(shapeDesc.shaderNameReference);
      if (it != m_shaders.end()) {
        shader = it->second;
      }

      auto addXFormed = [&](const std::shared_ptr<Shape> &child) { m_targetScene->addShape(shapeDesc.hasXForm ? std::make_shared<TransformedShape>(child, shapeDesc.localXForm) : child); };

      if (shapeDesc.type == "sphere") {
        Point3 center(shapeDesc.center.x, shapeDesc.center.y, shapeDesc.center.z);
        addXFormed(std::make_shared<Sphere>(center, shapeDesc.radius, shader));
      } else if (shapeDesc.type == "triangle") {
        Point3 v0(shapeDesc.v0.x, shapeDesc.v0.y, shapeDesc.v0.z);
        Point3 v1(shapeDesc.v1.x, shapeDesc.v1.y, shapeDesc.v1.z);
        Point3 v2(shapeDesc.v2.x, shapeDesc.v2.y, shapeDesc.v2.z);
        addXFormed(std::make_shared<Triangle>(v0, v1, v2, shader));
      } else if (shapeDesc.type == "box") {
        Point3 mn(shapeDesc.minPt.x, shapeDesc.minPt.y, shapeDesc.minPt.z);
        Point3 mx(shapeDesc.maxPt.x, shapeDesc.maxPt.y, shapeDesc.maxPt.z);

        Point3 p000(mn.x(), mn.y(), mn.z());
        Point3 p100(mx.x(), mn.y(), mn.z());
        Point3 p110(mx.x(), mx.y(), mn.z());
        Point3 p010(mn.x(), mx.y(), mn.z());
        Point3 p001(mn.x(), mn.y(), mx.z());
        Point3 p101(mx.x(), mn.y(), mx.z());
        Point3 p111(mx.x(), mx.y(), mx.z());
        Point3 p011(mn.x(), mx.y(), mx.z());

        // Front (+Z)
        addXFormed(std::make_shared<Triangle>(p001, p101, p111, shader));
        addXFormed(std::make_shared<Triangle>(p001, p111, p011, shader));
        // Back (-Z)
        addXFormed(std::make_shared<Triangle>(p100, p000, p010, shader));
        addXFormed(std::make_shared<Triangle>(p100, p010, p110, shader));
        // Left (-X)
        addXFormed(std::make_shared<Triangle>(p000, p001, p011, shader));
        addXFormed(std::make_shared<Triangle>(p000, p011, p010, shader));
        // Right (+X)
        addXFormed(std::make_shared<Triangle>(p101, p100, p110, shader));
        addXFormed(std::make_shared<Triangle>(p101, p110, p111, shader));
        // Top (+Y)
        addXFormed(std::make_shared<Triangle>(p011, p111, p110, shader));
        addXFormed(std::make_shared<Triangle>(p011, p110, p010, shader));
        // Bottom (-Y)
        addXFormed(std::make_shared<Triangle>(p000, p100, p101, shader));
        addXFormed(std::make_shared<Triangle>(p000, p101, p001, shader));
      } else if (shapeDesc.type == "mesh") {
        std::filesystem::path meshPath(shapeDesc.meshFilePath);
        if (meshPath.is_relative() && !m_basePath.empty()) {
          meshPath = std::filesystem::path(m_basePath) / meshPath;
        }
        std::shared_ptr<Shader> defaultShader = shader ? shader : std::make_shared<NormalShader>();
        addXFormed(std::make_shared<OBJMesh>(meshPath.string(), defaultShader));
      } else {
        printf("Unsupported shape type: %s\n", shapeDesc.type.c_str());
      }
    }

    void addTexture(const std::string &type, const std::string &name, const std::string &sourceFile) override {
      printf("Creating texture: type=%s, name=%s, sourceFile=%s\n", type.c_str(), name.c_str(), sourceFile.c_str());
    }

  public:
    int numShaders;
    int numTextures;
};

#endif// SCENELOADER_H
