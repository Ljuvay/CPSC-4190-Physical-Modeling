#ifndef RIGIDBODYSCENE_H
#define RIGIDBODYSCENE_H

#include <glm/glm.hpp>

#include "scene.h"
#include "rigidBodySystem.h"
#include "resourceManager.h"
#include "boundingBoxRenderer.h"
#include "meshRenderer.h"

struct sceneSettings
{
	glm::vec3 DefaultCamPos = { 0.0f,0.0f,10.0f };
	float boundingBoxScale = 2.5f;
	bool paused = false;
};

class rigidBodyScene : public Scene
{
public:
	~rigidBodyScene() override;

	void init() override;
	void update(float dt, const Window& window) override;
	void render(const Window& window) override;
	void inputHandler(Window& window, float dt) override;

private:
	std::unique_ptr<rigidBodySystem> _rBodySystem;
	sceneSettings rb_sceneSettings;
};

#endif // !RIGIDBODYSCENE_H