#include <filesystem>
#include <format>
#include <iostream>
#include <string>
#include <unistd.h>
#include "Framebuffer.h"
#include "Camera.h"
#include "Sphere.h"
#include "Shader.h"
#include "Scene.h"
#include "Triangle.h"
#include "SolidShader.h"
#include "NormalShader.h"
#include "LambertianShader.h"
#include "BlinnPhongShader.h"
#include "MirrorShader.h"
#include "DiffuseShader.h"


using namespace std;

bool include_size = false;
string fpath(const string &filename) { return filesystem::absolute(filename).string(); }

void createAnimation(Framebuffer &fb);
void visualizeRay(Framebuffer &fb, float viewport_width, float focal_length);
void drawSphere(Framebuffer &fb);
void drawOverlappingSpheres(Framebuffer &fb, const Color &innerClr, const Color &outerClr);
void drawStripes(Framebuffer &fb);
void drawFlag(Framebuffer &fb);
void drawScene(Framebuffer &fb);
void drawLandBPShaders(Framebuffer &fb);
void drawMirrorScene(Framebuffer &fb);
void drawShaderComparisonScene(Framebuffer &fb);
void drawBronzeScene(Framebuffer &fb);

void exportFb(Framebuffer &fb, const string &scene_name) {
  std::string fname = fpath(format("output_{}.png", scene_name));
  if (include_size)
    fname = fpath(format("output_{}_{}_{}.png", scene_name, fb.getWidth(), fb.getHeight()));

  fb.exportAsPNG(fname);
  printf("Framebuffer with %s exported to %s\n", scene_name.c_str(), fname.c_str());
}

int main(int argc, char **argv) {
  int width = 200, height = 200;
  int opt;
  while ((opt = getopt(argc, argv, "w:h:s")) != -1) {
    switch (opt) {
    case 'w':
      width = std::stoi(optarg);
      break;
    case 'h':
      height = std::stoi(optarg);
      break;
    case 's':
      include_size = true;
      break;
    default:
      std::cerr << "Usage: " << argv[0] << " [-w width] [-h height] [-s]\n";
      return 1;
    }
  }

  auto fb = Framebuffer(width, height);
  printf("Framebuffer size: %dx%d\n", fb.getWidth(), fb.getHeight());

  printf("Include size in output filename: %s\n", include_size ? "true" : "false");


  // fb.clearToGradient(Color(1.f, 0.f, 0.f), Color(0.f, 0.f, 1.f));
  // fb.exportAsPNG(fpath("output_gradient.png"));
  // cout << "Gradient exported to " << fpath("output_gradient.png") << endl;
  // fb.clearToColor(Color(0, 0, 0, 0));
  // visualizeRay(fb, 100.f, 1.f);
  // fb.exportAsPNG(fpath("output_rays.png"));
  // cout << "Framebuffer with rays exported to " << fpath("output_rays.png") << endl;
  // createAnimation(fb);
  // drawSphere(fb);
  // drawOverlappingSpheres(fb, Color(0.f, 1.f, 0.f), Color(1.f, 0.f, 0.f));
  // drawStripes(fb);

  // drawScene(fb);


  drawBronzeScene(fb);
  exportFb(fb, "bronze");

  return 0;
}

void createAnimation(Framebuffer &fb) {
  float viewport_width = 0.1f;
  while (viewport_width <= 100.0f + 1e-5f) {
    visualizeRay(fb, viewport_width, 1.0f);
    string fp = fpath(format("rays/anim_rays_{:04.1f}.png", viewport_width));
    fb.exportAsPNG(fp);
    cout << "Framebuffer with rays exported to " << fp << endl;
    if (viewport_width < 5.0f)
      viewport_width += 0.1f;
    else
      viewport_width += 1.0f;
  }
}

void visualizeRay(Framebuffer &fb, float viewport_width, float focal_length) {
  auto *rayCam = new PerspectiveCamera(fb.getWidth(), fb.getHeight(), viewport_width, focal_length);
  auto *rayVis = new NormalShader();

  for (int y = 0; y < fb.getHeight(); ++y) {
    for (int x = 0; x < fb.getWidth(); ++x) {
      Ray r = rayCam->generateRay(x, y);
      fb.setPixelColor(x, y, rayVis->getColor(r.direction()));
    }
  }
}

