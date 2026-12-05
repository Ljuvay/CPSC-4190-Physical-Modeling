cmake_minimum_required(VERSION 3.16)
project(MyProject LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# GLFW platform fix
set(GLFW_BUILD_WAYLAND OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_X11 ON CACHE BOOL "" FORCE)

# GLFW
add_subdirectory(external/glfw)

# GLAD
add_library(glad external/glad/src/glad.c)
target_include_directories(glad PUBLIC external/glad/include)

# OpenGL
find_package(OpenGL REQUIRED)

# App
add_executable(app
"src/main.cpp"
"src/shader.cpp"
"src/camera.cpp"
"src/boundingBox.cpp"
"src/window.cpp"
"src/scene.cpp"
"src/SPHParticleSystem.cpp"
"src/boundingBoxRenderer.cpp"
"src/SPHPhys.cpp"
"src/collisions.cpp"
)

target_include_directories(app PRIVATE
    external/glad/include
    external/glfw/include
    external/glm
    include
)

target_link_libraries(app PRIVATE
    glfw
    glad
    OpenGL::GL
)

add_custom_command(TARGET app POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/shaders $<TARGET_FILE_DIR:app>/shaders
)
