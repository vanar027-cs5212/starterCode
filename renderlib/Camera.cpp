#include "Camera.h"
#include "Color.h"
#define DEFAULT_PIXEL_WIDTH 1000
#define DEFAULT_PIXEL_HEIGHT 1000
#define DEFAULT_VIEWPORT_WIDTH 1.0f
#define DEFAULT_FOCAL_LENGTH 1.0f

Camera::Camera(const Point3 &origin, const Vec3 &U, const Vec3 &V, const Vec3 &W, int pixel_width, int pixel_height, float viewport_width) : pos(origin), U(U), V(V), W(W), pixel_width(pixel_width), pixel_height(pixel_height), viewport_width(viewport_width) { calcImplicits(); };
Camera::Camera(const Point3 &origin, const Vec3 &U, const Vec3 &V, const Vec3 &W, int pixel_width, int pixel_height) : Camera(origin, U, V, W, pixel_width, pixel_height, DEFAULT_VIEWPORT_WIDTH) {};// Default viewport_width to 1.0f
Camera::Camera(const Point3 &origin, const Vec3 &U, const Vec3 &V, const Vec3 &W) : Camera(origin, U, V, W, DEFAULT_PIXEL_WIDTH, DEFAULT_PIXEL_HEIGHT) {};// Default pixel dimensions to 1000x1000
Camera::Camera(const Point3 &origin, int pixel_width, int pixel_height, float viewport_width) : Camera(origin, Vec3(1, 0, 0), Vec3(0, 1, 0), Vec3(0, 0, 1), pixel_width, pixel_height, viewport_width) {};// Default U, V, W to standard basis vectors
Camera::Camera(int pixel_width, int pixel_height, float viewport_width) : Camera(Point3(0, 0, 0), pixel_width, pixel_height, viewport_width) {};// Default origin to (0, 0, 0)
Camera::Camera(int pixel_width, int pixel_height) : Camera(pixel_width, pixel_height, DEFAULT_VIEWPORT_WIDTH) {};// Default viewport_width to 1.0f
Camera::Camera() : Camera(DEFAULT_PIXEL_WIDTH, DEFAULT_PIXEL_HEIGHT) {};// Default pixel dimensions to 1000x1000


glm::mat4 Camera::getViewMatrix() const {
  glm::vec3 p(pos.x(), pos.y(), pos.z());
  glm::vec3 w(W.x(), W.y(), W.z());
  glm::vec3 v(V.x(), V.y(), V.z());
  return glm::lookAt(p, p - w, v);
}

void Camera::adjustPosition(int direction, const Vec3 &axis, float amount) {
  pos += direction * axis * amount;
}

Vec3 rotateVector(const Vec3 &vec, glm::mat4 &rotationMatrix) {
  return Vec3::from_glm(glm::normalize(glm::vec3(rotationMatrix * glm::vec4(vec.to_glm(), 0.0f))));
}

void Camera::adjustRotation(int direction, const Vec3 &axis, float amount) {
  glm::mat4 rotationMatrix = glm::rotate(glm::mat4(1.0f), direction * amount, axis.to_glm());

  U = rotateVector(U, rotationMatrix);
  V = rotateVector(V, rotationMatrix);
  W = rotateVector(W, rotationMatrix);
}

void Camera::adjustOrbit(const Point3 &pivot, int direction, const Vec3 &axis, float amount) {
  glm::mat4 rotationMatrix = glm::rotate(glm::mat4(1.0f), direction * amount, axis.to_glm());

  // Rotate the offset vector without normalizing so orbit radius stays exact
  glm::vec3 offset = (pos - pivot).to_glm();
  offset = glm::vec3(rotationMatrix * glm::vec4(offset, 0.0f));
  pos = pivot + Vec3::from_glm(offset);

  U = rotateVector(U, rotationMatrix);
  V = rotateVector(V, rotationMatrix);
  W = rotateVector(W, rotationMatrix);
}

Camera *Camera::setU(const Vec3 &newU) {
  U = newU;
  return this;
}

Camera *Camera::setV(const Vec3 &newV) {
  V = newV;
  return this;
}

Camera *Camera::setW(const Vec3 &newW) {
  W = newW;
  return this;
}

Camera *Camera::setOrigin(const Point3 &newOrigin) {
  pos = newOrigin;
  return this;
}

Camera *Camera::setPixelWidth(int newPixelWidth) {
  pixel_width = newPixelWidth;
  calcImplicits();
  return this;
}

Camera *Camera::setPixelHeight(int newPixelHeight) {
  pixel_height = newPixelHeight;
  calcImplicits();
  return this;
}

Camera *Camera::setViewportWidth(float newViewportWidth) {
  viewport_width = newViewportWidth;
  calcImplicits();
  return this;
}

Camera *Camera::setViewportHeight(float newViewportHeight) {
  viewport_height = newViewportHeight;
  calcImplicits(false);
  return this;
}


