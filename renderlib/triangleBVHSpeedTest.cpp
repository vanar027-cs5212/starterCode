#include <iostream>
#include <fstream>
#include <chrono>
#include <vector>
#include <filesystem>
#include "PointLight.h"
#include "Scene.h"
#include "Triangle.h"
#include "SolidShader.h"
#include "Framebuffer.h"
#include "Camera.h"

using namespace std;
string fpath(const string &filename) { return filesystem::absolute(filename).string(); }

void readFloatsFromFile(const std::string &filename, std::vector<float> &allFloats) {
  std::ifstream file(filename);
  if (!file) {
    std::cerr << "Failed to open file\n";
    return;
  }

  float value;
  char c;

  while (file >> value) {
    allFloats.push_back(value);

    // Consume comma if there
    if (file.peek() == ',') file.get(c);
  }
}

int main(int argc, char *argv[]) {
  srand(time(0));

  std::vector<float> allFloats;
  readFloatsFromFile("trilist.dat", allFloats);

  std::cout << "Number of floats: " << allFloats.size() << std::endl;
  int numVertices = allFloats.size() / 3;
  printf("Interpreted as Vertices: %d\n", numVertices);
  int numTriangles = numVertices / 3;
  printf("Interpreted as Triangles: %d\n", numTriangles);

  Scene *scene = new Scene();
  scene
    ->setAntialiasSampleCount(1)
    ->addLight(PointLight(Point3(0, 0, 1000), Color(1, 1, 1)))
    ->setUseBVH(false);

  for (size_t i = 0; i + 8 < allFloats.size(); i += 9) {
    auto a = Point3(allFloats[i], allFloats[i + 1], allFloats[i + 2]),
         b = Point3(allFloats[i + 3], allFloats[i + 4], allFloats[i + 5]),
         c = Point3(allFloats[i + 6], allFloats[i + 7], allFloats[i + 8]);
    scene->addShape(make_shared<Triangle>(a, b, c));
  }

  Framebuffer fb(1080, 1080);
  fb.clearToColor(Color(0.1, 0.1, 0.1));
  PerspectiveCamera *cam = new PerspectiveCamera(Vec3(0, 0, 3), Vec3(1, 0, 0), Vec3(0, 1, 0), Vec3(0, 0, 1), fb.getWidth(), fb.getHeight(), 1.0f, 1.0f);

  std::chrono::high_resolution_clock::time_point start, end, startBvh, endBvh;
  std::chrono::duration<double> elapsed, elapsedBvh, elapsedDifference;

  // Without BVH
  printf("Rendering scene without BVH...\n");
  start = std::chrono::high_resolution_clock::now();
  scene->render(fb, cam, 6);
  end = std::chrono::high_resolution_clock::now();
  elapsed = std::chrono::duration_cast<std::chrono::duration<double>>(end - start);
  fb.exportAsPNG(fpath("no_bvh.png"));
  printf("Framebuffer with scene without BVH exported to %s\n", fpath("no_bvh.png").c_str());
  printf("Time without BVH: %.6f seconds\n", elapsed.count());

  // With BVH
  printf("Building BVH...\n");
  scene->setUseBVH(true);
  printf("Rendering scene with BVH...\n");
  startBvh = std::chrono::high_resolution_clock::now();
  scene->render(fb, cam, 6);
  endBvh = std::chrono::high_resolution_clock::now();
  elapsedBvh = std::chrono::duration_cast<std::chrono::duration<double>>(endBvh - startBvh);
  fb.exportAsPNG(fpath("with_bvh.png"));
  printf("Framebuffer with scene with BVH exported to %s\n", fpath("with_bvh.png").c_str());
  printf("Time with BVH: %.6f seconds\n", elapsedBvh.count());

  elapsedDifference = std::chrono::duration_cast<std::chrono::duration<double>>(elapsed - elapsedBvh);
  printf("Speedup: %.6f seconds\n", elapsedDifference.count());
}
