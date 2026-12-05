#ifndef SOFTBODYSYSTEM_H
#define SOFTBODYSYSTEM_H

#include <glm/glm.hpp>
#include <vector>

#include "mesh.h"
#include "softBody.h"
#include "softBodyNode.h"
#include "container.h"

struct SBPSettings {
	float particleMass = 1.0f;
	float springConstant = 2.0f;
	float dampeningCoefficient = 0.2f;
	float restitution = 3.0f; // Really high, because mesh is phasing through the collision sphere at higher dt
	glm::vec3 gravity = { 0.0,-4.0,0.0 };
};

class softBodySystem
{
public:
	softBodySystem();
	void resetSystem();

	void summonSoftBody(const Mesh& inMesh);
	void summonSoftBodyCollider(const Mesh& inMesh);
	void clearSoftBodies();

	softBody& getSoftBodyData(const int& pos);

	void processInputs(std::string action, float amount);

	void updateParticles(const float dt); // Calls updateForces and integrateParticles

private:

	void updateForces(); // Force -> Acceleration calculations
	void leapFrog(const float dt); // 
	void integrateParticles(const float dt); 
	void handleCollisions(const float dt); // Collision handler

	SBPSettings settings;
	container softBodyCollider;
	std::vector<softBody> softBodyContainer;
};

#endif // !SOFTBODYSYSTEM_H