PerspectiveCamera::PerspectiveCamera(const Point3 &origin, const Vec3 &U, const Vec3 &V, const Vec3 &W, int pixel_width, int pixel_height, float viewport_width, float focal_length) : Camera(origin, U, V, W, pixel_width, pixel_height, viewport_width), focal_length(focal_length) {}
PerspectiveCamera::PerspectiveCamera(const Point3 &origin, const Vec3 &U, const Vec3 &V, const Vec3 &W, int pixel_width, int pixel_height, float viewport_width) : Camera(origin, U, V, W, pixel_width, pixel_height, viewport_width), focal_length(DEFAULT_FOCAL_LENGTH) {}// Default focal_length to 1.0f
PerspectiveCamera::PerspectiveCamera(const Point3 &origin, const Vec3 &U, const Vec3 &V, const Vec3 &W, int pixel_width, int pixel_height) : Camera(origin, U, V, W, pixel_width, pixel_height), focal_length(DEFAULT_FOCAL_LENGTH) {}// Default viewport_width to 1.0f
PerspectiveCamera::PerspectiveCamera(const Point3 &origin, int pixel_width, int pixel_height, float viewport_width, float focal_length) : Camera(origin, pixel_width, pixel_height, viewport_width), focal_length(focal_length) {}
PerspectiveCamera::PerspectiveCamera(int pixel_width, int pixel_height, float viewport_width, float focal_length) : Camera(pixel_width, pixel_height, viewport_width), focal_length(focal_length) {}
PerspectiveCamera::PerspectiveCamera(int pixel_width, int pixel_height, float viewport_width) : Camera(pixel_width, pixel_height, viewport_width), focal_length(DEFAULT_FOCAL_LENGTH) {}
PerspectiveCamera::PerspectiveCamera(int pixel_width, int pixel_height) : Camera(pixel_width, pixel_height), focal_length(DEFAULT_FOCAL_LENGTH) {}
PerspectiveCamera::PerspectiveCamera() : PerspectiveCamera(DEFAULT_PIXEL_WIDTH, DEFAULT_PIXEL_HEIGHT) {}


Ray PerspectiveCamera::generateRay(float x, float y) const {
  float u = getLeftBound() + (getRightBound() - getLeftBound()) * x / (float)pixel_width;
  float v = getBottomBound() + (getTopBound() - getBottomBound()) * y / (float)pixel_height;
  Vec3 rayDir = -focal_length * W + u * U + v * V;

  // std::cout << "Ray direction: " << rayDir.toString() << std::endl;

  return Ray(pos, rayDir);
}

glm::mat4 PerspectiveCamera::getProjectionMatrix(float nearPlane, float farPlane) const {
  float fov = 2.0f * std::atan((viewport_height * 0.5f) / focal_length);
  float aspect = static_cast<float>(pixel_width) / static_cast<float>(pixel_height);
  return glm::perspective(fov, aspect, nearPlane, farPlane);
}

OrthographicCamera::OrthographicCamera(const Point3 &origin, const Vec3 &U, const Vec3 &V, const Vec3 &W, int pixel_width, int pixel_height, float viewport_width) : Camera(origin, U, V, W, pixel_width, pixel_height, viewport_width) {}
OrthographicCamera::OrthographicCamera(const Point3 &origin, const Vec3 &U, const Vec3 &V, const Vec3 &W, int pixel_width, int pixel_height) : Camera(origin, U, V, W, pixel_width, pixel_height) {}// Default viewport_width to 1.0f
OrthographicCamera::OrthographicCamera(const Point3 &origin, const Vec3 &U, const Vec3 &V, const Vec3 &W) : Camera(origin, U, V, W) {}// Default pixel dimensions to 1000x100
OrthographicCamera::OrthographicCamera(const Point3 &origin, int pixel_width, int pixel_height, float viewport_width) : Camera(origin, pixel_width, pixel_height, viewport_width) {}// Default U, V, W to standard basis vectors
OrthographicCamera::OrthographicCamera(int pixel_width, int pixel_height, float viewport_width) : Camera(pixel_width, pixel_height, viewport_width) {}// Default origin to (0, 0, 0)
OrthographicCamera::OrthographicCamera(int pixel_width, int pixel_height) : Camera(pixel_width, pixel_height) {}// Default viewport_width to 1.0f
OrthographicCamera::OrthographicCamera() : OrthographicCamera(DEFAULT_PIXEL_WIDTH, DEFAULT_PIXEL_HEIGHT) {}// Default pixel dimensions to 1000x1000

Ray OrthographicCamera::generateRay(float x, float y) const {
  float u = getLeftBound() + (getRightBound() - getLeftBound()) * x / (float)pixel_width;
  float v = getBottomBound() + (getTopBound() - getBottomBound()) * y / (float)pixel_height;
  Vec3 rayOrigin = pos + u * U + v * V;

  // std::cout << "Ray origin: " << rayOrigin.toString() << std::endl;

  return Ray(rayOrigin, -W);
}

glm::mat4 OrthographicCamera::getProjectionMatrix(float nearPlane, float farPlane) const {
  return glm::ortho(left, right, bottom, top, nearPlane, farPlane);
}
