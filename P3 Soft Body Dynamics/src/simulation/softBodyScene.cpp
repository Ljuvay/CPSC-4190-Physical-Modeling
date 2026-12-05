#include <glm/glm.hpp>

#include <memory>
#include <vector>
#include <string>

#include "scene.h"
#include "softBody.h"
#include "container.h"
#include "softBodySystem.h"
#include "softBodyScene.h"


softBodyScene::~softBodyScene() {

}

void softBodyScene::init() {
	// Make a soft body system for our simulation
	_sBodySystem = std::make_unique<softBodySystem>();

	// Set the scenes camera to the default camera position set above
	_Camera->Position = _sSettings.defaultCamPos; // Default cam pos

	// Load meshes being using for the simulation
	_RManager->addMesh("resources/models/monkey.obj", "bunny");
	_RManager->addMesh("resources/models/collisionsphere.obj", "sphere");

	// Load all needed shaders to scene
	_RManager->addShader("resources/shaders/boundingBox_vs.glsl", "resources/shaders/boundingBox_fs.glsl", "boundingBoxShader");
	_RManager->addShader("resources/shaders/defaultMesh_vs.glsl", "resources/shaders/defaultMesh_fs.glsl", "defaultMeshShader");

	// Scale up the container mesh
	glm::vec3 Center = glm::vec3(0.0f);
	Mesh& scale = _RManager->getMeshData("sphere");

	for (auto& v : scale.vertices) {
		Center += v.position;
	}
	Center /= scale.vertices.size();

	for (auto& v : scale.vertices) {
		v.position -= Center;
		v.position *= 8.0f; // scale factor
		v.position += Center;
	}

	for (auto& v : scale.vertices) {
		v.position.y += 3.0f;
	}

	// Summon a soft body by accessing the resource managers mesh with the name we want
	_sBodySystem->summonSoftBody(_RManager->getMeshData("bunny"));
	_sBodySystem->summonSoftBodyCollider(_RManager->getMeshData("sphere"));
}

void softBodyScene::update(float dt, const Window& window)
{
	auto& mesh = _RManager->getMeshData("bunny").vertices;
	auto& nodes = _sBodySystem->getSoftBodyData(0).pNodes;

	if (!_sSettings.pause) {
		_sBodySystem->updateParticles(dt);
	}

	// Swap node positions to mesh vertices for rendering
	assert(nodes.size() == mesh.size());
	for (size_t i = 0; i < nodes.size(); i++) {
		mesh[i].position = nodes[i].Position;
	}
}

void softBodyScene::render(const Window& window) 
{
	_MRenderer->updateGPU(_RManager->getMeshData("sphere").vertices, _RManager->getMeshData("sphere").indices);
	_Camera->setPerspective((float)window.getWidth() / (float)window.getHeight());

	glm::mat4 projection = glm::perspective(glm::radians(45.0f), _Camera->getPerspective(), 0.1f, 100.0f);
	glm::mat4 view = _Camera->GetViewMatrix();
	glm::mat4 model = glm::mat4(1.0f);

	glEnable(GL_DEPTH_TEST);

	glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
	glDisable(GL_CULL_FACE);
	Shader& boundingBoxShader = _RManager->getShaderData("boundingBoxShader");
	boundingBoxShader.use();
	boundingBoxShader.setMat4("view", view); // We can make a mat4 container eventually then call the ones we need
	boundingBoxShader.setMat4("model", model);
	boundingBoxShader.setMat4("projection", projection);
	_MRenderer->drawMesh();

	glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

	_MRenderer->updateGPU(_RManager->getMeshData("bunny").vertices, _RManager->getMeshData("bunny").indices);

	Shader& meshShader = _RManager->getShaderData("defaultMeshShader");
	meshShader.use();
	meshShader.setMat4("view", view);
	meshShader.setMat4("model", model);
	meshShader.setMat4("projection", projection);
	_MRenderer->drawMesh();
}

// inputs handler needs to be cleaned up eventually
void softBodyScene::inputHandler(Window& window, float dt)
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
		if (_sSettings.pause == true) _sSettings.pause = false;
		else if (_sSettings.pause == false) _sSettings.pause = true;
		pressedLastFrame = true;
	}
	if (glfwGetKey(glfwWindow, GLFW_KEY_S) == GLFW_PRESS && pressedLastFrame == false) {
		if (glfwGetKey(glfwWindow, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
			_sBodySystem->processInputs("ChangeStrutForce", 0.2f);
		}
		else {
			_sBodySystem->processInputs("ChangeStrutForce", -0.2f);
		}
		pressedLastFrame = true;
	}
	if (glfwGetKey(glfwWindow, GLFW_KEY_V) == GLFW_PRESS && pressedLastFrame == false) {
		if (glfwGetKey(glfwWindow, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
			_sBodySystem->processInputs("ChangeStrutFriction", 0.2f);
		}
		else {
			_sBodySystem->processInputs("ChangeStrutFriction", -0.2f);
		}
		pressedLastFrame = true;
	}
	if (glfwGetKey(glfwWindow, GLFW_KEY_R) == GLFW_PRESS && pressedLastFrame == false) {
		_RManager->getMeshData("bunny").vertices = _RManager->getMeshData("bunny").originalVertices;
		_sBodySystem->clearSoftBodies();
		_sBodySystem->summonSoftBody(_RManager->getMeshData("bunny"));
		pressedLastFrame = true;
	}
	if (glfwGetKey(glfwWindow, GLFW_KEY_C) == GLFW_PRESS) {
		_Camera->resetRotation();
		std::cout << "Reset camera rotation" << std::endl;
	}

	if (glfwGetKey(glfwWindow, GLFW_KEY_R) != GLFW_PRESS &&
		glfwGetKey(glfwWindow, GLFW_KEY_E) != GLFW_PRESS &&
		glfwGetKey(glfwWindow, GLFW_KEY_V) != GLFW_PRESS &&
		glfwGetKey(glfwWindow, GLFW_KEY_P) != GLFW_PRESS &&
		glfwGetKey(glfwWindow, GLFW_KEY_S) != GLFW_PRESS ) {
		pressedLastFrame = false;
	}
}
