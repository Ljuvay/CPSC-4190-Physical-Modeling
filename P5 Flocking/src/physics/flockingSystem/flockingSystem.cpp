#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <vector>
#include <string>
#include <random>
#include <iostream>
#include <omp.h>

#include "flockingSystem.h"
#include "mesh.h"

flockingSystem::flockingSystem() {}

void flockingSystem::summonFlock()
{
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_real_distribution<float> dist(-f_SysSettings.boundingBoxScale, f_SysSettings.boundingBoxScale);

	for (int i = 0; i < f_SysSettings.flockSize; i++) {
		fParticle bird;
		bird.position = { dist(gen), dist(gen), dist(gen) };
		bird.velocity = { dist(gen), dist(gen), dist(gen) };
		bird.color = { (0.5f / dist(gen)) + 0.5f, (0.5f / dist(gen)) + 0.5f, (0.5f / dist(gen)) + 0.5f };
		bird.radius = f_SysSettings.birdSize;
		fParticles.push_back(bird);
	}
	std::cout << "summoning flock" << std::endl;
}

void flockingSystem::resetFlock()
{
	fParticles.clear();
	summonFlock();
}

void flockingSystem::updateParticles(const float dt) 
{
	f_SysSettings.cosTheta = glm::cos(glm::radians(f_SysSettings.AngleFOV));
	f_SysSettings.cosThetaAmp = glm::cos(glm::radians(f_SysSettings.AngleFOVamp + f_SysSettings.AngleFOV));
	calculate();
	integrate(dt);
	handleCollisions(dt);
}

void flockingSystem::processInputs(const inputType input, const float amount)
{
	
	switch (input) {
	case inputType::RESTITUTION:
		f_SysSettings.restitution += amount;
		std::cout << "Restitution is now: " << f_SysSettings.restitution << std::endl;
		break;
	case inputType::STICKINESS:
		f_SysSettings.stickiness += amount;
		std::cout << "Stickiness is now: " << f_SysSettings.stickiness << std::endl;
		break;
	case inputType::CENTERING:
		f_SysSettings.centering += amount;
		std::cout << "Centering is now: " << f_SysSettings.centering << std::endl;
		break;
	case inputType::AVOIDANCE:
		f_SysSettings.avoidance += amount;
		std::cout << "Avoidance is now: " << f_SysSettings.avoidance << std::endl;
		break;
	case inputType::VEL_MATCHING:
		f_SysSettings.velocity_matching += amount;
		std::cout << "Velocity Matching is now: " << f_SysSettings.velocity_matching << std::endl;
		break;
	case inputType::RANGE:
		f_SysSettings.Range += amount;
		std::cout << "Range is now: " << f_SysSettings.Range << std::endl;
		break;
	case inputType::RANGE_AMP:
		f_SysSettings.RangeAmp += amount;
		std::cout << "Range Amp is now: " << f_SysSettings.RangeAmp << std::endl;
		break;
	case inputType::ANGLE_FOV:
		f_SysSettings.AngleFOV += amount;
		std::cout << "FOV is now: " << f_SysSettings.AngleFOV << std::endl;
		break;
	case inputType::ANGLE_FOV_AMP:
		f_SysSettings.AngleFOVamp += amount;
		std::cout << "FOV Amp is now: " << f_SysSettings.AngleFOVamp << std::endl;
		break;
	case inputType::ACC_BUDGET:
		f_SysSettings.accBudget += amount;
		std::cout << "Acceleration Budget is now: " << f_SysSettings.accBudget << std::endl;
		break;
	case inputType::FLOCKSIZE:
		f_SysSettings.flockSize += amount;
		std::cout << "Flock Size is now: " << f_SysSettings.flockSize << std::endl;
		break;
	}
}

// PHYSICS

float flockingSystem::findRange(const fParticle& fPa, const fParticle& fPb, const glm::vec3 dist) 
{
	float distMag = glm::length(dist);
	if (distMag <= f_SysSettings.Range) 
	{ 
		return 1; 
	}
	else if (distMag > f_SysSettings.Range && distMag <= f_SysSettings.Range + f_SysSettings.RangeAmp) 
	{
		return 1 - ((distMag - f_SysSettings.Range) / f_SysSettings.RangeAmp);
	}
	else if (distMag > f_SysSettings.Range + f_SysSettings.RangeAmp)
	{
		return 0;
	}
	else {
		std::cout << "ERROR FINDING RANGE" << std::endl;
		return 1;
	}
}

float flockingSystem::findFOV(const fParticle& fPa, const fParticle& fPb, const glm::vec3& dist)
{
	float distMag = glm::length(dist);
	float velMag = glm::length(fPa.velocity);
	if (velMag < 0.000001f || distMag < 0.000001f) { return 1; }
	float cosAngle = glm::dot(dist, fPa.velocity) / (distMag * velMag);
	
	if (cosAngle >= f_SysSettings.cosTheta)
	{
		return 1;
	}
	else if (f_SysSettings.cosTheta > cosAngle && cosAngle > f_SysSettings.cosThetaAmp)
	{
		return 1 - ((f_SysSettings.cosTheta - cosAngle) / (f_SysSettings.cosTheta - f_SysSettings.cosThetaAmp));
	}
	else if (cosAngle <= f_SysSettings.cosThetaAmp)
	{
		return 0;
	}
	else {
		std::cout << "Theta: " << f_SysSettings.AngleFOV << " ThetaAmp: " << f_SysSettings.AngleFOVamp << std::endl;
		std::cout << "cosAngle: " << cosAngle << " cosTheta: " << f_SysSettings.cosTheta << " cosThetaAmp: " << f_SysSettings.cosThetaAmp << std::endl;
		std::cout << "ERROR FINDING FOV" << std::endl;
		return 1;
	}
}

