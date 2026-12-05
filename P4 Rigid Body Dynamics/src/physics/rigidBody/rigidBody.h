#ifndef RIGIDBODY_H
#define RIGIDBODY_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <vector>

#include "rigidBodyNode.h"

struct rigidBody
{
	std::vector<rigidBodyNode> rNodes;
	glm::vec3 CenterOfMass;

	glm::vec3 pVelocity;
	glm::vec3 aVelocity;

	glm::vec3 pForce;
	glm::vec3 torque;

	glm::mat3 rMatrix;
	glm::vec3 aMomentum;
	glm::mat3 MoI;
	glm::mat3 invMoI;

	float totalMass;
};


#endif // !RIGIDBODY_H