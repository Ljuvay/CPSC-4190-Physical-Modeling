#ifndef SOFTBODYNODE_H
#define SOFTBODYNODE_H

#include <glm/glm.hpp>

#include <vector>

struct softBodyNode
{
	glm::vec3 Position;
	glm::vec3 velocity;
	glm::vec3 force;

	float mass;
};

#endif // !SOFTBODYNODE_H