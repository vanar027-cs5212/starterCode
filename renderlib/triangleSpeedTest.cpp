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
  std::cout << "Interpreted as Vertices: " << numVertices << std::endl;
  int numTriangles = numVertices / 3;
  std::cout << "Interpreted as Triangles: " << numTriangles << std::endl;

  Scene *cramerScene = new Scene();
  Scene *mollerScene = new Scene();
  cramerScene
    ->setAntialiasSampleCount(1)
    ->addLight(PointLight(Point3(0, 0, 1000), Color(1, 1, 1)));
  mollerScene
    ->setAntialiasSampleCount(1)
    ->addLight(PointLight(Point3(0, 0, 1000), Color(1, 1, 1)));
  for (size_t i = 0; i + 8 < allFloats.size(); i += 9) {
    /*printf(
      "Adding triangle with vertices: "
      "(%.3f, %.3f, %.3f), "
      "(%.3f, %.3f, %.3f), "
      "(%.3f, %.3f, %.3f)\n",
      allFloats[i],
      allFloats[i + 1],
      allFloats[i + 2],
      allFloats[i + 3],
      allFloats[i + 4],
      allFloats[i + 5],
      allFloats[i + 6],
      allFloats[i + 7],
      allFloats[i + 8]);*/

    auto a = Point3(allFloats[i], allFloats[i + 1], allFloats[i + 2]),
         b = Point3(allFloats[i + 3], allFloats[i + 4], allFloats[i + 5]),
         c = Point3(allFloats[i + 6], allFloats[i + 7], allFloats[i + 8]);
    cramerScene->addShape(make_shared<CramerTriangle>(a, b, c));
    mollerScene->addShape(make_shared<Triangle>(a, b, c));
  }

  Framebuffer fb(800, 800);
  fb.clearToColor(Color(0.1, 0.1, 0.1));
  PerspectiveCamera *cam = new PerspectiveCamera(Vec3(0, 0, 3), Vec3(1, 0, 0), Vec3(0, 1, 0), Vec3(0, 0, 1), fb.getWidth(), fb.getHeight(), 1.0f, 1.0f);

  std::chrono::high_resolution_clock::time_point start, end;
  std::chrono::duration<double> elapsed;

  std::cout << "rendering mollerScene" << endl;

  start = std::chrono::high_resolution_clock::now();
  mollerScene->render(fb, cam, 1);
  end = std::chrono::high_resolution_clock::now();


  fb.exportAsPNG(fpath("mollerTriangleChallenge.png"));
  printf("Framebuffer with triangle challenge scene exported to %s\n", fpath("mollerTriangleChallenge.png").c_str());
  elapsed = end - start;
  printf("Moller scene render time: %.6f seconds\n", elapsed.count());


  printf("rendering cramerScene\n");

  start = std::chrono::high_resolution_clock::now();
  cramerScene->render(fb, cam, 1);
  end = std::chrono::high_resolution_clock::now();

  fb.exportAsPNG(fpath("cramerTriangleChallenge.png"));
  printf("Framebuffer with triangle challenge scene exported to %s\n", fpath("cramerTriangleChallenge.png").c_str());
  elapsed = end - start;
  printf("Cramer scene render time: %.6f seconds\n", elapsed.count());
}