void drawSphere(Framebuffer &fb) {
  Camera *sphereCam = new PerspectiveCamera(fb.getWidth(), fb.getHeight(), 1.0f, 1.0f);

  shared_ptr<Shape>
    s = make_shared<Sphere>(Point3(0, 0, -5), 1.0);
  Shader *sphereShader = new SolidShader(Color(1.f, 0.f, 1.f));
  for (int y = 0; y < fb.getHeight(); ++y) {
    for (int x = 0; x < fb.getWidth(); ++x) {
      Ray r = sphereCam->generateRay(x, y);
      HitRecord hr = HitRecord();

      if (s->hit(r, 0.001, numeric_limits<double>::infinity(), hr)) {
        fb.setPixelColor(x, y, sphereShader->getColor(hr));
      }
    }
  }


  fb.exportAsPNG(fpath("output_sphere.png"));
  cout << "Framebuffer with sphere exported to " << fpath("output_sphere.png") << endl;
}

void drawOverlappingSpheres(Framebuffer &fb, const Color &innerClr, const Color &outerClr) {
  Camera *sphereCam = new PerspectiveCamera(fb.getWidth(), fb.getHeight(), 1.0f, 1.0f);
  fb.clearToColor(innerClr);
  Sphere *outerSphere = new Sphere(Point3(0, 0, -5), 1.7);
  Sphere *innerSphere = new Sphere(Point3(0, 0, -5), 1.3);
  Shader *outerShader = new SolidShader(Color(outerClr));
  Shader *innerShader = new SolidShader(Color(innerClr));
  for (int y = 0; y < fb.getHeight(); ++y) {
    for (int x = 0; x < fb.getWidth(); ++x) {
      Ray r = sphereCam->generateRay(x, y);
      HitRecord hr = HitRecord();

      if (innerSphere->hit(r, 0.001, numeric_limits<double>::infinity(), hr))
        fb.setPixelColor(x, y, innerShader->getColor(hr));
      else if (outerSphere->hit(r, 0.001, numeric_limits<double>::infinity(), hr))
        fb.setPixelColor(x, y, outerShader->getColor(hr));
    }
  }
  fb.exportAsPNG(fpath("output_sphere_overlap.png"));
  cout << "Framebuffer with overlapping spheres exported to " << fpath("output_sphere_overlap.png") << endl;
}

void drawStripes(Framebuffer &fb) {
  fb.clearToStripes({ Color(254, 99, 1), Color(254, 150, 90), Color(255, 255, 255), Color(225, 97, 158), Color(138, 7, 47) });
  fb.exportAsPNG(fpath("output_stripes.png"));
  cout << "Framebuffer with stripes exported to " << fpath("output_stripes.png") << endl;

  fb.clearToStripes({ Color(206, 17, 38), Color(0, 40, 104), Color(206, 17, 38) }, { 225, 350, 225 });
  fb.exportAsPNG(fpath("output_repeating_stripes.png"));
  cout << "Framebuffer with repeating stripes exported to " << fpath("output_repeating_stripes.png") << endl;
}

void drawFlag(Framebuffer &fb) {
  Camera *cam = new PerspectiveCamera(fb.getWidth(), fb.getHeight(), 1.0f, 1.0f);
  Sphere *flagSphere = new Sphere(Point3(0, 0, -7), 1.0);
  Shader *flagShader = new SolidShader(Color(1.f, 1.f, 1.f));
  for (int y = 0; y < fb.getHeight(); ++y) {
    for (int x = 0; x < fb.getWidth(); ++x) {
      Ray r = cam->generateRay(x, y);
      HitRecord hr = HitRecord();

      if (flagSphere->hit(r, 0.001, numeric_limits<double>::infinity(), hr)) {
        fb.setPixelColor(x, y, flagShader->getColor(hr));
      }
    }
  }
  fb.exportAsPNG(fpath("output_flag_sphere.png"));
  cout << "Framebuffer with flag sphere exported to " << fpath("output_flag_sphere.png") << endl;
}

