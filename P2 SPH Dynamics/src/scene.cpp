#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <vector>
#include <iostream>
#include <string>

#include "scene.h"
#include "SPHParticleSystem.h"
#include "boundingBox.h"
#include "ParticleRenderer.h"
#include "boundingBoxRenderer.h"
#include "shader.h"
#include "camera.h"
#include "SphParticle.h"
#include "physics.h"
#include "window.h"
#include "collisions.h"
#include "SPHPhys.h"
#include "spatialGrid.h"

const float DEFAULT_BB_MIN = -10.0f;
const float DEFAULT_BB_MAX = 10.0f;
const glm::vec3 DEFAULT_CAM_POS = { 0.0f, 0.0f, 50.0f };

Scene::Scene()
	: _SPHPSys(std::make_unique<SPHParticleSystem>()),
	_BoundingBox(std::make_unique<BoundingBox>(DEFAULT_BB_MIN, DEFAULT_BB_MAX)),
	_PRenderer(std::make_unique<ParticleRenderer<SPHParticle>>()),
	_BBRenderer(std::make_unique<BoundingBoxRenderer>()),
	_Camera(std::make_unique<Camera>())
{
	_Camera->Position = DEFAULT_CAM_POS; // Default cam pos
	pressedLastFrame = false;

	// Temporary particle summoner
	if (_SPHPSys->getParticles().size() < 1000) {
		for (int i = 0; i < 1000; i++) {
			_SPHPSys->summonSPHParticle();
			//std::cout << "summoned particle" << std::endl;
		}
	}

	grid = Phys::Collision::buildGrid(_SPHPSys->getParticles(), abs(DEFAULT_BB_MIN) + abs(DEFAULT_BB_MAX), Phys::SPH::h);

	// Let particles update for a minute so they're not stuck together
	for (int i = 0; i < 100; i++) {
		Phys::Collision::updateGrid(_SPHPSys->getParticles(), grid);
		Phys::SPH::calculateDensity(_SPHPSys->getParticles(), grid);
		Phys::SPH::computePressure(_SPHPSys->getParticles());
		Phys::SPH::computeForces(_SPHPSys->getParticles(), grid);

		// Remove velocity by 90%
		for (SPHParticle& p : _SPHPSys->getParticles()) {
			p.Velocity *= 0.1f;
			p.Velocity += p.Acceleration * 0.001f;
			p.Position += p.Velocity * 0.001f;
		}
		Phys::Collision::boundingBoxCollision(_SPHPSys->getParticles(), 0.001f);
	}

	_Shaders.emplace("boundingBoxShader", std::make_unique<Shader>("shaders/boundingBox_vs.glsl", "shaders/boundingBox_fs.glsl"));
	_Shaders.emplace("SPHParticleShader", std::make_unique<Shader>("shaders/SPHParticle_vs.glsl", "shaders/SPHParticle_fs.glsl"));
}

Scene::~Scene() {

}

// Position Solver
// 1. Integrate Positions
// 2. Handle boundary collisions
// 3. Rebuild occupancy grid
// 4. Recompute density
// 
// Velocity Solver
// 1. Compute pressure
// 2. Compute forces
// 3. Integrate velocity
//
// Updates
// 1. Update perspective
// 2. Update Renderers
void Scene::update(float dt, const Window& window) {
		// -------------------------------------------
		// PRE-UPDATE
		// -------------------------------------------

		// Check inputs
		// Respond to inputs

		// -------------------------------------------
		// POSITION SOLVER
		// -------------------------------------------

		Phys::updatePosition(_SPHPSys->getParticles(), dt);

		Phys::Collision::boundingBoxCollision(_SPHPSys->getParticles(), dt);

		Phys::Collision::updateGrid(_SPHPSys->getParticles(), grid);

		//Phys::SPH::updateNeighbors(_SPHPSys->getParticles(), grid);

		Phys::SPH::calculateDensity(_SPHPSys->getParticles(), grid);

		Phys::SPH::computePressure(_SPHPSys->getParticles());

		Phys::SPH::computeForces(_SPHPSys->getParticles(), grid);

		Phys::updateVelocity(_SPHPSys->getParticles(), dt);

	// -------------------------------------------
	// 		// RENDERER UPDATES
	// -------------------------------------------
	
}

