#ifndef CAMERA_H
#define CAMERA_H

#include "Ray.h"
#include "Framebuffer.h"
#include "glm/gtc/matrix_transform.hpp"

class Camera {
  public:
    Camera(const Point3 &origin, const Vec3 &U, const Vec3 &V, const Vec3 &W, int pixel_width, int pixel_height, float viewport_width);
    Camera(const Point3 &origin, const Vec3 &U, const Vec3 &V, const Vec3 &W, int pixel_width, int pixel_height);
    Camera(const Point3 &origin, const Vec3 &U, const Vec3 &V, const Vec3 &W);
    Camera(const Point3 &origin, int pixel_width, int pixel_height, float viewport_width);
    Camera(int pixel_width, int pixel_height, float viewport_width);
    Camera(int pixel_width, int pixel_height);
    Camera();
    // virtual ~Camera();

    virtual Ray generateRay(float x, float y) const = 0;

    Point3 getOrigin() const { return pos; }
    Vec3 getU() const { return U; };
    Vec3 getV() const { return V; };
    Vec3 getW() const { return W; };
    int getPixelWidth() const { return pixel_width; };
    int getPixelHeight() const { return pixel_height; };
    float getViewportWidth() const { return viewport_width; };
    float getViewportHeight() const { return viewport_height; };
    float getLeftBound() const { return left; };
    float getRightBound() const { return right; };
    float getTopBound() const { return top; };
    float getBottomBound() const { return bottom; };

    Camera *setOrigin(const Point3 &new_origin);
    Camera *setU(const Vec3 &new_U);
    Camera *setV(const Vec3 &new_V);
    Camera *setW(const Vec3 &new_W);
    Camera *setPixelWidth(int new_pixel_width);
    Camera *setPixelHeight(int new_pixel_height);
    Camera *setViewportWidth(float new_viewport_width);
    Camera *setViewportHeight(float new_viewport_height);

    // OpenGL support
    virtual glm::mat4 getProjectionMatrix(float nearPlane = 0.1f, float farPlane = 100.0f) const = 0;
    glm::mat4 getViewMatrix() const;
    void adjustPosition(int direction, const Vec3 &axis, float amount);
    void adjustRotation(int direction, const Vec3 &axis, float amount);
    void adjustOrbit(const Point3 &pivot, int direction, const Vec3 &axis, float amount);


  protected:
    Vec3 pos;
    Vec3 U, V, W;
    int pixel_width, pixel_height;
    float viewport_width, viewport_height;
    float left, right, top, bottom;

  private:
    void calcImplicits(bool calcHeight = true) {
      if (calcHeight)
        viewport_height = viewport_width * pixel_height / pixel_width;
      else
        viewport_width = viewport_height * pixel_width / pixel_height;
      left = -viewport_width / 2.0f;
      right = viewport_width / 2.0f;
      top = viewport_height / 2.0f;
      bottom = -viewport_height / 2.0f;
    }
};

class PerspectiveCamera : public Camera {
  public:
    PerspectiveCamera(const Point3 &origin, const Vec3 &U, const Vec3 &V, const Vec3 &W, int pixel_width, int pixel_height, float viewport_width, float focal_length);
    PerspectiveCamera(const Point3 &origin, const Vec3 &U, const Vec3 &V, const Vec3 &W, int pixel_width, int pixel_height, float viewport_width);
    PerspectiveCamera(const Point3 &origin, const Vec3 &U, const Vec3 &V, const Vec3 &W, int pixel_width, int pixel_height);
    PerspectiveCamera(const Point3 &origin, int pixel_width, int pixel_height, float viewport_width, float focal_length);
    PerspectiveCamera(int pixel_width, int pixel_height, float viewport_width, float focal_length);
    PerspectiveCamera(int pixel_width, int pixel_height, float viewport_width);
    PerspectiveCamera(int pixel_width, int pixel_height);
    PerspectiveCamera();
    // ~PerspectiveCamera();

    float getFocalLength() const { return focal_length; };

    PerspectiveCamera setFocalLength(float new_focal_length);

    Ray generateRay(float x, float y) const override;

    void visualizeRays(const Framebuffer &fb);

    glm::mat4 getProjectionMatrix(float nearPlane = 0.1f, float farPlane = 100.0f) const override;


  protected:
    float focal_length;
};

class OrthographicCamera : public Camera {
  public:
    OrthographicCamera(const Point3 &origin, const Vec3 &U, const Vec3 &V, const Vec3 &W, int pixel_width, int pixel_height, float viewport_width);
    OrthographicCamera(const Point3 &origin, const Vec3 &U, const Vec3 &V, const Vec3 &W, int pixel_width, int pixel_height);
    OrthographicCamera(const Point3 &origin, const Vec3 &U, const Vec3 &V, const Vec3 &W);
    OrthographicCamera(const Point3 &origin, int pixel_width, int pixel_height, float viewport_width);
    OrthographicCamera(int pixel_width, int pixel_height, float viewport_width);
    OrthographicCamera(int pixel_width, int pixel_height);
    OrthographicCamera();
    // ~OrthographicCamera();

    Ray generateRay(float x, float y) const override;
    glm::mat4 getProjectionMatrix(float nearPlane = 0.1f, float farPlane = 100.0f) const override;
};


#endif// CAMERA_H
