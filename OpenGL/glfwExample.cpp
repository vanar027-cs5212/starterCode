#include <cstdlib>
#include <iostream>
#include <vector>
#include <bitset>

#include <GL/glew.h>
#include <GLFW/glfw3.h>

#define GLM_FORCE_RADIANS
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"

#include "GLSL.h"

#include "Camera.h"

int CheckGLErrors(const char *s) {
  int errCount = 0;
  GLenum err;
  while ((err = glGetError()) != GL_NO_ERROR) {
    std::cerr << "OpenGL Error (" << s << "): 0x" << std::hex << err << std::dec << std::endl;
    errCount++;
  }
  return errCount;
}

struct vertexData {
    glm::vec3 pos;
    glm::vec3 color;
};

void ppos(const char *msg, Camera *camera) {
  auto pos = camera->getOrigin();
  printf("%s, pos: %f, %f, %f\n", msg, pos.x(), pos.y(), pos.z());
}

int main(void) {
  /* Initialize the library */
  if (!glfwInit()) {
    exit(-1);
  }
  // throw std::runtime_error("Error! initialization of glfw failed!");

  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
  glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

  /* Create a windowed mode window and its OpenGL context */
  int winWidth = 1000;
  float aspectRatio = 1.0;// 16.0 / 9.0; // winWidth / (float)winHeight;
  int winHeight = winWidth / aspectRatio;

  GLFWwindow *window =
    glfwCreateWindow(winWidth, winHeight, "GLFW Example", NULL, NULL);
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
  glClearColor(0.4, 0.2, 0.6, 1.0);

  int fb_width, fb_height;
  glfwGetFramebufferSize(window, &fb_width, &fb_height);
  glViewport(0, 0, fb_width, fb_height);

  // Need to set a projection matrix that fits the aspect ratio set
  // by the window frame.
  //
  // The ortho parameters, in order: left, right, bottom, top, zNear, zFar
  // float halfWidth = 15.0 / 2.0;
  // float halfHeight = halfWidth / aspectRatio;
  // float left = -halfWidth;
  // float right = halfWidth;
  // float bottom = -halfHeight;
  // float top = halfHeight;
  // float near = -5.0f;
  // float far = 5.0f;
  // glm::mat4 orthoMatrix =
  //   glm::ortho(-halfWidth, halfWidth, -halfHeight, halfHeight, near, far);
  // float fov = glm::radians(45.0f);
  // glm::mat4 perspMatrix = glm::perspective(fov, aspectRatio, zNear, zFar);
  // Clipping distances sent to Camera getProjection
  float zNear = 0.1f;
  float zFar = 100.0f;

  // Toggle flag: start in perspective (or false for ortho)
  bool usePerspective = true,
       rotating = false;

  GLint major_version;
  glGetIntegerv(GL_MAJOR_VERSION, &major_version);
  std::cout << "GL_MAJOR_VERSION: " << major_version << std::endl;

  /* MAKE TRIANGLE VBO*/
  GLuint m_triangleVBO[2];
  // create a Vertex Array Buffer to hold our triangle data
  glGenBuffers(1, m_triangleVBO);
  glBindBuffer(GL_ARRAY_BUFFER, m_triangleVBO[0]);

  // this is the actual triangle data that will be copied to
  // the GPU memory
  std::vector<vertexData> noProjectData{ // data that doesn't need projection to appear trianglish (for passthrough)
    {
      glm::vec3(-0.5f, -0.5f, 0.0f),// V0
      glm::vec3(0.1529f, 0.9608f, 0.5569f)// V0 color (#27F58E)
    },
    {
      glm::vec3(0.5f, -0.5f, 0.0f),// V1
      glm::vec3(0.5569f, 0.1529f, 0.9608f)// V1 color (#8E27F5)
    },
    {
      glm::vec3(0.0f, 0.5f, 0.0f),// V2
      glm::vec3(0.9608f, 0.5569f, 0.1529f)// V2 color (#F58E27)
    }
  };

  std::vector<vertexData> modelData{
    {
      glm::vec3(-3.0f, -3.0f, 0.0f),// V0
      glm::vec3(0.717647f, 0.368627f, 1.f)// V0 color (#B75EFF)
    },
    {
      glm::vec3(3.0f, -3.0f, 0.0f),// V1
      glm::vec3(1.0f, 0.717647f, 0.368627f)// V1 color (#FFB75E)
    },
    {
      glm::vec3(0.0f, 3.0f, 0.0f),// V2
      glm::vec3(0.368627f, 0.717647f, 1.0f)// V2 color (#5EB7FF)
    }
  };

  int numBytes = modelData.size() * sizeof(vertexData);

  // copy the numBytes from modelData t the GPU and store in
  // the currently bound VBO
  glBufferData(GL_ARRAY_BUFFER, numBytes, modelData.data(), GL_STATIC_DRAW);
  glBindBuffer(GL_ARRAY_BUFFER, 0);

  // once copied, we no longer need the data on the host
  modelData.clear();
  /* MAKE TRIANGLE VAO */
  GLuint m_VAO;
  // create a vertex array object that will map the attributes in
  // our vertex buffer to different location attributes for our
  // shaders
  glGenVertexArrays(1, &m_VAO);
  glBindVertexArray(m_VAO);

  // VAO details here - we now have 2 attributes
  glBindBuffer(GL_ARRAY_BUFFER, m_triangleVBO[0]);
  // attr 0: Position of the vertex
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), 0);
  // attr 1: Color of the vertex
  glEnableVertexAttribArray(1);
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), (const GLvoid *)12);
  // bind
  glBindVertexArray(0);

  /* CREATE SHADERS*/
  // Create a shader using my GLSLObject class
  sivelab::GLSLObject shader;
  shader.addShader("shaders/vertexShader_withMatrixTransformation.glsl",
    sivelab::GLSLObject::VERTEX_SHADER);
  shader.addShader("shaders/fragmentShader_barycentricInterpolation.glsl",
    sivelab::GLSLObject::FRAGMENT_SHADER);
  shader.createProgram();

  // Uniform transformation matrices
  GLuint projMatrixID, viewMatrixID, modelMatrixID;
  projMatrixID = shader.createUniform("projMatrix");
  viewMatrixID = shader.createUniform("viewMatrix");
  modelMatrixID = shader.createUniform("modelMatrix");

  // Camera attributes
  Vec3 m_ogPos(0, 0, 10.0f), m_viewDir(0, 0, -1);
  Vec3 m_U(1, 0, 0), m_V(0, 1, 0), m_W(0, 0, 1);

  Camera *perspCam = new PerspectiveCamera(m_ogPos, m_U, m_V, m_W, winWidth, winHeight, 1.0f, 1.0f),
         *orthoCam = new OrthographicCamera(m_ogPos, m_U, m_V, m_W, winWidth, winHeight, 15.0f),
         *camera = perspCam;

  double timeDiff = 0.0,
         startFrameTime = 0.0, endFrameTime = 0.0;

  std::bitset<GLFW_KEY_LAST + 1> prevKeys, currKeys, justPressed, justReleased;

  /* Loop until the user closes the window */
  while (!glfwWindowShouldClose(window)) {
    endFrameTime = glfwGetTime();
    timeDiff = endFrameTime - startFrameTime;
    startFrameTime = glfwGetTime();

    // Clear the window's buffer (or clear the screen to our
    // background color)
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


    // create the view matrix from our camera data
    glm::mat4 viewMatrix = camera->getViewMatrix();

    glm::mat4 modelMatrix = glm::mat4(1.0f);
    if (rotating) {
      modelMatrix = glm::rotate(modelMatrix, (float)glfwGetTime(), glm::vec3(0.0f, 1.0f, 0.0f));
    }
    /* Render your objects here */
    shader.activate();

    glm::mat4 activeProjMatrix = usePerspective ? perspCam->getProjectionMatrix(zNear, zFar) : orthoCam->getProjectionMatrix(zNear, zFar);

    // copy from the host to the device the view matrix and the projection matrix
    glUniformMatrix4fv(projMatrixID, 1, GL_FALSE, glm::value_ptr(activeProjMatrix));
    glUniformMatrix4fv(viewMatrixID, 1, GL_FALSE, glm::value_ptr(viewMatrix));
    glUniformMatrix4fv(modelMatrixID, 1, GL_FALSE, glm::value_ptr(modelMatrix));

    glBindVertexArray(m_VAO);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glBindVertexArray(0);
    shader.deactivate();

    // Swap the front and back buffers
    glfwSwapBuffers(window);

    /* Poll for and process events */
    glfwPollEvents();
    // Track what's currently pressed
    for (int key = 0; key <= GLFW_KEY_LAST; ++key) currKeys[key] = (glfwGetKey(window, key) == GLFW_PRESS);

    justPressed = currKeys & ~prevKeys;
    justReleased = ~currKeys & prevKeys;


    float moveRatePerFrame = 0.05;

    auto shift = (currKeys[GLFW_KEY_LEFT_SHIFT] || currKeys[GLFW_KEY_RIGHT_SHIFT]);

    /** MOVEMENT
     * the axes are NOT mutually exclusive to allow for diagonal movement
     * though they are mutually exclusive within each individual axis
     */
    auto W = currKeys[GLFW_KEY_W],
         A = currKeys[GLFW_KEY_A],
         S = currKeys[GLFW_KEY_S],
         D = currKeys[GLFW_KEY_D],
         Q = currKeys[GLFW_KEY_Q],
         E = currKeys[GLFW_KEY_E],
         LEFT = currKeys[GLFW_KEY_LEFT],
         RIGHT = currKeys[GLFW_KEY_RIGHT],
         UP = currKeys[GLFW_KEY_UP],
         DOWN = currKeys[GLFW_KEY_DOWN];

    auto moveLeft = (!shift && (A || LEFT) || shift && (D || RIGHT)),// move camera left (move scene right)
      moveRight = (!shift && (D || RIGHT) || shift && (A || LEFT)),// move camera right (move scene left)
      moveUp = (!shift && (W || UP) || shift && (S || DOWN)),// move camera up (move scene down)
      moveDown = (!shift && (S || DOWN) || shift && (W || UP)),// move camera down (move scene up)
      moveForward = (!shift && Q) || (shift && E),// move camera forward (move scene toward viewer)
      moveBackward = (!shift && E) || (shift && Q);// move camera backward (move scene away from viewer)

    // TODO: rotate along each axis w ctrl-wasd to spin camera around camPsos and
    // ctrl-shift-wasd to spin camera around scene center (how?)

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
      ppos("mov cam forward", camera);
    } else if (moveBackward) {
      camera->adjustPos(-1, camera->getW(), moveRatePerFrame);
      ppos("mov cam backward", camera);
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

    // swap perspective mode
    if (justPressed[GLFW_KEY_P]) {
      usePerspective = true;
      ppos("Perspective mode enabled.", camera);
    } else if (justPressed[GLFW_KEY_O]) {
      usePerspective = false;
      ppos("Orthographic mode enabled.", camera);
    }

    if (justPressed[GLFW_KEY_R]) {
      rotating = !rotating;
      printf("toggled rotation: %s\n", rotating ? "true" : "false");
    }

    if (currKeys[GLFW_KEY_T]) {
      printf("fps: %f\n", 1.0 / timeDiff);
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
        P: switch to perspective projection
        O: switch to orthographic projection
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