void Scene::render(const Window& window) {
	_Camera->setPerspective((float)window.getWidth() / (float)window.getHeight());
	_BBRenderer->updateGPU(_BoundingBox->getBBVertices(), _BoundingBox->getBBIndices());
	_PRenderer->updateGPU(_SPHPSys->getParticles());

	glm::mat4 projection = glm::perspective(glm::radians(45.0f), _Camera->getPerspective(), 0.1f, 100.0f);
	glm::mat4 view = _Camera->GetViewMatrix();
	glm::mat4 model = glm::mat4(1.0f);

	// Safety check for shaders
	auto s = _Shaders.find("boundingBoxShader");
	if (s == _Shaders.end()) {
		std::cerr << "ERROR CANNOT FIND REFERENECED SHADER" << std::endl;
	}
	s = _Shaders.find("SPHParticleShader");
	if (s == _Shaders.end()) {
		std::cerr << "ERROR CANNOT FIND REFERENCED SHADER" << std::endl;
	}

	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LESS);

	glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
	glDisable(GL_CULL_FACE);
	Shader& boundingBoxShader = *_Shaders.at("boundingBoxShader");
	boundingBoxShader.use();
	boundingBoxShader.setMat4("view", view); // We can make a mat4 container eventually then call the ones we need
	boundingBoxShader.setMat4("model", model);
	boundingBoxShader.setMat4("projection", projection);
	_BBRenderer->drawCube();

	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	Shader& SPHParticleShader = *_Shaders.at("SPHParticleShader");
	SPHParticleShader.use();
	SPHParticleShader.setMat4("view", view);
	SPHParticleShader.setVec3("cameraPos", _Camera->Position);
	SPHParticleShader.setMat4("projection", projection);
	_PRenderer->drawParticles();
}

