#ifndef SCENE_H
#define SCENE_H

#include <glad/glad.h>
#include <glm/glm.hpp>

#include <vector>
#include <iostream>
#include <memory>
#include <string>
#include <unordered_map>

#include "SphParticle.h"
#include "spatialGrid.h"
#include "window.h"

class SPHParticleSystem;
class BoundingBox;

template<typename ParticleT>
class ParticleRenderer;
class BoundingBoxRenderer;

class Camera;
class Shader;

class Scene
{
public:
	Scene();
	~Scene();

	void update(float dt, const Window& window);
	void render(const Window& window);
	void inputHandler(Window& window, float dt);
	Camera& getCamera() {
		return *_Camera;
	}

private:
	std::unique_ptr<SPHParticleSystem> _SPHPSys;
	std::unique_ptr<BoundingBox> _BoundingBox;
	std::unique_ptr<ParticleRenderer<SPHParticle>> _PRenderer;
	std::unique_ptr<BoundingBoxRenderer> _BBRenderer;
	std::unique_ptr<Camera> _Camera;
	std::unordered_map<std::string, std::unique_ptr<Shader>> _Shaders;
	spatialGrid grid;

	bool pressedLastFrame;
};

#endif // !SCENE_H