void flockingSystem::calculate() 
{
	#pragma omp parallel for
	for (int i = 0; i < fParticles.size(); i++) 
	{
		fParticle& fPa = fParticles[i];
		fPa.acceleration = glm::vec3(0.0f);

		glm::vec3 Cavoid = glm::vec3(0.0f);
		glm::vec3 Vmatch = glm::vec3(0.0f);
		glm::vec3 Center = glm::vec3(0.0f);

		for (fParticle& fPb : fParticles)
		{
			if (&fPb == &fPa) { continue; }

			glm::vec3 posDiff = fPb.position - fPa.position;
			glm::vec3 velDiff = fPb.velocity - fPa.velocity;
			float distMag = glm::length(posDiff);

			float range = findRange(fPa, fPb, posDiff);
			if (range == 0) { continue; } // findFOV was like 20% of my CPU usage
			float FOV = findFOV(fPa, fPb, posDiff);

			Cavoid += (posDiff / (distMag * distMag)) * range * FOV;
			Vmatch += velDiff * range * FOV;
			Center += posDiff * range * FOV;
		}

		Cavoid *= -f_SysSettings.avoidance;
		float CavoidMag = glm::length(Cavoid);
		Vmatch *= f_SysSettings.velocity_matching;
		float VmatchMag = glm::length(Vmatch);
		Center *= f_SysSettings.centering;
		float CenterMag = glm::length(Center);

		// Acceleration Budget
		float residual = f_SysSettings.accBudget;
		glm::vec3 boidAcceleration = glm::vec3(0.0f);
		if (CavoidMag < residual) 
		{
			boidAcceleration += Cavoid;
			residual -= CavoidMag;
			if (VmatchMag < residual) 
			{
				boidAcceleration += Vmatch;
				residual -= VmatchMag;
				if (CenterMag < residual) 
				{
					boidAcceleration += Center;
				}
				else 
				{
					boidAcceleration += Center * (residual / CenterMag);
				}
			}
			else
			{
				boidAcceleration += Vmatch * (residual / VmatchMag);
			}
		}
		else
		{
			boidAcceleration = Cavoid * (residual / CavoidMag);
		}
		fPa.acceleration = fPa.acceleration + boidAcceleration;
	}
}

void flockingSystem::integrate(const float dt) 
{
	glm::vec3 totalVel = glm::vec3(0.0f);
	for (fParticle& fP : fParticles) {
		fP.velocity += fP.acceleration * dt;
		fP.position += fP.velocity * dt;
		totalVel += fP.velocity;
	}
}

void flockingSystem::handleCollisions(const float dt) 
{
	for (fParticle& fP : fParticles) {
		
		if (fP.position.x >= f_SysSettings.boundingBoxScale) 
		{ 
			fP.position.x = f_SysSettings.boundingBoxScale;
			fP.velocity.x = -fP.velocity.x * f_SysSettings.restitution;
			fP.velocity.y *= (1.0f - f_SysSettings.stickiness);
			fP.velocity.z *= (1.0f - f_SysSettings.stickiness);
		}
		if (fP.position.y >= f_SysSettings.boundingBoxScale) 
		{ 
			fP.position.y = f_SysSettings.boundingBoxScale;
			fP.velocity.y = -fP.velocity.y * f_SysSettings.restitution;
			fP.velocity.x *= (1.0f - f_SysSettings.stickiness);
			fP.velocity.z *= (1.0f - f_SysSettings.stickiness);

		}
		if (fP.position.z >= f_SysSettings.boundingBoxScale) 
		{
			fP.position.z = f_SysSettings.boundingBoxScale;
			fP.velocity.z = -fP.velocity.z * f_SysSettings.restitution;
			fP.velocity.x *= (1.0f - f_SysSettings.stickiness);
			fP.velocity.y *= (1.0f - f_SysSettings.stickiness);

		}
		if (fP.position.x <= -f_SysSettings.boundingBoxScale) 
		{
			fP.position.x = -f_SysSettings.boundingBoxScale;
			fP.velocity.x = -fP.velocity.x * f_SysSettings.restitution;
			fP.velocity.y *= (1.0f - f_SysSettings.stickiness);
			fP.velocity.z *= (1.0f - f_SysSettings.stickiness);
		}
		if (fP.position.y <= -f_SysSettings.boundingBoxScale) 
		{
			fP.position.y = -f_SysSettings.boundingBoxScale;
			fP.velocity.y = -fP.velocity.y * f_SysSettings.restitution;
			fP.velocity.x *= (1.0f - f_SysSettings.stickiness);
			fP.velocity.z *= (1.0f - f_SysSettings.stickiness);
		}
		if (fP.position.z <= -f_SysSettings.boundingBoxScale) 
		{ 
			fP.position.z = -f_SysSettings.boundingBoxScale;
			fP.velocity.z = -fP.velocity.z * f_SysSettings.restitution;
			fP.velocity.x *= (1.0f - f_SysSettings.stickiness);
			fP.velocity.y *= (1.0f - f_SysSettings.stickiness);
		}
	}
}
