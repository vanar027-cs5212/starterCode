#include <chrono>
#include <filesystem>
#include <iostream>
#include <memory>
#include <string>
#include <unistd.h>

#include "SceneLoader.h"
#include "SceneParser_JSON.h"
const char *HELP = R"(Usage: %s <scene.json> [-w width] [-h height] [-o output.png] [-s samples] [-d maxDepth]
  -w width       : Width of the output image (default: 500)
  -h height      : Height of the output image (default: 500)
  -o output.png  : Output PNG file name (default: <input_stem>_output.png)
  -s samples     : Number of antialiasing samples per pixel (default: 4)
  -d maxDepth    : Maximum recursion depth for ray tracing (default: 6)
)";

int main(int argc, char **argv) {
  int width = 500;
  int height = 500;
  int samples = 4;
  int maxDepth = 6;
  std::string inputFile;
  std::string outputFile;

  if (argc > 1) {
    inputFile = argv[1];
  }

  int opt;
  optind = 2;
  while ((opt = getopt(argc, argv, "w:h:o:i:s:d:")) != -1) {
    switch (opt) {
    case 'w':
      width = std::stoi(optarg);
      break;
    case 'h':
      height = std::stoi(optarg);
      break;
    case 'o':
      outputFile = optarg;
      break;
    case 'i':
      inputFile = optarg;
      break;
    case 's':
      samples = std::stoi(optarg);
      break;
    case 'd':
      maxDepth = std::stoi(optarg);
      break;
    default:
      fprintf(stderr, HELP, argv[0]);
      return 1;
    }
  }

  if (inputFile.empty()) {
    fprintf(stderr, "Error: input JSON file is required as the first argument.\n");
    fprintf(stderr, HELP, argv[0]);
    return 1;
  }

  if (optind < argc) {
    fprintf(stderr, "Error: unexpected positional argument: %s\n", argv[optind]);
    fprintf(stderr, HELP, argv[0]);
    return 1;
  }

  if (outputFile.empty()) {
    std::string stem = std::filesystem::path(inputFile).stem().string();
    outputFile = std::filesystem::absolute(stem + "_output.png").string();
  }

  Framebuffer fb(width, height);
  auto scene = std::make_shared<Scene>();
  scene->setAntialiasSampleCount(samples);

  std::string sceneDir = std::filesystem::path(inputFile).parent_path().string();
  auto loader = std::make_shared<SceneLoader>(scene, width, height, sceneDir);

  SceneParser_JSON parser(loader);
  parser.parseFileData(inputFile);


  std::shared_ptr<Camera> cam;
  auto cameras = scene->getCameraList();
  if (!cameras.empty()) {
    cam = cameras[0];
  } else {
    printf("No camera found in JSON; using default PerspectiveCamera.\n");
    cam = std::make_shared<PerspectiveCamera>(width, height, 1.0f, 1.0f);
  }

  printf("Rendering %s (%dx%d, samples=%d, depth=%d)...\n", inputFile.c_str(), width, height, samples, maxDepth);

  std::chrono::time_point<std::chrono::high_resolution_clock> start, end;
  std::chrono::duration<double> elapsed;

  scene->setUseBVH(true);
  start = std::chrono::high_resolution_clock::now();
  scene->render(fb, cam.get(), maxDepth);
  end = std::chrono::high_resolution_clock::now();
  elapsed = end - start;

  fb.exportAsPNG(outputFile);
  printf("Rendering completed in %.2f seconds.\n", elapsed.count());
  printf("Output exported to %s\n", outputFile.c_str());

  return 0;
}
