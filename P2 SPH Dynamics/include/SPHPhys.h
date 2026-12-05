#ifndef SPHPHYS_H
#define SPHPHYS_H

#include <glm/glm.hpp>

#include <vector>
#include <iostream>
#include <cmath>
#include <algorithm>

#include "SphParticle.h"
#include "spatialGrid.h"
#include "collisions.h"

/*
Position x - Changes in time
Velocity v - Changes in time
Density p - Changes in time
Mass m - fixed constant
Radius of influence h - fixed constant

Each SPH Particle has these
Each particle has a radius of influence that the particle is sensitive to
If two particles are close enough that volume overlaps, they exert forces on each other
This is checked and handled in collisions.h
No force is exerted on particles thatre separated and dont overlap
The strength of interaction dismished as particles seperate

Weight Kernels - Handles the influence volume and magnitude of interactions between particles
Each particle a has a corresponding field Q(x)
Q(x) = the sum of particle b's (mass/density) x (b's weight kernal) x (xa-xb)

Weight kernals are 'normalized' peak at W(0) fall off to zero outside the radius of influence

*/



namespace Phys::SPH
{
	extern float radius;
	extern float h;
	extern float h2;
	extern float restDensity; 
	extern float mass;
	extern float stiffnessConstant;
	extern float exponent;
	extern float viscosity;
	extern float alpha;
	extern float beta;
	extern float epsilon;
	extern float maxVel;
	extern float maxAcc;
	extern float h6;
	extern float sigma;
	extern glm::vec3 Gravity;

	// Calculate Spline Kernal (2)
	float cubicSplineKernal(float r);

	glm::vec3 gradientCubicSplineKernal(const glm::vec3& r_vec, const float r);

	void calculateDensity(std::vector<SPHParticle>& particles, const spatialGrid& grid);

	//p - particle density, p0 - rest density (user input),
	//P0 - stiffness constant (user input), y - exponent (user input)
	void computePressure(std::vector<SPHParticle>& particles);

	// For each particle we need to calculate
	// Pressure Force
	// Viscosity Force
	void computeForces(std::vector<SPHParticle>& particles, spatialGrid& grid);
}

#endif // !SPHPHYS_H