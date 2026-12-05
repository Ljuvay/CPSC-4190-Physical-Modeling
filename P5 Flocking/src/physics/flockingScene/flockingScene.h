#ifndef FLOCKINGSCENE_H
#define FLOCKINGSCENE_H

#include <glm/glm.hpp>

#include "scene.h"
#include "flockingSystem.h"
#include "resourceManager.h"
#include "particleRenderer.h"
#include "meshRenderer.h"

struct sceneSettings
{
	glm::vec3 defaultCamPos = { 0.0f,0.0f,10.0f };
	bool paused = false;
};

class flockingScene : public Scene
{
public:
	~flockingScene() override;

	void init() override;
	void update(float dt, const Window& window) override;
	void render(const Window& window) override;
	void inputHandler(Window& window, float dt) override;

private:
	std::unique_ptr<flockingSystem> _fSystem;
	sceneSettings f_sceneSettings;
};



#endif // !FLOCKINGSCENE_H