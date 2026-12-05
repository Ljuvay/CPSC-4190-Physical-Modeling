// Clemson CPSC 4190
// Project 3 - Soft Body Dynamics (:
//
// Dylan Kauffman

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include "shader.h"

#include "scene.h"
#include "softBodyScene.h"
#include "window.h"

const int DEFAULT_WINDOW_WIDTH = 800;
const int DEFAULT_WINDOW_HEIGHT = 600;

const float FIXED_DT = 0.006f;

static void instructionsMsg() {
    std::cout << "---SOFT BODY PARTICLE SIMULATION---" << std::endl;
    std::cout << "By Dylan Kauffman\n" << std::endl;
    std::cout << "---Simulation Controls---" << std::endl;
    std::cout << "s/S -/+ Strut Force" << std::endl;
    std::cout << "v/V -/+ Strut Friction" << std::endl;
    std::cout << "R - Reset Mesh" << std::endl;
    std::cout << "P - Pause Simulation" << std::endl;
    std::cout << "Esc - Exit" << std::endl << std::endl;
    std::cout << "---Camera Controls---" << std::endl;
    std::cout << "C - Reset Camera Rotation" << std::endl;
    std::cout << "UP/DOWN/LEFT/RIGHT Arrow - Move Camera forward/backward/left/right" << std::endl;
    std::cout << "SPACE/Ctrl - Move Camera up/down" << std::endl;
}

int main() {
    Window window(DEFAULT_WINDOW_WIDTH, DEFAULT_WINDOW_HEIGHT);
    Scene* scene = new softBodyScene();
    scene->init();
    window.setScene(scene);

    float lastFrame = glfwGetTime();
    float frameAccumulator = 0.0f;

    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    instructionsMsg();

    // Minimal main loop
    while (!glfwWindowShouldClose(window.getWindow())) 
    {
        float currentFrame = glfwGetTime();
        float frameTime = currentFrame - lastFrame;
        lastFrame = currentFrame;
        if (frameTime >= 0.05) { frameTime = 0.05f; }

        frameAccumulator += frameTime;
        if (frameAccumulator > FIXED_DT * 3) {
            frameAccumulator = FIXED_DT * 3;
        }

        window.beginFrame();

        while (frameAccumulator >= FIXED_DT) {
            scene->inputHandler(window, FIXED_DT);
            scene->update(FIXED_DT, window);
            frameAccumulator -= FIXED_DT;
        }

        scene->render(window);

        window.endFrame();
    }

    //delete scene;
    return 0;
}
