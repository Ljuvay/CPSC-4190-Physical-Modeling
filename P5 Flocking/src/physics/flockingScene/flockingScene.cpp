#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <memory>
#include <vector>
#include <string>

#include "scene.h"
#include "flockingScene.h"
#include "flockingSystem.h"
#include "flockingParticle.h"

flockingScene::~flockingScene() {}

void flockingScene::init()
{
	_fSystem = std::make_unique<flockingSystem>();

	_Camera->Position = f_sceneSettings.defaultCamPos;

	_RManager->addMesh("resources/models/cube.obj", "cube");
	_RManager->addShader("resources/shaders/boundingBox_vs.glsl", "resources/shaders/boundingBox_fs.glsl", "boundingBoxShader");
	_RManager->addShader("resources/shaders/billboardParticle_vs.glsl", "resources/shaders/billboardParticle_fs.glsl", "particleShader");
	_RManager->addParticles("flockParticles");

	float scale = _fSystem->getBBScale();
	auto& boundingBox = _RManager->getMeshData("cube");
	for (Vertex& n : boundingBox.vertices) {
		n.position *= scale;
	}

	_fSystem->summonFlock();

	for (int i = 0; i < _RManager->getParticleData("flockParticles").size(); i++) {
		_RManager->getParticleData("flockParticles").at(i).color = _fSystem->getParticles().at(i).color;
		_RManager->getParticleData("flockParticles").at(i).radius = _fSystem->getParticles().at(i).radius;
	}
}

void flockingScene::update(float dt, const Window& window)
{
	// Physics Updates

	if (!f_sceneSettings.paused) {
		_fSystem->updateParticles(dt);
	}

	// Update for rendering

	auto& particles = _RManager->getParticleData("flockParticles");
	auto& fP = _fSystem->getParticles();

	if (particles.size() != fP.size()) {
		particles.clear();
		particles.resize(fP.size());
		for (size_t i = 0; i < fP.size(); i++) {
			particles[i].color = fP[i].color;
			particles[i].radius = fP[i].radius;
		}
	}

	for (size_t i = 0; i < fP.size(); i++) {
		particles[i].position = fP[i].position;
	}

}

void flockingScene::render(const Window& window)
{
	_MRenderer->updateGPU(_RManager->getMeshData("cube").vertices, _RManager->getMeshData("cube").indices);
	_Camera->setPerspective((float)window.getWidth() / (float)window.getHeight());

	glm::mat4 projection = glm::perspective(glm::radians(45.0f), _Camera->getPerspective(), 0.1f, 100.0f);
	glm::mat4 view = _Camera->GetViewMatrix();
	glm::mat4 model = glm::mat4(1.0f);

	glEnable(GL_DEPTH_TEST);
	glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
	glDisable(GL_CULL_FACE);

	Shader& boundingBoxShader = _RManager->getShaderData("boundingBoxShader");
	boundingBoxShader.use();
	boundingBoxShader.setMat4("view", view);
	boundingBoxShader.setMat4("model", model);
	boundingBoxShader.setMat4("projection", projection);
	_MRenderer->drawMesh();

	_PRenderer->updateGPU(_RManager->getParticleData("flockParticles"));

	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

	Shader& particleShader = _RManager->getShaderData("particleShader");
	particleShader.use();
	particleShader.setMat4("view", view);
	particleShader.setMat4("model", model);
	particleShader.setMat4("projection", projection);
	_PRenderer->drawPoints();
}

