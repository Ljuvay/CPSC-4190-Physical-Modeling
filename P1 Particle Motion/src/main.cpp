/*
Clemson CPSC 4190 Project 1
Dylan Kauffman

The Ultimate goal of this project is to have a particle boucing within a box subject to gravity

Note: I created my own file setup in order to get more experience with C++ and OpenGL
The Shader.h/.cpp and Camera.h/.cpp are roughly based off  the "learnopengl.com" textbook implementation
*/

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "shader.h"
#include "camera.h"
#include "window.h"
#include "particleSystem.h"
#include "particleRenderer.h"
#include "boxRenderer.h"
#include "particle.h"
#include "cube.h"
#include "physics.h"
#include "input.h"


// We compute DeltaTime and cap it at 60fps to reduce unusual behavior upon large timesteps
float updateDeltaTime(float& lastFrame) {
    float currentFrame = (float)glfwGetTime();
    float deltaTime = currentFrame - lastFrame;
    lastFrame = currentFrame;
    deltaTime = std::min(deltaTime, 0.016f);
    return deltaTime;
}

int main() {
    int SCR_WIDTH = 800, SCR_HEIGHT = 600; // Default Screen Width and Height
    float deltaTime = 0.0f, lastFrame = 0.0f;
    Camera camera(glm::vec3(0.0f, 0.0f, 5.0f));
    Window ourWindow(SCR_WIDTH, SCR_HEIGHT, &camera);

    Shader testShader("shaders/boxvert.glsl", "shaders/boxfrag.glsl");
    Shader particleShader("shaders/particlevert.glsl", "shaders/particlefrag.glsl");

    Cube containingCube;
    containingCube.buildCube();
    boxRenderer ourBoxRenderer(containingCube.vertices, containingCube.indices);
    particleSystem ourParticleSystem;
    ourParticleSystem.summonParticle(false);
    particleRenderer ourParticleRenderer(ourParticleSystem.getParticles());

    glEnable(GL_PROGRAM_POINT_SIZE);

    input::outputInstructions();
    while (!glfwWindowShouldClose(ourWindow.getWindow())) {
        deltaTime = updateDeltaTime(lastFrame);

        glClearColor(0.333f, 0.666f, 1.000f, 1.000f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        input::processInputs(ourWindow.getWindow(), camera, ourParticleSystem, ourParticleRenderer, deltaTime);

        glfwGetFramebufferSize(ourWindow.getWindow(), &SCR_WIDTH, &SCR_HEIGHT);

        glm::mat4 projection = glm::perspective(glm::radians(45.0f), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);
        glm::mat4 view = camera.GetViewMatrix();
        glm::mat4 model = glm::mat4(1.0f);

        ourParticleSystem.updateParticles(deltaTime); // Temporary placeholder for solver type (0 = forward Euler)
        ourParticleRenderer.swapBuffers(ourParticleSystem.getParticles()); // Swap buffers so the particles actually update on screen

        testShader.use();
        testShader.setMat4("model", model);
        testShader.setMat4("view", view);
        testShader.setMat4("projection", projection);
        ourBoxRenderer.drawCube();

        particleShader.use();
        particleShader.setMat4("model", model);
        particleShader.setMat4("view", view);
        particleShader.setMat4("projection", projection);
        ourParticleRenderer.drawParticles();

        glfwSwapBuffers(ourWindow.getWindow());
        glfwPollEvents();
    }

    return 0;
}