void drawScene(Framebuffer &fb) {
  Camera *cam = new PerspectiveCamera(fb.getWidth(), fb.getHeight(), 1.0f, 1.0f);
  fb.clearToColor(Color(.1f, .6f, .3f));
  // printf("clearToColor: %s\n", Color(.1f, .6f, .3f).toString().c_str());
  Scene *testScene = new Scene();
  testScene
    ->addShape(make_shared<Sphere>(Point3(0, 0, -5), 1.5))
    // .addShape(make_shared<Sphere>(Point3(1, 0, -5), 0.75))
    // .addShape(make_shared<Sphere>(Point3(-2, 0, -5), 0.75))
    // .addShape(make_shared<Triangle>(Point3(-1, -1, -4), Point3(1, -1, -4), Point3(0, 1, -4)));
    ->addLight(PointLight(Point3(5, 5, 0), Color(1.f, 1.f, 1.f)));
  vector<shared_ptr<Shape>> shapes = testScene->getShapeList();
  shapes[0]->setShader(make_shared<BlinnPhongShader>(Color(1.f, 0.f, 0.f), 1.f));
  // shapes[0]->setShader(make_shared<BlinnPhongShader>(Color(1.f, 1.f, 0.f), 32));
  printf("Scene created with %zu shapes and %zu lights\n", testScene->getShapeList().size(), testScene->getLightList().size());

  for (int y = 0; y < fb.getHeight(); ++y) {
    for (int x = 0; x < fb.getWidth(); ++x) {
      // printf("Generating ray for pixel x: %d, y: %d\n", x, y);
      Ray r = cam->generateRay(x, y);
      // printf("x: %d, y: %d, ray origin: %s, ray direction: %s\n", x, y, r.origin().toString().c_str(), r.direction().toString().c_str());
      // printf("Computing color for pixel x: %d, y: %d\n", x, y);
      Color c = testScene->computeRayColor(r, 1);
      // printf("x: %d, y: %d, computed color: %s\n", x, y, c.toString().c_str());
      fb.setPixelColor(x, y, c);
      // printf("succeeded x: %d, y: %d, color: %s\n", x, y, c.toString().c_str());
    }
  }
  fb.exportAsPNG(fpath("output_scene.png"));
  cout << "Framebuffer with scene exported to " << fpath("output_scene.png") << endl;
}

