#ifndef INPUT_H
#define INPUT_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include "camera.h"
#include "particleSystem.h"
#include "particleRenderer.h"

namespace input {
	void outputInstructions();
	void processInputs(GLFWwindow* window, Camera& ourCamera, particleSystem& ourParticleSystem, particleRenderer& ourParticleRenderer, float deltaTime);
};


#endif