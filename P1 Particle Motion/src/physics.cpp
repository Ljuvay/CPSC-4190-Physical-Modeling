#include "physics.h"

#include <iostream>
#include <glm/glm.hpp>

namespace phys {
	float restitution = 0.9f;
	float friction = 0.9f;
	glm::vec3 Gravity = { 0.0f, -9.8f, 0.0f };

	// Forward Euler: Sv then Sx
	// Position uses previous velocity
	void forwardEuler(particle& p, float dt) {
		p.pos += p.vel * dt;

		glm::vec3 force = p.mass * phys::Gravity;
		p.acc = force / p.mass;
		p.vel += p.acc * dt;
	}

	// Backward Euler: Sx then Sv
	// Position uses both velocity and acceleration
	void backwardEuler(particle& p, float dt) {
		glm::vec3 force = p.mass * phys::Gravity;
		p.acc = force / p.mass;

		p.vel += p.acc * dt;
		p.pos += p.vel * dt;
	}

	// Particle velocity is converted to vel_half in input.cpp upon switching to the leapFrog solver
	// p.vel is converted to use p.vel_half in "input.cpp" upon pressing 'L'
	void leapFrog(particle& p, float dt) {
		p.pos += p.vel_half * (dt / 2.0f);

		glm::vec3 force = p.mass * phys::Gravity;
		p.acc = force / p.mass;
		p.vel_half += p.acc * dt;

		p.pos += p.vel_half * (dt / 2.0f);
	}

	// Collisions against Six infinite planes, velocity components will be inverted depending on the collision plane
	// Restitution will also be taken into account as well as friction for particles on the floor
	void collisionResponse(particle& p) {
		bool hitFloor = false;
		for (int axis = 0; axis < 3; axis++) {
			if (p.pos[axis] <= -1.0f) {
				p.pos[axis] = -1.0f;
				
				p.vel[axis] = -phys::restitution * p.vel[axis];
				p.vel_half[axis] = -phys::restitution * p.vel_half[axis];

				if (axis == 1) hitFloor = true;
			}
			if (p.pos[axis] >= 1.0f) {
				p.pos[axis] = 1.0f;

				p.vel[axis] = -phys::restitution * p.vel[axis];
				p.vel_half[axis] = -phys::restitution * p.vel_half[axis];
			}
		}

		if (hitFloor == true) {
			p.vel.x *= phys::friction;
			p.vel.z *= phys::friction;
			p.vel_half.x *= phys::friction;
			p.vel_half.z *= phys::friction;
		}
	}
}