#ifndef FLOCKINGSYSTEM_H
#define FLOCKINGSYSTEM_H

#include <glm/glm.hpp>

#include <vector>

#include "mesh.h"
#include "vertex.h"
#include "flockingParticle.h"

struct Settings
{
	int flockSize = 1000; // W
	float birdSize = 0.2f;
	float boundingBoxScale = 2.5f;
	float restitution = 1.0f; // C
	float stickiness = 0.0f; // S
	float centering = 0.8f; // Z
	float avoidance = 0.3f; // X
	float velocity_matching = 0.2f; // V
	float accBudget = 5000.0f; // B
	float Range = 1.3f; // E
	float RangeAmp = 0.4f; // Q
	float AngleFOV = 50.0f; // N 
	float AngleFOVamp = 20.0f; // M
	float cosTheta = 0.0f;
	float cosThetaAmp = 0.0f;
};

enum class inputType
{
	FLOCKSIZE,
	BIRDSIZE,
	RESTITUTION,
	STICKINESS,
	CENTERING,
	AVOIDANCE,
	VEL_MATCHING,
	ACC_BUDGET,
	RANGE,
	RANGE_AMP,
	ANGLE_FOV,
	ANGLE_FOV_AMP,
};

class flockingSystem
{
public:
	flockingSystem();

	void summonFlock();
	void resetFlock();

	void updateParticles(const float dt);

	void processInputs(const inputType input, const float amount);

	float getBBScale() { return f_SysSettings.boundingBoxScale; }
	std::vector<fParticle>& getParticles() { return fParticles; }

private:
	void calculate();
	void integrate(const float dt);
	void handleCollisions(const float dt);
	float findRange(const fParticle& fPa, const fParticle& fPb, const glm::vec3 dist);
	float findFOV(const fParticle& fPa, const fParticle& fPb, const glm::vec3& dist);


	std::vector<fParticle> fParticles;
	Settings f_SysSettings;
};

#endif // !FLOCKINGSYSTEM_H