void drawLandBPShaders(Framebuffer &fb) {
  Camera *p = new PerspectiveCamera(fb.getWidth(), fb.getHeight(), 1.0f, 1.0f);
  Scene *scene = new Scene();
  scene
    ->setAntialiasSampleCount(16)
    ->addLight(PointLight(Point3(10, -10, 10), Color(.8f, .8f, .8f)))
    ->addShape(make_shared<Sphere>(Point3(-3, -3, -10), 1.5, make_shared<LambertianShader>(Color(1.f, 0.f, 0.f))))
    ->addShape(make_shared<Sphere>(Point3(0, -3, -10), 1.5, make_shared<LambertianShader>(Color(0.f, 1.f, 0.f))))
    ->addShape(make_shared<Sphere>(Point3(3, -3, -10), 1.5, make_shared<LambertianShader>(Color(0.f, 0.f, 1.f))))
    ->addShape(make_shared<Sphere>(Point3(-3, 0, -10), 1.5, make_shared<LambertianShader>(Color(1.f, 1.f, 0.f))))
    ->addShape(make_shared<Sphere>(Point3(0, 0, -10), 1.5, make_shared<LambertianShader>(Color(1.f, 0.f, 1.f))))
    ->addShape(make_shared<Sphere>(Point3(3, 0, -10), 1.5, make_shared<LambertianShader>(Color(0.f, 1.f, 1.f))))
    ->addShape(make_shared<Sphere>(Point3(-3, 3, -10), 1.5, make_shared<LambertianShader>(Color(1.f, 0.5f, 0.f))))
    ->addShape(make_shared<Sphere>(Point3(0, 3, -10), 1.5, make_shared<LambertianShader>(Color(0.5f, 0.f, 1.f))))
    ->addShape(make_shared<Sphere>(Point3(3, 3, -10), 1.5, make_shared<LambertianShader>(Color(0.f, 0.5f, 1.f))));

  printf("Created scene with %zu shapes and %zu lights\n", scene->getShapeList().size(), scene->getLightList().size());
  scene->render(fb, p, 1);
  exportFb(fb, "lambertian_9");

  Scene *scene2 = new Scene();
  scene2
    ->addLight(PointLight(Point3(10, -10, 10), Color(.8f, .8f, .8f)))
    ->addShape(make_shared<Sphere>(Point3(-3, -3, -10), 1.5, make_shared<BlinnPhongShader>(Color(1.f, 0.f, 0.f), Color(0.f, 1.f, 1.f), 2)))
    ->addShape(make_shared<Sphere>(Point3(0, -3, -10), 1.5, make_shared<BlinnPhongShader>(Color(0.f, 1.f, 0.f), Color(1.f, 0.f, 1.f), 4)))
    ->addShape(make_shared<Sphere>(Point3(3, -3, -10), 1.5, make_shared<BlinnPhongShader>(Color(0.f, 0.f, 1.f), Color(1.f, 1.f, 0.f), 8)))
    ->addShape(make_shared<Sphere>(Point3(-3, 0, -10), 1.5, make_shared<BlinnPhongShader>(Color(1.f, 1.f, 0.f), Color(0.f, 0.f, 1.f), 16)))
    ->addShape(make_shared<Sphere>(Point3(0, 0, -10), 1.5, make_shared<BlinnPhongShader>(Color(1.f, 0.f, 1.f), Color(0.f, 1.f, 0.f), 32)))
    ->addShape(make_shared<Sphere>(Point3(3, 0, -10), 1.5, make_shared<BlinnPhongShader>(Color(0.f, 1.f, 1.f), Color(1.f, 0.f, 0.f), 64)))
    ->addShape(make_shared<Sphere>(Point3(-3, 3, -10), 1.5, make_shared<BlinnPhongShader>(Color(1.f, 0.5f, 0.f), Color(0.f, 0.5f, 1.f), 128)))
    ->addShape(make_shared<Sphere>(Point3(0, 3, -10), 1.5, make_shared<BlinnPhongShader>(Color(0.5f, 0.f, 1.f), Color(1.f, 0.5f, 0.f), 256)))
    ->addShape(make_shared<Sphere>(Point3(3, 3, -10), 1.5, make_shared<BlinnPhongShader>(Color(0.f, 0.5f, 1.f), Color(0.5f, 1.f, 0.f), 512)));
  scene2->render(fb, p, 1);
  exportFb(fb, "blinnphong_9");
}

void drawMirrorScene(Framebuffer &fb) {
  Point3 camPos(0.0, 3.0, 4.0);
  Vec3 viewDir(0.0, -1.5, -3.0);
  Vec3 W = unit_vector(-viewDir);
  Vec3 U = unit_vector(cross(Vec3(0.0, 1.0, 0.0), W));
  Vec3 V = cross(W, U);

  auto *cam = new PerspectiveCamera(camPos, U, V, W, fb.getWidth(), fb.getHeight(), 0.5f, 0.4f);

  auto *scene = new Scene(Color(0.2f, 0.3f, 0.5f));
  scene
    ->setAntialiasSampleCount(4)
    ->addLight(PointLight(Point3(5.0, 10.0, 5.0), Color(1.f, 1.f, 1.f)))
    ->addShape(make_shared<Triangle>(
      Point3(-50.0, 0.0, 50.0),
      Point3(50.0, 0.0, 50.0),
      Point3(0.0, 0.0, -100.0),
      Vec3(-1, 0.1, 1),
      Vec3(1, 0.1, 1),
      Vec3(0, 0.1, -1),
      make_shared<NormalShader>()))
    // make_shared<LambertianShader>(Color(0.5f, 0.5f, 0.5f))))
    ->addShape(make_shared<Sphere>(
      Point3(-2.5, 1.0, -2.2), 1.0, make_shared<NormalShader>()))
    ->addShape(make_shared<Sphere>(
      Point3(0.0, 1.0, -4.0), 1.10, make_shared<MirrorShader>()))
    ->addShape(make_shared<Sphere>(
      Point3(2.5, 1.0, -4.0), 1.0, make_shared<BlinnPhongShader>(Color(1.f, 0.f, 0.f), Color(1.f, 1.f, 1.f), 64.f)));
  scene->render(fb, cam, 5);
}

