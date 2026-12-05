#include "SPHPhys.h"
#include <cmath>
#include <algorithm>
#include <iostream>
#include "collisions.h"
#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>

float Phys::SPH::radius = 0.75f;
float Phys::SPH::h = Phys::SPH::radius * 2.0f;
float Phys::SPH::h2 = Phys::SPH::h * Phys::SPH::h;
float Phys::SPH::restDensity = 300.0;
float Phys::SPH::mass = Phys::SPH::restDensity * (4.0f / 3.0f) * glm::pi<float>() * std::pow(Phys::SPH::radius, 3);
float Phys::SPH::stiffnessConstant = 50000.0f;
float Phys::SPH::exponent = 7.0f;
float Phys::SPH::viscosity = 7.50f;
float Phys::SPH::alpha = 1.3f;
float Phys::SPH::beta = 0.1f;
float Phys::SPH::epsilon = 0.001f;
float Phys::SPH::maxVel = 100.0f;
float Phys::SPH::maxAcc = 15000.0f;
float Phys::SPH::h6 = pow(Phys::SPH::h, 6);
float Phys::SPH::sigma = 1.0f / (glm::pi<float>() * Phys::SPH::h * Phys::SPH::h * Phys::SPH::h);
glm::vec3 Phys::SPH::Gravity = { 0.0f,-4.0f,0.0f };

// Calculate Spline Kernal (2)
float Phys::SPH::cubicSplineKernal(float r) {
	assert(r >= 0);
	float h = Phys::SPH::h;
	float q = r / h;

	float d = 2.0f - q;

	if (q >= 0 && q < 1) {
		return Phys::SPH::sigma * (1.0f - 1.5f * q * q + 0.75f * q * q * q);
	}
	else if (q >= 1 && q <= 2) {
		return Phys::SPH::sigma * 0.25 * d * d * d;
	}
	else if (q > 2) {
		return 0.0f;
	}
	else {
		std::cout << "ERROR CALCULATING CUBIC SPLINE KERNAL VALUE < 0" << std::endl;
		return 0.0f;
	}
}

glm::vec3 Phys::SPH::gradientCubicSplineKernal(const glm::vec3& r_vec, const float r)
{
	assert(r >= 0);
	float h = Phys::SPH::h;
	if (r == 0.0f) { return glm::vec3(0.0f); }

	float q = r / h;
	float W = 0.0f;
	float d = 2.0f - q;

	if (q >= 0.0f && q < 1.0f) {
		W = -3.0f * Phys::SPH::sigma * q * (1.0f - 0.75f * q);
	}
	else if (q >= 1.0f && q <= 2.0f) {
		W = -0.75f * Phys::SPH::sigma * d * d;
	}
	else if (q > 2) {
		return glm::vec3(0.0f);
	}
	else {
		std::cout << "ERROR CALCULATING GRADIENT CUBIC SPLINE KERNAL VALUE < 0" << std::endl;
		return glm::vec3(0.0f);
	}
	return (W / h) * (r_vec / r);
}


void Phys::SPH::calculateDensity(std::vector<SPHParticle>& particles, const spatialGrid& grid)
{
	for (SPHParticle& p : particles)
	{
		Phys::Collision::findNeighbors(p, particles, grid);

		//float density = p.Mass * cubicSplineKernal(0.0f, p.Radius);
		float density = 0.0f;

		//std::cout << "number of neighbors: " << neighbors.size() << std::endl;
		for (size_t neighborIndex : p.neighbors) {
			SPHParticle& p2 = particles[neighborIndex];
			float r = glm::length(p.Position - p2.Position);
			//std::cout << "r value is: " << r << std::endl;
			density += p2.Mass * Phys::SPH::cubicSplineKernal(r);
		}

		density += p.Mass * Phys::SPH::cubicSplineKernal(0.0f);
		p.Density = density;
	}
}

//p - particle density, p0 - rest density (user input),
//P0 - stiffness constant (user input), y - exponent (user input)
void Phys::SPH::computePressure(std::vector<SPHParticle>& particles)
{
	for (SPHParticle& p : particles)
	{
		float ratio = p.Density / Phys::SPH::restDensity;
		p.Pressure = std::max(0.0f, stiffnessConstant * (powf(ratio, Phys::SPH::exponent) - 1.0f));
	}
}

// For each particle we need to calculate
// Pressure Force
// Viscosity Force
void Phys::SPH::computeForces(std::vector<SPHParticle>& particles, spatialGrid& grid) {
	for (SPHParticle& p : particles)
	{
		p.Acceleration = Phys::SPH::Gravity;
		float safeDensityA = std::max(p.Density, 1.0f);
		float paDiv = p.Pressure / (safeDensityA * safeDensityA);

		for (size_t neighborIndex : p.neighbors) {
			SPHParticle& p2 = particles[neighborIndex];
			glm::vec3 r_vec = p.Position - p2.Position;
			float r = glm::length(r_vec);
			if (r == 0.0f) continue;

			float safeDensityB = std::max(p2.Density, 1.0f);
			float pbDiv = p2.Pressure / (safeDensityB * safeDensityB);

			// Pressure force
			glm::vec3 gradW = Phys::SPH::gradientCubicSplineKernal(r_vec, r);
			glm::vec3 pressureAcc = -p2.Mass * (paDiv + pbDiv) * gradW;

			// Viscosity force
			float vDot = glm::dot(p.Velocity - p2.Velocity, r_vec);
			float PIab = 0.0f;
			if (vDot < 0.0f) {
				float ratioA = safeDensityA / restDensity;
				float ratioB = safeDensityB / restDensity;

				float visCalc = (Phys::SPH::h * glm::dot(p.Velocity - p2.Velocity, r_vec)) /
					(r * r + epsilon * Phys::SPH::h2);
				float Ca = sqrt(exponent * stiffnessConstant / restDensity *
					pow(ratioA, exponent - 1));
				float Cb = sqrt(exponent * stiffnessConstant / restDensity *
					pow(ratioB, exponent - 1));
				float Cab = Ca + Cb;
				PIab = (-alpha * Cab * visCalc + beta * visCalc * visCalc) /
					((safeDensityA + safeDensityB) * 0.5f);
			}
			glm::vec3 viscAcc = -p2.Mass * PIab * gradW;
		

			/* Visocity force
			glm::vec3 velDiff = p2.Velocity - p.Velocity;
			float laplaceW = 0.0f;
			if (r < Phys::SPH::h * 2.0f) {
				laplaceW = 45.0f / (glm::pi<float>() * Phys::SPH::h6) * (Phys::SPH::h - r);
			}
			glm::vec3 viscAcc = Phys::SPH::viscosity * p2.Mass * (velDiff / p2.Density) * laplaceW;
			*/

			p.Acceleration += pressureAcc + viscAcc;
		}
		float accMag = glm::length(p.Acceleration);
		if (accMag > Phys::SPH::maxAcc) {
			p.Acceleration = (p.Acceleration / accMag) * Phys::SPH::maxAcc;
		}
	}
}