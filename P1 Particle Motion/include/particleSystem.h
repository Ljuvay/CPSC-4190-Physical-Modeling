#ifndef PARTICLESYSTEM_H
#define PARTICLESYSTEM_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include <vector>

#include "particle.h"

class particleSystem {
public:
	particleSystem();
	~particleSystem();

	std::vector<particle>& getParticles();

	void summonParticle(bool random);
	void updateParticles(float deltaTime);
	void clearParticles();
	void setSolverType(int newSolverType);
	const unsigned int getSolverType();
	void setDefaultPosVel();

private:
	std::vector<particle> particles;
	unsigned int solverType = 0;
	glm::vec3 P0, V0;
};

#endif