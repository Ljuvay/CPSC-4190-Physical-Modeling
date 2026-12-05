#ifndef RIGIDBODYSYSTEM_H
#define RIGIDBODYSYSTEM_H

#include <vector>

#include "mesh.h"
#include "rigidBody.h"
#include "rigidBodyNode.h"
#include "container.h"

struct Settings 
{
	float particleMass = 0.01f;
	float restitution = 1.00f;
	float stickiness = 0.00f;
};

class rigidBodySystem
{
public:
	rigidBodySystem();
	void resetSystem(Mesh& inMesh);

	void summonRigidBody(const Mesh& inMesh);
	void summonRigidBodyCollider(const Mesh& inMesh);
	rigidBody& getRigidBodyData();

	void processInputs(const std::string action, const float amount);

	void updateParticles(const float dt);

private:
	void calculateComponents(const Mesh& inMesh);
	void updateForces();
	void leapFrog(const float dt);
	void integrate(const float dt);
	void collisionHandle(const float dt);

	Settings rb_SysSettings;
	container rigidBodyCollider;
	std::unique_ptr<rigidBody> rBody;
};

#endif // !RIGIDBODYSYSTEM_H