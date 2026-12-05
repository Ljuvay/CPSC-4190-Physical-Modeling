#ifndef SPHPARTICLESYSTEM_H
#define SPHPARTICLESYSTEM_H

#include <glm/glm.hpp>

#include <vector>

#include "SphParticle.h"

class SPHParticleSystem
{
public:
	SPHParticleSystem();
	~SPHParticleSystem();

	void summonSPHParticle();
	void clearSPHParticle();

	std::vector<SPHParticle>& getParticles();
private:
	std::vector<SPHParticle> SPHParticles;
};

#endif // !SPHPARTICLESYSTEM_H