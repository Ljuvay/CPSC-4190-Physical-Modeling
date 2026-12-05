#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <memory>
#include <vector>
#include <string>

#include "scene.h"
#include "rigidBodyScene.h"
#include "rigidBodySystem.h"
#include "rigidBody.h"
#include "rigidBodyNode.h"

rigidBodyScene::~rigidBodyScene() {}

void rigidBodyScene::init() 
{
	// Make rigid body system
	_rBodySystem = std::make_unique<rigidBodySystem>();

	// Set scene camera to default pos
	_Camera->Position = rb_sceneSettings.DefaultCamPos;

	// Load necessary meshes into resource manager
	std::cout << "RB_SCENE::ATTEMPTING TO LOAD MESHES" << std::endl;
	_RManager->addMesh("resources/models/monkey.obj", "monkey");
	_RManager->addMesh("resources/models/cube.obj", "cube");
	std::cout << "RB_SCENE::FINISHED LOADING MESHES" << std::endl;
	
	// Load necessary shaders into resource manager
	std::cout << "RB_SCENE::ATTEMPTING TO LOAD SHADERS" << std::endl;
	_RManager->addShader("resources/shaders/boundingBox_vs.glsl", "resources/shaders/boundingBox_fs.glsl", "boundingBoxShader");
	_RManager->addShader("resources/shaders/defaultMesh_vs.glsl", "resources/shaders/defaultMesh_fs.glsl", "defaultMeshShader");
	_RManager->addShader("resources/shaders/billboardParticle_vs.glsl", "resources/shaders/billboardParticle_fs.glsl", "particle");
	std::cout << "RB_SCENE::FINISHED LOADING SHADERS" << std::endl;

	// Scale bounding box
	auto& rigidBodyScale = _RManager->getMeshData("cube");
	for (Vertex& n : rigidBodyScale.vertices)
	{
		n.position *= rb_sceneSettings.boundingBoxScale;
	}

	// Create a rigid body by passing in the mesh data we want to use
	_rBodySystem->summonRigidBody(_RManager->getMeshData("monkey"));
	_rBodySystem->summonRigidBodyCollider(_RManager->getMeshData("cube"));
}

void rigidBodyScene::update(float dt, const Window& window)
{
	auto& mesh = _RManager->getMeshData("monkey").vertices;
	auto& nodes = _rBodySystem->getRigidBodyData().rNodes;

	if (!rb_sceneSettings.paused) {
		_rBodySystem->updateParticles(dt);
	}

	// Convert node positions into mesh vertices for rendering
	// This will need to be changed, since the slides say NOT
	// to store Xa, we will need to access the _rBodySystem->rBody
	// and calculate the current node positions from the CoM, rotation
	// matrix and lever arm, then transfer them to the render mesh
	assert(nodes.size() == mesh.size());
	rigidBody& rb = _rBodySystem->getRigidBodyData();
	for (size_t i = 0; i < rb.rNodes.size(); i++) {
		mesh[i].position = rb.CenterOfMass + (rb.rMatrix * rb.rNodes[i].leverArm);
	}
}

void rigidBodyScene::render(const Window& window)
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

	glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

	_MRenderer->updateGPU(_RManager->getMeshData("monkey").vertices, _RManager->getMeshData("monkey").indices);

	Shader& meshShader = _RManager->getShaderData("defaultMeshShader");
	meshShader.use();
	meshShader.setMat4("view", view);
	meshShader.setMat4("model", model);
	meshShader.setMat4("projection", projection);
	_MRenderer->drawMesh();
}

void rigidBodyScene::inputHandler(Window& window, float dt)
{
	// Camera Inputs 
	GLFWwindow* glfwWindow = window.getWindow();
	if (glfwGetKey(glfwWindow, GLFW_KEY_UP) == GLFW_PRESS) _Camera->ProcessInputs(FORWARD, dt);
	if (glfwGetKey(glfwWindow, GLFW_KEY_DOWN) == GLFW_PRESS) _Camera->ProcessInputs(BACKWARD, dt);
	if (glfwGetKey(glfwWindow, GLFW_KEY_LEFT) == GLFW_PRESS) _Camera->ProcessInputs(LEFT, dt);
	if (glfwGetKey(glfwWindow, GLFW_KEY_RIGHT) == GLFW_PRESS) _Camera->ProcessInputs(RIGHT, dt);
	if (glfwGetKey(glfwWindow, GLFW_KEY_SPACE) == GLFW_PRESS) _Camera->ProcessInputs(UP, dt);
	if (glfwGetKey(glfwWindow, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS) _Camera->ProcessInputs(DOWN, dt);

	if (glfwGetKey(glfwWindow, GLFW_KEY_ESCAPE) == GLFW_PRESS) glfwSetWindowShouldClose(glfwWindow, true);

	if (glfwGetKey(glfwWindow, GLFW_KEY_P) == GLFW_PRESS && pressedLastFrame == false) {
		if (rb_sceneSettings.paused == true) rb_sceneSettings.paused = false;
		else if (rb_sceneSettings.paused == false) rb_sceneSettings.paused = true;
		pressedLastFrame = true;
	}

	if (glfwGetKey(glfwWindow, GLFW_KEY_R) == GLFW_PRESS && pressedLastFrame == false) {
		_rBodySystem->resetSystem(_RManager->getMeshData("monkey"));
		pressedLastFrame = true;
	}

	if (glfwGetKey(glfwWindow, GLFW_KEY_T) == GLFW_PRESS && pressedLastFrame == false) {
		_Camera->resetRotation();
		std::cout << "Reset Camera Rotation" << std::endl;
		pressedLastFrame = true;
	}

	if (glfwGetKey(glfwWindow, GLFW_KEY_C) == GLFW_PRESS && pressedLastFrame == false) {
		if (glfwGetKey(glfwWindow, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
			_rBodySystem->processInputs("ChangeRestitution", 0.05);
		}
		else {
			_rBodySystem->processInputs("ChangeRestitution", -0.05);
		}
		pressedLastFrame = true;
	}

	if (glfwGetKey(glfwWindow, GLFW_KEY_S) == GLFW_PRESS && pressedLastFrame == false) {
		if (glfwGetKey(glfwWindow, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
			_rBodySystem->processInputs("ChangeStickiness", 0.05);
		}
		else {
			_rBodySystem->processInputs("ChangeStickiness", -0.05);
		}
		pressedLastFrame = true;
	}

	if (glfwGetKey(glfwWindow, GLFW_KEY_R) != GLFW_PRESS &&
		glfwGetKey(glfwWindow, GLFW_KEY_T) != GLFW_PRESS &&
		glfwGetKey(glfwWindow, GLFW_KEY_P) != GLFW_PRESS &&
		glfwGetKey(glfwWindow, GLFW_KEY_C) != GLFW_PRESS &&
		glfwGetKey(glfwWindow, GLFW_KEY_S) != GLFW_PRESS
		) {
		pressedLastFrame = false;
	}
}