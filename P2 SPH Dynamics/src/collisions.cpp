#include "collisions.h"
#include "spatialGrid.h"
#include "SPHPhys.h"
#include <vector>
#include <glm/glm.hpp>



void Phys::Collision::boundingBoxCollision(std::vector<SPHParticle>& particles, float dt) {
		for (SPHParticle& p : particles) {
			glm::vec3 nextPos = p.Position + dt * p.Velocity;
			float minB = -10.0f + p.Radius;
			float maxB = 10.0f - p.Radius;

			for (int axis = 0; axis < 3; axis++) {
				if (nextPos[axis] < minB) {
					float vRel = p.Velocity[axis];
					if (vRel < 0.0f) {
						p.Velocity[axis] *= -0.5f;
					}
					nextPos[axis] = minB;
				}
				else if (nextPos[axis] > maxB) {
					float vRel = p.Velocity[axis];
					if (vRel > 0.0f) {
						p.Velocity[axis] *= -0.5f;
					}
					nextPos[axis] = maxB;
				}
			}
			p.Position = nextPos;
		}
	}