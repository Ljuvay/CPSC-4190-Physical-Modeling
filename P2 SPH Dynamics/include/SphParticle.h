#ifndef SPHPARTICLE_H
#define SPHPARTICLE_H

#include <glm/glm.hpp>
#include <vector>
#include "BaseParticle.h"

struct SPHParticle : BaseParticle
{
	glm::vec3 Acceleration;
	glm::vec3 Velocity;
	float Density;
	float Mass;
	float Pressure;
	std::vector<size_t> neighbors;
};

#endif // !SPHPARTICLE_H
