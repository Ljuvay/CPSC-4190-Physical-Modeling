#ifndef PARTICLE_H
#define PARTICLE_H

#include <glm/glm.hpp>

struct particle {
	glm::vec3 pos;
	glm::vec3 vel;
	glm::vec3 vel_half; // Used only for the leap frog solver
	glm::vec3 acc;
	float mass;
};

#endif //!PARTICLE_H