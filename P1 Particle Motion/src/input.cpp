#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include "input.h"
#include "camera.h"
#include "physics.h"

#include <iostream>
#include <iomanip>


namespace input {
    static bool pressedLastFrame = false;
    static bool wireFrame = false;
    double incrementAmplifier = 0.0;

    void outputInstructions() {
        // Introduction
        std::cout << "Bouncing Particles Simulator" << std::endl << "By: Dylan Kauffman" << std::endl << std::endl;

        // Camera Controls
        std::cout << "Camera Controls" << std::endl << "'w' - Camera forward" << std::endl << "'s' - Camera Backward" << std::endl << "'a' - Camera Left"
            << std::endl << "'d' - Camera Right" << std::endl << "'space' - Camera Scene Up" << std::endl << "'ctrl' - Camera Scene Down" << std::endl << std::endl;

        // Simulation Controls
        std::cout << "Simulation Controls:" << std::endl << "'esc' - close program" << std::endl << "'c'/'C' - Decrease/Increase Coefficient of Restitution (Default 0.9)"
            << std::endl << "'g'/'G' - Decrease/Increase Magnitude of Gravity (Default -9.81)" << std::endl << "'e' - Summon 100 Particles" << std::endl
            << "'r' - Reset Particles" << std::endl << "'B' - Forward Euler (default)"
            << std::endl << "'b' - Backward Euler" << std::endl << "'L' - Leap Frog" << std::endl << std::endl;

        // Extra Controls
        std::cout << "Extra Controls:" << std::endl << "'tab' - Enable/Disable Wire Frame Mode" << std::endl << "'Up' - Increase Increment Amount by 0.1"
            << std::endl << "'Down' - Decrease Increment Amount by 0.1" << std::endl << std::endl;
    }

    void processInputs(GLFWwindow* window, Camera& ourCamera, particleSystem& ourParticleSystem, particleRenderer& ourParticleRenderer, float deltaTime) {

        // Camera Inputs 
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
            ourCamera.ProcessInputs(FORWARD, deltaTime);
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
            ourCamera.ProcessInputs(BACKWARD, deltaTime);
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
            ourCamera.ProcessInputs(LEFT, deltaTime);
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
            ourCamera.ProcessInputs(RIGHT, deltaTime);
        if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
            ourCamera.ProcessInputs(UP, deltaTime);
        if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS)
            ourCamera.ProcessInputs(DOWN, deltaTime);

