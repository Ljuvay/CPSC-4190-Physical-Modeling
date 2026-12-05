#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include <vector>
#include <iostream>
#include <random>

#include "particleSystem.h"
#include "cube.h"
#include "particle.h"
#include "physics.h"

// Constructor creates our particle system
particleSystem::particleSystem() {
	setDefaultPosVel();
}

// Destructor will delete our particle system
particleSystem::~particleSystem() {
	
}

// Getter for particles in the particleSystem
std::vector<particle>& particleSystem::getParticles() {
	return particles;
}

// Summons particles and if random is true it will randomize its velocity in random directions
void particleSystem::summonParticle(bool random) {
	if (!random) {
		particle p;
		p.pos = P0;
		p.vel = V0;
		p.vel_half = { 0.0f,0.0f,0.0f };
		p.acc = { 0.0f,0.0f,0.0f };
		p.mass = 0.1f;

		particles.push_back(p);
	}
	else {
		particle p;
		
		std::random_device rd;
		std::mt19937 gen(rd());

		std::uniform_real_distribution<float> dist(-1.0f, 1.0f);

		p.pos = P0;
		p.vel = { dist(gen), dist(gen), dist(gen)};
		p.vel_half = { dist(gen), dist(gen), dist(gen) };
		p.acc = { 0.0f,0.0f,0.0f };
		p.mass = 0.1f;

		particles.push_back(p);
	}
}

// Updates particles according to forces
void particleSystem::updateParticles(float deltaTime) {
	int steps = 4;
	float sub_dt = deltaTime / steps;

	for (int i = 0; i < steps; i++) {
		for (particle& p : particles) {
			switch (this->getSolverType()) {
			case 0:
				phys::forwardEuler(p, sub_dt);
				break;
			case 1:
				phys::backwardEuler(p, sub_dt);
				break;
			case 2:
				phys::leapFrog(p, sub_dt);
				break;
			}
			phys::collisionResponse(p);
		}
	}
}

void particleSystem::setDefaultPosVel() {
	std::random_device rd;
	std::mt19937 gen(rd());

	std::uniform_real_distribution<float> dist(-1.0f, 1.0f);

	P0 = { dist(gen), dist(gen), dist(gen) };
	V0 = { dist(gen), dist(gen), dist(gen) };
}

// Set the particle solver type (0-2)
void particleSystem::setSolverType(int newSolverType) {
	solverType = newSolverType;
}

// Return the solver type being used (0-2)
const unsigned int particleSystem::getSolverType() {
	return solverType;
}

// Clear all particle so the system can be reset
void particleSystem::clearParticles() {
	particles.clear();
}
