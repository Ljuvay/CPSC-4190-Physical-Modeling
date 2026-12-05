// Clemson CPSC 4190
// Project 2 - SPH Particle Dynamics
//
// Dylan Kauffman

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include "shader.h"

#include "scene.h"
#include "window.h"

const int DEFAULT_WINDOW_WIDTH = 800;
const int DEFAULT_WINDOW_HEIGHT = 600;

const float FIXED_DT = 0.016f;

void instructionsMsg() {
    std::cout << "---SPH PARTICLE SIMULATION---" << std::endl;
    std::cout << "By Dylan Kauffman" << std::endl;
    std::cout << "UP/DOWN/LEFT/RIGHT Arrow - Move Camera" << std::endl;
    std::cout << "SPACE/Ctrl - Move up/down" << std::endl << std::endl;
    std::cout << "E - Emit 100 particles" << std::endl;
    std::cout << "R - Reset particles" << std::endl;
    std::cout << "Esc - Exit" << std::endl << std::endl;
    std::cout << "g/G -/+ Gravity" << std::endl;
    std::cout << "v/V -/+ Viscosity" << std::endl;
    std::cout << "p/P -/+ Stiffness Coefficient" << std::endl;
    std::cout << "d/D -/+ Rest Density" << std::endl;
    std::cout << "b/B -/+ Pressure Exponent" << std::endl;
    std::cout << "s/S -/+ Max Velocity" << std::endl;
    std::cout << "a/A -/+ Max Acceleration" << std::endl;
}

int main() {
    Window window(DEFAULT_WINDOW_WIDTH, DEFAULT_WINDOW_HEIGHT);
    Scene scene;
    window.setScene(&scene);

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

        window.beginFrame();

        while (frameAccumulator >= FIXED_DT) {
            scene.inputHandler(window, FIXED_DT);
            scene.update(FIXED_DT, window);
            frameAccumulator -= FIXED_DT;
        }

        scene.render(window);

        window.endFrame();
    }

    //glfwTerminate();
    return 0;
}