        // Simulation Control Inputs
        // Summon 100 particles upon pressing the 'e' key
        if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS && pressedLastFrame == false) {
            pressedLastFrame = true;
            for (int i = 0; i < 100; i++) {
                ourParticleSystem.summonParticle(true);
            }
            std::cout << "Summoning 100 Particles, total particle count is now: " << ourParticleSystem.getParticles().size() << std::endl;
        }
        // Reset the simulation with initial position and velocity upon pressing the 'r' key
        if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS && pressedLastFrame == false) {
            ourParticleSystem.clearParticles();
            ourParticleSystem.setDefaultPosVel();
            ourParticleSystem.summonParticle(false);
            ourParticleRenderer.swapBuffers(ourParticleSystem.getParticles());
            outputInstructions();
            phys::Gravity = { 0.0f, -9.8f, 0.0f };
            phys::restitution = 0.9f;
            pressedLastFrame = true;
        }
        // Close the simulation upon pressing the 'esc' key
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
            glfwSetWindowShouldClose(window, true);
        }
        // Increase/Decrease the coefficient of restitution upon pressing the 'C'/'c' key
        if (glfwGetKey(window, GLFW_KEY_C) == GLFW_PRESS && pressedLastFrame == false) {
            if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
                phys::restitution += 0.1f + incrementAmplifier;
            }
            else {
                phys::restitution -= 0.1f + incrementAmplifier;
            }
            pressedLastFrame = true;
            std::cout << std::setprecision(2) << "Restitution val: " << phys::restitution << std::endl;
        }
        // Increase/Decrease the magnitude of gravity upon pressing the 'G'/'g' key
        if (glfwGetKey(window, GLFW_KEY_G) == GLFW_PRESS && pressedLastFrame == false) {
            if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
                phys::Gravity.y += 0.1f + incrementAmplifier;
            }
            else {
                phys::Gravity.y -= 0.1f + incrementAmplifier;
            }
            pressedLastFrame = true;
            std::cout << std::setprecision(3) << "Gravity val: " << phys::Gravity.y << std::endl;
        }

        // Change Solver Mode 'B' = Forward Euler, 'b' = Backward Euler, 'L' = Leap Frog
        if (glfwGetKey(window, GLFW_KEY_B) == GLFW_PRESS && pressedLastFrame == false) {
            // Convert velocity if switching from leapfrog solver
            if (ourParticleSystem.getSolverType() == 2) {
                for (particle& p : ourParticleSystem.getParticles()) {
                    p.vel = p.vel_half + 0.5f * deltaTime * p.acc;
                }
            }
            if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
                ourParticleSystem.setSolverType(0);
                std::cout << "Solver type is now Forward Euler" << std::endl;
            }
            else {
                ourParticleSystem.setSolverType(1);
                std::cout << "Solver Type is now Backward Euler" << std::endl;
            }
            pressedLastFrame = true;
        }
        else if (glfwGetKey(window, GLFW_KEY_L) == GLFW_PRESS && glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS && pressedLastFrame == false) {
            // Convert velocity for leapfrog solver
            if (ourParticleSystem.getSolverType() != 2) {
                for (particle& p : ourParticleSystem.getParticles()) {
                    p.acc = phys::Gravity;
                    p.vel_half = p.vel + 0.5f * deltaTime * p.acc;
                }
            }
            ourParticleSystem.setSolverType(2);
            pressedLastFrame = true;
            std::cout << "Solver Type is now Leap Frog" << std::endl;
        }

        // Extra Settings
        // Increase the increment in which gravity and restitution increase
        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS && pressedLastFrame == false) {
            input::incrementAmplifier += 0.1;
            std::cout << "Increment Value Increased to: " << 0.1 + incrementAmplifier << std::endl;
            pressedLastFrame = true;
        }
        else if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS && pressedLastFrame == false) {
            input::incrementAmplifier -= 0.1;
            std::cout << "Increment Value Decreased to: " << 0.1 + incrementAmplifier << std::endl;
            pressedLastFrame = true;
        }

        // Change between Wire Frame and Fill Mode
        if (glfwGetKey(window, GLFW_KEY_TAB) == GLFW_PRESS && pressedLastFrame == false) {
            if (wireFrame == false) {
                glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
                input::wireFrame = true;
                std::cout << "Wire Frame Mode Enabled" << std::endl;
            }
            else {
                glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
                input::wireFrame = false;
                std::cout << "Wire Frame Mode Disabled" << std::endl;
            }
            pressedLastFrame = true;
        }

        // Reset pressedLastFrame variable
        if (glfwGetKey(window, GLFW_KEY_G) != GLFW_PRESS &&
            glfwGetKey(window, GLFW_KEY_C) != GLFW_PRESS &&
            glfwGetKey(window, GLFW_KEY_E) != GLFW_PRESS &&
            glfwGetKey(window, GLFW_KEY_R) != GLFW_PRESS &&
            glfwGetKey(window, GLFW_KEY_B) != GLFW_PRESS &&
            glfwGetKey(window, GLFW_KEY_L) != GLFW_PRESS &&
            glfwGetKey(window, GLFW_KEY_UP) != GLFW_PRESS &&
            glfwGetKey(window, GLFW_KEY_DOWN) != GLFW_PRESS &&
            glfwGetKey(window, GLFW_KEY_TAB) != GLFW_PRESS){
            pressedLastFrame = false;
        }

        

    }

}