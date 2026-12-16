include_directories(${CMAKE_SOURCE_DIR}/src)

find_package(OpenMP)
find_package(nlohmann_json CONFIG REQUIRED)

# Set up renderlib
add_library(renderlib
AABB.h
BVHNode.h BVHNode.cpp
Camera.h Camera.cpp
Color.h
Framebuffer.h Framebuffer.cpp
PointLight.h
Ray.h
ISceneLoader.h
Scene.h Scene.cpp
SceneLoader.h
SceneParser_JSON.h SceneParser_JSON.cpp
Vec3.h
# Shaders
Shader.h
SolidShader.h
LambertianShader.h
BlinnPhongShader.h
DiffuseShader.h
EmitterShader.h
MirrorShader.h
# Shapes
Shape.h
Mesh.h Mesh.cpp
Sphere.h Sphere.cpp
Triangle.h Triangle.cpp
TransformedShape.h
)

# Link renderlib to external libs
target_link_libraries(renderlib PUBLIC cs4212-util)
target_link_libraries(renderlib PUBLIC PNG::PNG)
target_link_libraries(renderlib PUBLIC ZLIB::ZLIB)
target_link_libraries(renderlib PUBLIC nlohmann_json::nlohmann_json)

if (OpenMP_CXX_FOUND)
  target_link_libraries(renderlib PUBLIC OpenMP::OpenMP_CXX)
endif()

# Create executables & link to renderlib [which links to other needed libs]
add_executable(main main.cpp)
target_link_libraries(main renderlib)

add_executable(tmp tmp.cpp)
target_link_libraries(tmp renderlib)

add_executable(triangleChallenge triangleChallenge.cpp)
target_link_libraries(triangleChallenge renderlib)
add_custom_command(
  TARGET triangleChallenge POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_if_different
          ${CMAKE_CURRENT_SOURCE_DIR}/trilist.dat
          $<TARGET_FILE_DIR:triangleChallenge>/trilist.dat
)

add_executable(triangleSpeedTest triangleSpeedTest.cpp)
target_link_libraries(triangleSpeedTest renderlib)

add_executable(triangleBVHSpeedTest triangleBVHSpeedTest.cpp)
target_link_libraries(triangleBVHSpeedTest renderlib)

add_executable(loadJson loadJson.cpp)
target_link_libraries(loadJson PRIVATE renderlib)