void drawShaderComparisonScene(Framebuffer &fb) {
  std::shared_ptr<Scene> scene = std::make_shared<Scene>(Color(0.65f, 0.75f, 0.9f));

  Color clr(0.76f, 0.62f, 0.92f);

  std::shared_ptr<Shader> blinnPhong = std::make_shared<BlinnPhongShader>(clr, Color(1.0f, 1.0f, 1.0f), 32.0f),
                          lambertian = std::make_shared<LambertianShader>(clr),
                          mirror = std::make_shared<MirrorShader>(),
                          diffuse = std::make_shared<DiffuseShader>(clr), floorShader = std::make_shared<LambertianShader>(Color(0.45f, 0.5f, 0.45f));


  // Some values are the same across all spheres
  double radius = 1.0, y = 0.0, z = -5.5;

  auto floor = std::make_shared<Triangle>(
    Point3(-50.0, y - radius, 50.0), Point3(50.0, y - radius, 50.0), Point3(0.0, y - radius, -100.0), Vec3(0.0, 1.0, 0.0), Vec3(0.0, 1.0, 0.0), Vec3(0.0, 1.0, 0.0), floorShader);

  scene
    ->setAntialiasSampleCount(8)
    ->addLight(PointLight(Vec3(-3.0, 5.0, 2.0), Color(1.0f, 1.0f, 1.0f)))
    ->addShape(floor)
    ->addShape(std::make_shared<Sphere>(Vec3(-3.3, y, z), radius, blinnPhong))
    ->addShape(std::make_shared<Sphere>(Vec3(-1.1, y, z), radius, lambertian))
    ->addShape(std::make_shared<Sphere>(Vec3(1.1, y, z), radius, mirror))
    ->addShape(std::make_shared<Sphere>(Vec3(3.3, y, z), radius, diffuse));

  auto cam = new PerspectiveCamera(fb.getWidth(), fb.getHeight(), 1.8f, 1.0f);

  scene->render(fb, cam, 6);
}

