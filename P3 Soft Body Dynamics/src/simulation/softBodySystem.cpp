#include <glm/glm.hpp>

#include <vector>
#include <string>
#include <iostream>
#include <utility>
#include <algorithm>
#include <random>

#include "softBodySystem.h"
#include "mesh.h"
#include "container.h"

softBodySystem::softBodySystem() {}

void softBodySystem::resetSystem() {

}

// We need to bring in a mesh from resource manager
// then convert it to a softbody system
// verticies -> nodes
// indices -> springs
void softBodySystem::summonSoftBody(const Mesh& inMesh) {
	softBody outBody;
	softBodyContainer.push_back(outBody);
	auto& body = softBodyContainer.back();

	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_real_distribution<float> dist(-10.0f, 10.0f);

	// Initialize soft body nodes from resource manager
	body.pNodes.resize(inMesh.vertices.size());
	for (int i = 0; i < body.pNodes.size(); i++) {
		body.pNodes[i].Position = inMesh.vertices[i].position;
		body.pNodes[i].mass = settings.particleMass;
	}
	
	// Give nodes random velocity
	glm::vec3 rand = { dist(gen), dist(gen), dist(gen) };
	for (softBodyNode& n : body.pNodes) {
		n.velocity = rand;
	}
	
	int springAmount = (body.pNodes.size() * (body.pNodes.size() - 1)) / 2;
	body.restLengths.resize(springAmount);
	int springIndexTest = 0;
	for (int i = 0; i < body.pNodes.size(); i++) {
		for (int j = i + 1; j < body.pNodes.size(); j++) {
			body.restLengths[springIndexTest] = glm::distance(body.pNodes[i].Position, body.pNodes[j].Position);
			springIndexTest++;
		}
	}
}

void softBodySystem::summonSoftBodyCollider(const Mesh& inMesh) {
	softBodyCollider.initializeContainer(inMesh);
}

void softBodySystem::clearSoftBodies() { softBodyContainer.clear(); }

softBody& softBodySystem::getSoftBodyData(const int& pos) {
	return softBodyContainer.at(pos);
}

void softBodySystem::processInputs(std::string action, float amount) {
	if (action == "ChangeStrutForce") {
		settings.springConstant += amount;
		std::cout << "Strut Force is now: " << settings.springConstant << std::endl;
	}
	if (action == "ChangeStrutFriction") {
		settings.dampeningCoefficient += amount;
		std::cout << "Strut Frction is now: " << settings.dampeningCoefficient << std::endl;
	}
}

/******************************
  
 Physics functions

*******************************/

void softBodySystem::updateParticles(const float dt) {
	integrateParticles(dt);
	handleCollisions(dt);
}

void softBodySystem::updateForces() {
	for (size_t i = 0; i < softBodyContainer.size(); i++) {
		for (softBodyNode& n: softBodyContainer[i].pNodes) {
			n.force = glm::vec3(0.0f);
			n.force = settings.gravity * n.mass;
		}
	}

	for (size_t i = 0; i < softBodyContainer.size(); i++) {
		int springIndex = 0;
		softBody& soft = softBodyContainer[i];
		for (int j = 0; j < soft.pNodes.size(); j++) {
			for (int k = j+1; k < soft.pNodes.size(); k++) {
				glm::vec3 forces{ 0.0f,0.0f,0.0f };
				glm::vec3 delta = soft.pNodes[k].Position - soft.pNodes[j].Position;

				float currLength = glm::length(delta);
				if (currLength < 0.000001) {
					springIndex++;
					continue;
				}
				float invLength = 1.0f / currLength;
				glm::vec3 dir = delta * invLength;

				float springForce = settings.springConstant * (currLength - soft.restLengths[springIndex]);

				soft.pNodes[j].force += springForce * dir;
				soft.pNodes[k].force += -springForce * dir;

				glm::vec3 relVelocity = soft.pNodes[k].velocity - soft.pNodes[j].velocity;
				float dampMagnitude = settings.dampeningCoefficient * glm::dot(relVelocity, dir);
				glm::vec3 dampForce = dampMagnitude * dir;

				soft.pNodes[j].force += dampForce;
				soft.pNodes[k].force += -dampForce;

				springIndex++;
			}
		}
	}
}

void softBodySystem::leapFrog(const float dt) {
	// F=ma || a = F/m
	for (size_t i = 0; i < softBodyContainer.size(); i++) {
		for (softBodyNode& n : softBodyContainer[i].pNodes) {
			n.Position += 0.5f * n.velocity * dt;
		}
	}

	updateForces();

	for (size_t i = 0; i < softBodyContainer.size(); i++) {
		for (softBodyNode& n : softBodyContainer[i].pNodes) {
			n.velocity += (n.force / n.mass) * dt;
		}
	}

	for (size_t i = 0; i < softBodyContainer.size(); i++) {
		for (softBodyNode& n : softBodyContainer[i].pNodes) {
			n.Position += 0.5f * n.velocity * dt;
		}
	}
}

void softBodySystem::integrateParticles(const float dt) {
	double a = 1.0f / (4.0f - std::pow(4.0, 1.0 / 3.0));
	double b = 1.0 - 4.0 * a;

	leapFrog(dt * a);
	leapFrog(dt * a);
	leapFrog(dt * b);
	leapFrog(dt * a);
	leapFrog(dt * a);
}

void softBodySystem::handleCollisions(const float dt) {
	softBodyCollider;
	softBody& soft = softBodyContainer[0];

	for (softBodyNode& n : soft.pNodes) {
		glm::vec3 X0 = n.Position;
		glm::vec3 V0 = n.velocity;

		float testdt = dt;

		for (const triangle& t : softBodyCollider.triangles) {
			glm::vec3 e1 = t.p1 - t.p0;
			glm::vec3 e2 = t.p2 - t.p0;

			glm::vec3 tcros = glm::cross(e1, e2);
			glm::vec3 tnorm = -tcros / length(tcros);

			float d = glm::dot(V0, tnorm);
			if (abs(d) < 0.000001) { continue; }

			float hitT = glm::dot(t.p0 - X0, tnorm) / d;
			if (hitT < 0.0f || hitT > testdt) { continue; }

			glm::vec3 P = X0 + V0 * hitT;

			float u = (glm::dot(tcros, (glm::cross((P - t.p0), e2))) / glm::dot(tcros,tcros));
			float v = (glm::dot(tcros, (glm::cross(e1, (P - t.p0)))) / glm::dot(tcros,tcros));

			if (u >= 0 && u <= 1 && v >= 0 && v <= 1 && u + v <= 1) {
				// Particle is inside triangle
				//std::cout << "Particle inside triangle" << std::endl;
				float vn = glm::dot(V0, tnorm);
				if (vn > 0.0f) { continue; }
				V0 -= (1.0f + settings.restitution) * vn * tnorm;
				X0 = P + tnorm * 0.05f;
				X0 = P + V0 * (dt - hitT);
				n.Position = X0;
				n.velocity = V0;
			}
		}

	}
}