void Scene::inputHandler(Window& window, float dt) {
	// Camera Inputs 
	GLFWwindow* glfwWindow = window.getWindow();
	if (glfwGetKey(glfwWindow, GLFW_KEY_UP) == GLFW_PRESS)
		_Camera->ProcessInputs(FORWARD, dt);
	if (glfwGetKey(glfwWindow, GLFW_KEY_DOWN) == GLFW_PRESS)
		_Camera->ProcessInputs(BACKWARD, dt);
	if (glfwGetKey(glfwWindow, GLFW_KEY_LEFT) == GLFW_PRESS)
		_Camera->ProcessInputs(LEFT, dt);
	if (glfwGetKey(glfwWindow, GLFW_KEY_RIGHT) == GLFW_PRESS)
		_Camera->ProcessInputs(RIGHT, dt);
	if (glfwGetKey(glfwWindow, GLFW_KEY_SPACE) == GLFW_PRESS)
		_Camera->ProcessInputs(UP, dt);
	if (glfwGetKey(glfwWindow, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS)
		_Camera->ProcessInputs(DOWN, dt);
	if (glfwGetKey(glfwWindow, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
		glfwSetWindowShouldClose(glfwWindow, true);
	}

	if (glfwGetKey(glfwWindow, GLFW_KEY_R) == GLFW_PRESS && !pressedLastFrame) {
		_SPHPSys->clearSPHParticle();
		for (int i = 0; i < 1000; i++) {
			_SPHPSys->summonSPHParticle();
		}
		pressedLastFrame = true;
	}
	if (glfwGetKey(glfwWindow, GLFW_KEY_E) == GLFW_PRESS && !pressedLastFrame) {
		for (int i = 0; i < 100; i++) {
			_SPHPSys->summonSPHParticle();
		}
		pressedLastFrame = true;
	}
	if (glfwGetKey(glfwWindow, GLFW_KEY_V) == GLFW_PRESS && !pressedLastFrame) {
		if (glfwGetKey(glfwWindow, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
			Phys::SPH::viscosity += 0.1f;
		}
		else {
			Phys::SPH::viscosity -= 0.1f;
		}
		pressedLastFrame = true;
		std::cout << "viscosity is now: " << Phys::SPH::viscosity << std::endl;
	}
	if (glfwGetKey(glfwWindow, GLFW_KEY_G) == GLFW_PRESS && !pressedLastFrame) {
		if (glfwGetKey(glfwWindow, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
			Phys::SPH::Gravity.y += 0.1f;
		}
		else {
			Phys::SPH::Gravity.y -= 0.1f;
		}
		pressedLastFrame = true;
		std::cout << "gravity is now: " << Phys::SPH::Gravity.y << std::endl;
	}
	if (glfwGetKey(glfwWindow, GLFW_KEY_D) == GLFW_PRESS && !pressedLastFrame) {
		if (glfwGetKey(glfwWindow, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
			Phys::SPH::restDensity += 100;
		}
		else {
			if (Phys::SPH::restDensity > 101) {
				Phys::SPH::restDensity -= 100;
			}
		}
		pressedLastFrame = true;
		std::cout << "rest density is now: " << Phys::SPH::restDensity << std::endl;
	}
	if (glfwGetKey(glfwWindow, GLFW_KEY_B) == GLFW_PRESS && !pressedLastFrame) {
		if (glfwGetKey(glfwWindow, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
			Phys::SPH::exponent += 0.1f;
		}
		else {
			Phys::SPH::exponent -= 0.1f;
		}
		pressedLastFrame = true;
		std::cout << "exponent is now: " << Phys::SPH::exponent << std::endl;
	}
	if (glfwGetKey(glfwWindow, GLFW_KEY_P) == GLFW_PRESS && !pressedLastFrame) {
		if (glfwGetKey(glfwWindow, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
			Phys::SPH::stiffnessConstant += 1000;
		}
		else {
			if (Phys::SPH::stiffnessConstant > 1001) {
				Phys::SPH::stiffnessConstant -= 1000;
			}
		}
		pressedLastFrame = true;
		std::cout << "stiffness constant is now: " << Phys::SPH::stiffnessConstant << std::endl;
	}
	if (glfwGetKey(glfwWindow, GLFW_KEY_EQUAL) == GLFW_PRESS && !pressedLastFrame) {
		if (glfwGetKey(glfwWindow, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
			Phys::SPH::radius += .1;
		}
		else {
			Phys::SPH::radius -= .1;
		}
		pressedLastFrame = true;
		std::cout << "radius is now: " << Phys::SPH::radius << std::endl;
	}
	if (glfwGetKey(glfwWindow, GLFW_KEY_S) == GLFW_PRESS && !pressedLastFrame) {
		if (glfwGetKey(glfwWindow, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
			Phys::SPH::maxVel += 5.0f;
		}
		else {
			Phys::SPH::maxVel -= 5.0f;
		}
		pressedLastFrame = true;
		std::cout << "max velocty is now: " << Phys::SPH::maxVel << std::endl;
	}
	if (glfwGetKey(glfwWindow, GLFW_KEY_A) == GLFW_PRESS && !pressedLastFrame) {
		if (glfwGetKey(glfwWindow, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
			Phys::SPH::maxAcc += 500.0f;
		}
		else {
			Phys::SPH::maxAcc -= 500.0f;
		}
		pressedLastFrame = true;
		std::cout << "max acceleration is now: " << Phys::SPH::maxAcc << std::endl;
	}
	

	if (glfwGetKey(glfwWindow, GLFW_KEY_R) != GLFW_PRESS && 
		glfwGetKey(glfwWindow, GLFW_KEY_E) != GLFW_PRESS &&
		glfwGetKey(glfwWindow, GLFW_KEY_V) != GLFW_PRESS &&
		glfwGetKey(glfwWindow, GLFW_KEY_G) != GLFW_PRESS &&
		glfwGetKey(glfwWindow, GLFW_KEY_D) != GLFW_PRESS &&
		glfwGetKey(glfwWindow, GLFW_KEY_EQUAL) != GLFW_PRESS &&
		glfwGetKey(glfwWindow, GLFW_KEY_P) != GLFW_PRESS &&
		glfwGetKey(glfwWindow, GLFW_KEY_B) != GLFW_PRESS &&
		glfwGetKey(glfwWindow, GLFW_KEY_S) != GLFW_PRESS &&
		glfwGetKey(glfwWindow, GLFW_KEY_A) != GLFW_PRESS) {
		pressedLastFrame = false;
	}
}