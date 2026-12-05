#ifndef SOFTBODYSCENE_H
#define SOFTBODYSCENE_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <vector>

#include "scene.h"
#include "softBody.h"
#include "softBodySystem.h"
#include "resourceManager.h"
#include "boundingBoxRenderer.h"
#include "ParticleRenderer.h"
#include "meshRenderer.h"

struct SceneSettings {
	glm::vec3 defaultCamPos = { 0.0f, 0.0f, 12.0f };
	bool pause = false;

};

class softBodyScene : public Scene
{
public:
	~softBodyScene() override;

	void init() override;
	void update(float dt, const Window& window) override;
	void render(const Window& window) override;
	void inputHandler(Window& window, float dt) override;

private:
	std::unique_ptr<softBodySystem> _sBodySystem;
	SceneSettings _sSettings;
};

#endif // !SOFTBODYSCENE_H