void flockingScene::inputHandler(Window& window, float dt)
{
	GLFWwindow* glfwWindow = window.getWindow();
	if (glfwGetKey(glfwWindow, GLFW_KEY_UP) == GLFW_PRESS) _Camera->ProcessInputs(FORWARD, dt);
	if (glfwGetKey(glfwWindow, GLFW_KEY_DOWN) == GLFW_PRESS) _Camera->ProcessInputs(BACKWARD, dt);
	if (glfwGetKey(glfwWindow, GLFW_KEY_LEFT) == GLFW_PRESS) _Camera->ProcessInputs(LEFT, dt);
	if (glfwGetKey(glfwWindow, GLFW_KEY_RIGHT) == GLFW_PRESS) _Camera->ProcessInputs(RIGHT, dt);
	if (glfwGetKey(glfwWindow, GLFW_KEY_SPACE) == GLFW_PRESS) _Camera->ProcessInputs(UP, dt);
	if (glfwGetKey(glfwWindow, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS) _Camera->ProcessInputs(DOWN, dt);

	if (glfwGetKey(glfwWindow, GLFW_KEY_ESCAPE) == GLFW_PRESS) glfwSetWindowShouldClose(glfwWindow, true);
	
	if (glfwGetKey(glfwWindow, GLFW_KEY_R) == GLFW_PRESS && pressedLastFrame == false) 
	{ 
		_fSystem->resetFlock();
		pressedLastFrame = true;
	}
	if (glfwGetKey(glfwWindow, GLFW_KEY_T) == GLFW_PRESS && pressedLastFrame == false)
	{
		_Camera->resetRotation();
	}
	if (glfwGetKey(glfwWindow, GLFW_KEY_P) == GLFW_PRESS && pressedLastFrame == false)
	{
		if(f_sceneSettings.paused == true){
			f_sceneSettings.paused = false;
		}
		else {
			f_sceneSettings.paused = true;
		}
		pressedLastFrame = true;
	}

	if (glfwGetKey(glfwWindow, GLFW_KEY_C) == GLFW_PRESS && pressedLastFrame == false) {
		if (glfwGetKey(glfwWindow, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
			_fSystem->processInputs(inputType::RESTITUTION, 0.05);
		}		
		else {
			_fSystem->processInputs(inputType::RESTITUTION, -0.05);
		}
		pressedLastFrame = true;
	}
	if (glfwGetKey(glfwWindow, GLFW_KEY_S) == GLFW_PRESS && pressedLastFrame == false) {
		if (glfwGetKey(glfwWindow, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
			_fSystem->processInputs(inputType::STICKINESS, 0.05);
		}
		else {
			_fSystem->processInputs(inputType::STICKINESS, -0.05);
		}
		pressedLastFrame = true;
	}
	if (glfwGetKey(glfwWindow, GLFW_KEY_Z) == GLFW_PRESS && pressedLastFrame == false) {
		if (glfwGetKey(glfwWindow, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
			_fSystem->processInputs(inputType::CENTERING, 0.05);
		}
		else {
			_fSystem->processInputs(inputType::CENTERING, -0.05);
		}
		pressedLastFrame = true;
	}
	if (glfwGetKey(glfwWindow, GLFW_KEY_X) == GLFW_PRESS && pressedLastFrame == false) {
		if (glfwGetKey(glfwWindow, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
			_fSystem->processInputs(inputType::AVOIDANCE, 0.05);
		}
		else {
			_fSystem->processInputs(inputType::AVOIDANCE, -0.05);
		}
		pressedLastFrame = true;
	}
	if (glfwGetKey(glfwWindow, GLFW_KEY_V) == GLFW_PRESS && pressedLastFrame == false) {
		if (glfwGetKey(glfwWindow, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
			_fSystem->processInputs(inputType::VEL_MATCHING, 0.05);
		}
		else {
			_fSystem->processInputs(inputType::VEL_MATCHING, -0.05);
		}
		pressedLastFrame = true;
	}
	if (glfwGetKey(glfwWindow, GLFW_KEY_E) == GLFW_PRESS && pressedLastFrame == false) {
		if (glfwGetKey(glfwWindow, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
			_fSystem->processInputs(inputType::RANGE, 0.05);
		}
		else {
			_fSystem->processInputs(inputType::RANGE, -0.05);
		}
		pressedLastFrame = true;
	}
	if (glfwGetKey(glfwWindow, GLFW_KEY_Q) == GLFW_PRESS && pressedLastFrame == false) {
		if (glfwGetKey(glfwWindow, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
			_fSystem->processInputs(inputType::RANGE_AMP, 0.05);
		}
		else {
			_fSystem->processInputs(inputType::RANGE_AMP, -0.05);
		}
		pressedLastFrame = true;
	}
	if (glfwGetKey(glfwWindow, GLFW_KEY_W) == GLFW_PRESS && pressedLastFrame == false) {
		if (glfwGetKey(glfwWindow, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
			_fSystem->processInputs(inputType::FLOCKSIZE, 50.0);
		}
		else {
			_fSystem->processInputs(inputType::FLOCKSIZE, -50.0);
		}
		pressedLastFrame = true;
	}
	if (glfwGetKey(glfwWindow, GLFW_KEY_N) == GLFW_PRESS && pressedLastFrame == false) {
		if (glfwGetKey(glfwWindow, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
			_fSystem->processInputs(inputType::ANGLE_FOV, 0.5);
		}
		else {
			_fSystem->processInputs(inputType::ANGLE_FOV, -0.5);
		}
		pressedLastFrame = true;
	}
	if (glfwGetKey(glfwWindow, GLFW_KEY_M) == GLFW_PRESS && pressedLastFrame == false) {
		if (glfwGetKey(glfwWindow, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
			_fSystem->processInputs(inputType::ANGLE_FOV_AMP, 0.05);
		}
		else {
			_fSystem->processInputs(inputType::ANGLE_FOV_AMP, -0.05);
		}
		pressedLastFrame = true;
	}
	if (glfwGetKey(glfwWindow, GLFW_KEY_B) == GLFW_PRESS && pressedLastFrame == false) {
		if (glfwGetKey(glfwWindow, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
			_fSystem->processInputs(inputType::ACC_BUDGET, 50.0);
		}
		else {
			_fSystem->processInputs(inputType::ACC_BUDGET, -50.0);
		}
		pressedLastFrame = true;
	}
	
	if (glfwGetKey(glfwWindow, GLFW_KEY_R) != GLFW_PRESS &&
		glfwGetKey(glfwWindow, GLFW_KEY_S) != GLFW_PRESS &&
		glfwGetKey(glfwWindow, GLFW_KEY_C) != GLFW_PRESS &&
		glfwGetKey(glfwWindow, GLFW_KEY_Z) != GLFW_PRESS &&
		glfwGetKey(glfwWindow, GLFW_KEY_X) != GLFW_PRESS &&
		glfwGetKey(glfwWindow, GLFW_KEY_V) != GLFW_PRESS &&
		glfwGetKey(glfwWindow, GLFW_KEY_T) != GLFW_PRESS &&
		glfwGetKey(glfwWindow, GLFW_KEY_E) != GLFW_PRESS &&
		glfwGetKey(glfwWindow, GLFW_KEY_Q) != GLFW_PRESS &&
		glfwGetKey(glfwWindow, GLFW_KEY_A) != GLFW_PRESS &&
		glfwGetKey(glfwWindow, GLFW_KEY_W) != GLFW_PRESS &&
		glfwGetKey(glfwWindow, GLFW_KEY_B) != GLFW_PRESS &&
		glfwGetKey(glfwWindow, GLFW_KEY_N) != GLFW_PRESS &&
		glfwGetKey(glfwWindow, GLFW_KEY_P) != GLFW_PRESS &&
		glfwGetKey(glfwWindow, GLFW_KEY_M) != GLFW_PRESS) {
		pressedLastFrame = false;
	}
}