#ifndef FLOCKINGPARTICLE_H
#define FLOCKINGPARTICLE_H

#include <glm/glm.hpp>

struct fParticle
{
	glm::vec3 position;
	glm::vec3 velocity;
	glm::vec3 acceleration;
	glm::vec3 color;
	float radius;
};

#endif // !FLOCKINGPARTICLE_H
