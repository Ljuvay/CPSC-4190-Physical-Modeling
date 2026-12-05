#ifndef BASEPARTICLE_H
#define BASEPARTICLE_H

#include <glm/glm.hpp>

struct BaseParticle
{
	glm::vec3 Position;
	glm::vec3 Color;
	float Radius;
};

#endif // !BASEPARTICLE_H
