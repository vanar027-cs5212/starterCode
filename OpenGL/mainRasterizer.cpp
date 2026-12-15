#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <bitset>

#include <GL/glew.h>
#include <GLFW/glfw3.h>

#define GLM_FORCE_RADIANS
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"

#include "Rasterizer.h"
#include "Camera.h"
#include "Scene.h"
#include "SceneLoader.h"
#include "SceneParser_JSON.h"
#include "Sphere.h"
#include "LambertianShader.h"
#include "BlinnPhongShader.h"
#include "NormalShader.h"

bool DEBUG = false;

void ppos(const char *msg, Camera *camera) {
  auto pos = camera->getOrigin();
  if (DEBUG) printf("%s, pos: %f, %f, %f\n", msg, pos.x(), pos.y(), pos.z());
}

int main(int argc, char **argv) {
  if (!glfwInit()) {
    exit(-1);
  }

  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
  glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

  /* Create a windowed mode window and its OpenGL context */
  int winWidth = 1000;
  float aspectRatio = 1.0f;// 16.0 / 9.0; // winWidth / (float)winHeight;
  int winHeight = winWidth / aspectRatio;

  GLFWwindow *window =
    glfwCreateWindow(winWidth, winHeight, "OpenGL Rasterizer", NULL, NULL);
  if (!window) {
    std::cerr << "GLFW did not create a window!" << std::endl;
    glfwTerminate();
    return -1;
  }

  /* Make the window's context current */
  glfwMakeContextCurrent(window);

  glewExperimental = GL_TRUE;
  GLenum err = glewInit();
  if (err != GLEW_OK) {
    std::cerr << "GLEW Error! glewInit failed, exiting." << std::endl;
    exit(EXIT_FAILURE);
  }

  const GLubyte *renderer = glGetString(GL_RENDERER);
  const GLubyte *version = glGetString(GL_VERSION);
  std::cout << "Renderer: " << renderer << std::endl;
  std::cout << "OpenGL version supported: " << version << std::endl;

  glEnable(GL_DEPTH_TEST);
  glDepthFunc(GL_LESS);
  // glClearColor(0, 0, 0, 0);
  // glClearColor(0.4, 0.2, 0.6, 1.0);

  int fb_width, fb_height;
  glfwGetFramebufferSize(window, &fb_width, &fb_height);
  glViewport(0, 0, fb_width, fb_height);

  // Clipping distances sent to Camera getProjection
  float zNear = 0.1f;
  float zFar = 1000.0f;

  // Toggle flags
  // usePerspective: true = perspective, false = orthographic
  // rotating: true = rotate model, false = don't rotate model
  // wireMesh: true = wireframe, false = filled in
  bool usePerspective = true, rotating = false, wireMesh = false;

  GLint major_version;
  glGetIntegerv(GL_MAJOR_VERSION, &major_version);
  std::cout << "GL_MAJOR_VERSION: " << major_version << std::endl;

  auto scene = std::make_shared<Scene>();
  if (argc > 1) {
    std::string inputFile = argv[1];
    std::string sceneDir = std::filesystem::path(inputFile).parent_path().string();
    auto loader = std::make_shared<SceneLoader>(scene, winWidth, winHeight, sceneDir);
    SceneParser_JSON parser(loader);
    parser.parseFileData(inputFile);
  } else {
    scene
      ->addLight(PointLight(Point3(0.0, 0.0, 5.0), Color(1.f, 1.f, 1.f)))
      ->addShape(std::make_shared<Sphere>(Point3(-3.2, 0.0, 0.0), 1.4, std::make_shared<LambertianShader>(Color(0.8f, 0.3f, 0.7f))))
      ->addShape(std::make_shared<Sphere>(Point3(0.0, 0.0, 0.0), 1.4, std::make_shared<BlinnPhongShader>(Color(0.8f, 0.3f, 0.7f), Color(1.0f, 0.8f, 0.9f), 32.0f)))
      ->addShape(std::make_shared<Sphere>(Point3(3.2, 0.0, 0.0), 1.4, std::make_shared<NormalShader>()));
  }

  Rasterizer rasterizer;
  rasterizer.init("shaders");
  rasterizer.loadScene(scene, 3);
  rasterizer.setWireframe(wireMesh);

  // Initialize camera from loaded scene or fall back to default
  Vec3 m_ogPos(0, 0, 10.0f), m_U(1, 0, 0), m_V(0, 1, 0), m_W(0, 0, 1);
  std::shared_ptr<Camera> perspCam;
  auto cameras = scene->getCameraList();
  if (!cameras.empty()) {
    perspCam = cameras[0];
    m_ogPos = perspCam->getOrigin();
    m_U = perspCam->getU();
    m_V = perspCam->getV();
    m_W = perspCam->getW();
  } else {
    perspCam = std::make_shared<PerspectiveCamera>(m_ogPos, m_U, m_V, m_W, winWidth, winHeight, 1.0f, 1.0f);
    scene->addCamera(perspCam);
  }
  auto orthoCam = std::make_shared<OrthographicCamera>(m_ogPos, m_U, m_V, m_W, winWidth, winHeight, 15.0f);
  Camera *camera = perspCam.get();

  double timeDiff = 0.0, startFrameTime = 0.0, endFrameTime = 0.0;
  std::bitset<GLFW_KEY_LAST + 1> prevKeys, currKeys, justPressed, justReleased;

  /* Loop until the user closes the window */
  while (!glfwWindowShouldClose(window)) {
    endFrameTime = glfwGetTime();
    timeDiff = endFrameTime - startFrameTime;
    startFrameTime = glfwGetTime();

    glm::mat4 activeProjMatrix = usePerspective
                                   ? perspCam->getProjectionMatrix(zNear, zFar)
                                   : orthoCam->getProjectionMatrix(zNear, zFar);

    glm::mat4 modelMatrix(1.0f);
    if (rotating) {
      modelMatrix = glm::rotate(modelMatrix, static_cast<float>(glfwGetTime()), glm::vec3(0.0f, 1.0f, 0.0f));
    }

    rasterizer.render(*camera, activeProjMatrix, modelMatrix);

    glfwSwapBuffers(window);

    // Poll for and process events
    glfwPollEvents();
    // Track what's currently pressed
    for (int key = 0; key <= GLFW_KEY_LAST; key++) currKeys[key] = (glfwGetKey(window, key) == GLFW_PRESS);

    justPressed = currKeys & ~prevKeys;
    justReleased = ~currKeys & prevKeys;


    float moveRatePerFrame = 0.05f, rotateRatePerFrame = 0.01f;

    // control flags
    bool shift = (currKeys[GLFW_KEY_LEFT_SHIFT] || currKeys[GLFW_KEY_RIGHT_SHIFT]), ctrl = (currKeys[GLFW_KEY_LEFT_CONTROL] || currKeys[GLFW_KEY_RIGHT_CONTROL]);
    // translation flags
    bool moveLeft = false, moveRight = false, moveUp = false, moveDown = false, moveForward = false, moveBackward = false;
    // rotation flags
    bool yawLeft = false, yawRight = false, pitchUp = false, pitchDown = false, rollLeft = false, rollRight = false;


    /** MOVEMENT
     * the axes are NOT mutually exclusive to allow for diagonal movement
     * though they are mutually exclusive within each individual axis
     */
    // translation keys
    auto W = currKeys[GLFW_KEY_W],// y-translation
      S = currKeys[GLFW_KEY_S],// x-translation
      A = currKeys[GLFW_KEY_A],// x-translation
      D = currKeys[GLFW_KEY_D],// x-translation
      Q = currKeys[GLFW_KEY_Q],// z-translation
      E = currKeys[GLFW_KEY_E],// z-translation

      UP = currKeys[GLFW_KEY_UP],// y-translation
      DOWN = currKeys[GLFW_KEY_DOWN],// y-translation
      LEFT = currKeys[GLFW_KEY_LEFT],// x-translation
      RIGHT = currKeys[GLFW_KEY_RIGHT],// x-translation

      // rotation keys
      I = currKeys[GLFW_KEY_I],// y-rotation
      K = currKeys[GLFW_KEY_K],// y-rotation
      J = currKeys[GLFW_KEY_J],// x-rotation
      L = currKeys[GLFW_KEY_L],// x-rotation
      U = currKeys[GLFW_KEY_U],// z-rotation
      O = currKeys[GLFW_KEY_O],// z-rotation

      // double time!
      SPACE = currKeys[GLFW_KEY_SPACE];


    // std = translation
    if (shift) {
      // shift = scene translation
      moveLeft = (D || RIGHT);// move scene right
      moveRight = (A || LEFT);// move scene left
      moveUp = (S || DOWN);// move scene down
      moveDown = (W || UP);// move scene up
      moveForward = E;// move scene toward viewer
      moveBackward = Q;// move scene away from viewer
    } else {
      // no shift = camera translation
      moveLeft = (A || LEFT);// move camera left
      moveRight = (D || RIGHT);// move camera right
      moveUp = (W || UP);// move camera up
      moveDown = (S || DOWN);// move camera down
      moveForward = Q;// move camera forward
      moveBackward = E;// move camera backward
    }

    // TODO: make light move with some control (tfgh?)
    // TODO: scene rotation; either rotate every object in the scene or rotate the camera around the center of the scene
    // rotating camera seems more straightforward and shouldn't make a visual difference to the viewer?
    // actually lights will affect it if they don't rotate with the camera. maybe ctrl-shift rotates the camera around the center,
    // and i add yet another rotational control to spin the scene and preserving the camera at a constant location

    // if (shift) {
    //   if (J) {
    //     // translate light left
    //     lightPosWorld -= glm::vec4(camera->getU().to_glm(), 0.0f) * moveRatePerFrame;
    //   } else if (L) {
    //     // translate light right
    //     lightPosWorld += glm::vec4(camera->getU().to_glm(), 0.0f) * moveRatePerFrame;
    //   }
    //   if (I) {
    //     // translate light up
    //     lightPosWorld += glm::vec4(camera->getV().to_glm(), 0.0f) * moveRatePerFrame;
    //   } else if (K) {
    //     // translate light down
    //     lightPosWorld -= glm::vec4(camera->getV().to_glm(), 0.0f) * moveRatePerFrame;
    //   }
    //   if (U) {
    //     // translate light backward
    //     lightPosWorld -= glm::vec4(camera->getW().to_glm(), 0.0f) * moveRatePerFrame;
    //   } else if (O) {
    //     // translate light forward
    //     lightPosWorld += glm::vec4(camera->getW().to_glm(), 0.0f) * moveRatePerFrame;
    //   }
    // } else {
    yawLeft = J;// rotate camera left
    yawRight = L;// rotate camera right
    pitchUp = I;// rotate camera up
    pitchDown = K;// rotate camera down
    rollLeft = U;// rotate camera left
    rollRight = O;// rotate camera right
    // }


    // doubletime!
    if (SPACE) {
      moveRatePerFrame *= 2.0f;
      rotateRatePerFrame *= 2.0f;
    }

    // TRANSLATION
    // X axis
    if (moveLeft) {
      camera->adjustPos(-1, camera->getU(), moveRatePerFrame);
      ppos("mov cam left", camera);
    } else if (moveRight) {
      camera->adjustPos(1, camera->getU(), moveRatePerFrame);
      ppos("mov cam right", camera);
    }

    // Y axis
    if (moveUp) {
      camera->adjustPos(1, camera->getV(), moveRatePerFrame);
      ppos("mov cam up", camera);
    } else if (moveDown) {
      // move down
      camera->adjustPos(-1, camera->getV(), moveRatePerFrame);
      ppos("mov cam down", camera);
    }

    // Z axis
    if (moveForward) {
      camera->adjustPos(1, camera->getW(), moveRatePerFrame);
      ppos("mov cam backward", camera);
    } else if (moveBackward) {
      camera->adjustPos(-1, camera->getW(), moveRatePerFrame);
      ppos("mov cam forward", camera);
    }

    // ROTATION
    if (yawLeft) {
      camera->adjustRot(1, camera->getV(), rotateRatePerFrame);
      ppos("yaw left", camera);
    } else if (yawRight) {
      camera->adjustRot(-1, camera->getV(), rotateRatePerFrame);
      ppos("yaw right", camera);
    }

    if (pitchUp) {
      camera->adjustRot(1, camera->getU(), rotateRatePerFrame);
      ppos("pitch up", camera);
    } else if (pitchDown) {
      camera->adjustRot(-1, camera->getU(), rotateRatePerFrame);
      ppos("pitch down", camera);
    }

    if (rollLeft) {
      camera->adjustRot(1, camera->getW(), rotateRatePerFrame);
      ppos("roll left", camera);
    } else if (rollRight) {
      camera->adjustRot(-1, camera->getW(), rotateRatePerFrame);
      ppos("roll right", camera);
    }

    /** CONTROL KEYS */
    // Reset camera to default position
    if (justPressed[GLFW_KEY_C]) {
      camera
        ->setOrigin(m_ogPos)
        ->setU(m_U)
        ->setV(m_V)
        ->setW(m_W);
      ppos("reset camera", camera);
    }

    // swap wireframe/filled in
    if (justPressed[GLFW_KEY_M]) {
      wireMesh = !wireMesh;
      rasterizer.setWireframe(wireMesh);
      printf("toggled wireframe: %s\n", wireMesh ? "true" : "false");
    }

    // swap perspective mode
    if (justPressed[GLFW_KEY_P]) {
      usePerspective = !usePerspective;
      ppos(((usePerspective ? "Perspective" : "Orthographic") + std::string(" mode enabled.")).c_str(), camera);
    }

    // start/stop rotation
    if (justPressed[GLFW_KEY_R]) {
      rotating = !rotating;
      printf("toggled rotation: %s\n", rotating ? "true" : "false");
    }

    if (currKeys[GLFW_KEY_T]) {
      printf("fps: %f\n", 1.0 / timeDiff);
    }

    if (justPressed[GLFW_KEY_X]) {
      int rtSubproc = fork();
      if (rtSubproc == 0) {
        rasterizer.exportRT("output.png", winWidth, winHeight, 6);
        _exit(0);
      } else {
        printf("Ray tracing image in the background; PID: %d\n", rtSubproc);
      }
    }

    if (justPressed[GLFW_KEY_SLASH]) {
      printf("Camera pos: %s\n", camera->getOrigin().toString().c_str());
      printf("Camera U: %s\n", camera->getU().toString().c_str());
      printf("Camera V: %s\n", camera->getV().toString().c_str());
      printf("Camera W: %s\n", camera->getW().toString().c_str());
      printf("fps: %f\n", 1.0 / timeDiff);
      printf("timeDiff: %f\n", timeDiff);
      printf("frameTime: %f\n", startFrameTime);
      printf(R"(Controls:
        W/A/S/D: move camera up/left/down/right
        Arrow keys: move camera up/left/down/right (same as W/A/S/D)
        Q/E: move camera forward/backward
        Shift + W/A/S/D: move scene up/down/left/right (opposite of camera movement)
        Shift + Arrow keys: move scene up/down/left/right (opposite of camera movement)
        Shift + Q/E: move scene toward/away from viewer (opposite of camera movement)
        Ctrl + W/A/S/D/Q/E: rotate camera in place (pitch/yaw/roll)
        P: switch projection mode
        R: toggle rotation of the model
        T: print fps
        C: reset camera to default position
        /: print camera info & help
        ESC: exit
      )");
    }

    if (justPressed[GLFW_KEY_ESCAPE]) {
      glfwSetWindowShouldClose(window, 1);
    }

    prevKeys = currKeys;
  }

  glfwTerminate();
  return 0;
}
