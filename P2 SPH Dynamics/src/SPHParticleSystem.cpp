#include <glm/glm.hpp>

#include <vector>
#include <iostream>
#include <random>

#include "SPHParticleSystem.h"
#include "BaseParticle.h"
#include "SphParticle.h"
#include "SphPhys.h"

// Maybe later we can add an input handler here that allows the default summoned particles values to be changed

SPHParticleSystem::SPHParticleSystem() 
{
	// Nothing to init
}

SPHParticleSystem::~SPHParticleSystem() 
{
	// Everything is cleaned automatically
}

std::vector<SPHParticle>& SPHParticleSystem::getParticles()
{
	return SPHParticles;
}

void SPHParticleSystem::summonSPHParticle()
{
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_real_distribution<float> dist(-7.0, 7.0f);

	SPHParticle newParticle;
	newParticle.Position = { dist(gen), dist(gen), dist(gen) }; // Eventually randomize within bounding box
	newParticle.Velocity = { 0.0f,0.0f,0.0f };
	newParticle.Acceleration = { 0.0f,0.0f,0.0f }; // We initialize to zero, but its subject to gravity and other forces later
	newParticle.Color = { dist(gen), dist(gen), dist(gen) }; // This can be set to random later or altered in the shader
	newParticle.Radius = Phys::SPH::radius; // Default Radius
	newParticle.Density = Phys::SPH::restDensity; // Water Density in kg/m^3
	newParticle.Mass = Phys::SPH::mass;
	newParticle.Pressure = 0.0f;

	//std::cout << "new particle at pos: " << newParticle.Position.x << " " << newParticle.Position.y << " " << newParticle.Position.z << std::endl;

	SPHParticles.push_back(newParticle);
}

void SPHParticleSystem::clearSPHParticle()
{
	SPHParticles.clear(); // bye bye particles (;
}