void drawBronzeScene(Framebuffer &fb) {
  // Camera positioned slightly elevated and off-axis to show the 3D pyramid and surrounding spheres
  Point3 camPos(1.5, 3.0, 2.5);
  Point3 lookAt(0.0, 1.3, -5.0);
  Vec3 viewDir = lookAt - camPos;
  Vec3 W = unit_vector(-viewDir);
  Vec3 U = unit_vector(cross(Vec3(0.0, 1.0, 0.0), W));
  Vec3 V = cross(W, U);

  auto *cam = new PerspectiveCamera(camPos, U, V, W, fb.getWidth(), fb.getHeight(), 1.2f, 0.9f);

  auto *scene = new Scene(Color(0.55f, 0.75f, 0.95f));
  scene
    ->setSkyGradient(Color(0.95f, 0.92f, 0.88f), Color(0.35f, 0.62f, 0.95f))
    ->setAntialiasSampleCount(8)
    ->addLight(PointLight(Point3(6.0, 10.0, 4.0), Color(0.9f, 0.9f, 0.85f)))
    ->addLight(PointLight(Point3(-6.0, 6.0, 2.0), Color(0.35f, 0.4f, 0.5f)))
    // Right-side light to increase unoccluded light ratio (reflectivity) on the right mirror face
    ->addLight(PointLight(Point3(10.0, 5.0, -5.0), Color(0.55f, 0.55f, 0.6f)));

  // Lambertian floor at y = 0.0
  auto floorShader = make_shared<LambertianShader>(Color(0.45f, 0.45f, 0.42f));
  scene->addShape(make_shared<Triangle>(
    Point3(-100.0, 0.0, 100.0),
    Point3(100.0, 0.0, 100.0),
    Point3(0.0, 0.0, -200.0),
    Vec3(0.0, 1.0, 0.0),
    Vec3(0.0, 1.0, 0.0),
    Vec3(0.0, 1.0, 0.0),
    floorShader));

  // Mirror pyramid resting on the floor (y = 0.0), centered at (0, 0, -5)
  auto mirrorShader = make_shared<MirrorShader>();
  Point3 apex(0.0, 3.2, -5.0), fl(-1.8, 0.0, -3.2), fr(1.8, 0.0, -3.2), br(1.8, 0.0, -6.8), bl(-1.8, 0.0, -6.8);
  scene
    ->addShape(make_shared<Triangle>(fl, fr, apex, mirrorShader))// Front face
    ->addShape(make_shared<Triangle>(fr, br, apex, mirrorShader));// Right face

  // 14 randomly assorted spheres around the front, left, right, and top of the pyramid
  scene
    // Front spheres
    ->addShape(make_shared<Sphere>(Point3(-1.4, 0.5, -2.1), 0.5, make_shared<BlinnPhongShader>(Color(0.85f, 0.15f, 0.2f), Color(1.f, 1.f, 1.f), 64.f)))// on floor
    ->addShape(make_shared<Sphere>(Point3(0.2, 0.4, -2.4), 0.4, make_shared<LambertianShader>(Color(0.95f, 0.75f, 0.2f))))// on floor
    ->addShape(make_shared<Sphere>(Point3(1.6, 0.9, -2.3), 0.45))// floating low
    ->addShape(make_shared<Sphere>(Point3(-1.1, 2.7, -1.9), 0.4, make_shared<BlinnPhongShader>(Color(0.15f, 0.85f, 0.65f), Color(1.f, 1.f, 1.f), 96.f)))// floating high-left
    ->addShape(make_shared<Sphere>(Point3(0.4, 3.1, -1.7), 0.38, make_shared<DiffuseShader>(Color(0.95f, 0.3f, 0.55f))))// floating high-right
    // Left spheres
    ->addShape(make_shared<Sphere>(Point3(-2.6, 0.65, -4.3), 0.65, make_shared<DiffuseShader>(Color(0.2f, 0.75f, 0.7f))))// on floor
    ->addShape(make_shared<Sphere>(Point3(-2.6, 1.7, -4.3), 0.4, make_shared<BlinnPhongShader>(Color(0.55f, 0.25f, 0.85f), Color(1.f, 1.f, 1.f), 32.f)))// touching sphere below
    ->addShape(make_shared<Sphere>(Point3(-2.3, 2.3, -5.6), 0.5, make_shared<LambertianShader>(Color(0.95f, 0.45f, 0.35f))))// floating mid
    // Right spheres
    ->addShape(make_shared<Sphere>(Point3(2.7, 0.6, -4.5), 0.6, make_shared<LambertianShader>(Color(0.2f, 0.7f, 0.35f))))// on floor
    ->addShape(make_shared<Sphere>(Point3(2.4, 1.9, -3.9), 0.45, make_shared<BlinnPhongShader>(Color(0.15f, 0.4f, 0.9f), Color(1.f, 1.f, 1.f), 128.f)))// floating mid
    ->addShape(make_shared<Sphere>(Point3(2.9, 0.5, -6.0), 0.5, make_shared<DiffuseShader>(Color(0.95f, 0.55f, 0.15f))))// on floor
    // Top spheres
    ->addShape(make_shared<Sphere>(Point3(-0.9, 3.1, -4.6), 0.38))// floating top-left
    ->addShape(make_shared<Sphere>(Point3(0.0, 3.85, -5.0), 0.42, make_shared<BlinnPhongShader>(Color(0.9f, 0.2f, 0.65f), Color(1.f, 1.f, 1.f), 48.f)))// floating above apex
    ->addShape(make_shared<Sphere>(Point3(1.0, 2.9, -5.3), 0.35, make_shared<DiffuseShader>(Color(0.95f, 0.9f, 0.4f))));// floating top-right

  scene->render(fb, cam, 6);
}
