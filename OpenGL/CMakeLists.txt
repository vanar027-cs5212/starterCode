include_directories(${CMAKE_SOURCE_DIR}/src)
include_directories(${CMAKE_SOURCE_DIR}/renderlib)

add_executable (mainRasterizer
  mainRasterizer.cpp
  GLSL.cpp GLSL.h
  Rasterizer.cpp Rasterizer.h
)

target_link_libraries (mainRasterizer PRIVATE GLEW::GLEW)
target_link_libraries (mainRasterizer PRIVATE glfw)
target_link_libraries(mainRasterizer PRIVATE renderlib)

if(APPLE)
    target_link_libraries(mainRasterizer PRIVATE
        "-framework OpenGL"
        "-framework Cocoa"
        "-framework IOKit"
        "-framework CoreVideo"
    )
else()
    target_link_libraries(mainRasterizer PRIVATE OpenGL::GL)
endif()

target_link_libraries (mainRasterizer PRIVATE PNG::PNG)
target_link_libraries (mainRasterizer PRIVATE ZLIB::ZLIB)

# Copy the entire shaders directory to the executable's output directory on every build
add_custom_command(
    TARGET mainRasterizer POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders"
        "$<TARGET_FILE_DIR:mainRasterizer>/shaders"
    COMMENT "Copying GLSL shaders to build directory..."
)
