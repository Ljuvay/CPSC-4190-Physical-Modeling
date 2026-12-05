#ifndef PHYSICS_H
#define PHYSICS_H

#include <glm/glm.hpp>

#include "particle.h"

namespace phys{
	void forwardEuler(particle& p, float dt);
	void backwardEuler(particle& p, float dt);
	void leapFrog(particle& p, float dt);

	void collisionResponse(particle& p);

	extern glm::vec3 Gravity;
	const float collisionBoxSize = 1.0f;
	extern float restitution;
	extern float friction;
};


#endif