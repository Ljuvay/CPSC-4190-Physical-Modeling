#ifndef PHYSICS_H
#define PHYSICS_H

#include <glm/glm.hpp>

#include <vector>
#include <iostream>

#include "SPHPhys.h"
#include "BaseParticle.h"
#include "SphParticle.h"

namespace Phys
{
	// Global physics variables
	const float PI = 3.141592653589793; // Pi 16 digits

	template <typename ParticleT>
	void updatePosition(std::vector<ParticleT>& particles, float dt) {
		for (ParticleT& p : particles) {
			p.Position += p.Velocity * dt;
			//std::cout << "Updating particle location: " << p.Position.x << " " << p.Position.y << " " << p.Position.z << std::endl;
		}
	}

	template <typename ParticleT>
	void updateVelocity(std::vector<ParticleT>& particles, float dt) {
		for (ParticleT& p : particles) {
			p.Velocity += dt * p.Acceleration;
			float velMag = glm::length(p.Velocity);
			if (velMag > Phys::SPH::maxVel) { p.Velocity *= Phys::SPH::maxVel / velMag; }
		}
	}
}

#endif // !PHYSICS_H