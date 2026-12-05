#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>

#include <vector>
#include <string>
#include <random>
#include <iostream>

#include "rigidBodySystem.h"
#include "mesh.h"
#include "container.h"

rigidBodySystem::rigidBodySystem() {}

void rigidBodySystem::resetSystem(Mesh& inMesh) 
{
	rBody.release();
	assert(rBody == nullptr);
	for (int i = 0; i < inMesh.vertices.size(); i++) {
		inMesh.vertices[i] = inMesh.originalVertices[i];
	}
	summonRigidBody(inMesh);
}

void rigidBodySystem::summonRigidBody(const Mesh& inMesh) 
{
	rBody = std::make_unique<rigidBody>();

	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_real_distribution<float> dist(-1.0f, 1.0f);

	// Give Rigid body a random position velocity and angular velocity
	glm::vec3 pRand = { dist(gen), dist(gen), dist(gen) };
	glm::vec3 aRand = { dist(gen), dist(gen), dist(gen) };
	rBody->pVelocity = pRand;
	rBody->aVelocity = aRand / 2.5f;

	calculateComponents(inMesh);
	rBody->aMomentum = rBody->MoI * rBody->aVelocity;
}

void rigidBodySystem::summonRigidBodyCollider(const Mesh& inMesh) 
{
	rigidBodyCollider.initializeContainer(inMesh);
}

rigidBody& rigidBodySystem::getRigidBodyData()
{
	return *rBody;
}

void rigidBodySystem::processInputs(const std::string action, const float amount) 
{
	if (action == "ChangeRestitution") {
		rb_SysSettings.restitution += amount;
		std::cout << "Coefficient of restitution is now: " << rb_SysSettings.restitution << std::endl;
	}
	if (action == "ChangeStickiness") {
		rb_SysSettings.stickiness += amount;
		std::cout << "Coefficient of stickiness is now: " << rb_SysSettings.stickiness << std::endl;
	}
}

/********************************

 Physics Functions

*********************************/

void rigidBodySystem::calculateComponents(const Mesh& inMesh)
{
	// Init particle masses
	rBody->rNodes.resize(inMesh.vertices.size());
	for (rigidBodyNode& n : rBody->rNodes) { n.mass = rb_SysSettings.particleMass; }

	// init rMatrix to a rotation matrix
	rBody->rMatrix = glm::mat3(1.0f);

	// init total mass and CoM
	float mTotal = 0.0f;
	glm::vec3 CoM = glm::vec3(0.0f);
	for (size_t i = 0; i < inMesh.vertices.size(); i++) {
		CoM += inMesh.vertices[i].position * rb_SysSettings.particleMass;
		mTotal += rb_SysSettings.particleMass;
	}
	rBody->totalMass = mTotal;
	rBody->CenterOfMass = CoM / mTotal;

	// init lever arms
	for (size_t i = 0; i < inMesh.vertices.size(); i++) {
		rBody->rNodes[i].leverArm = inMesh.vertices[i].position - rBody->CenterOfMass;
	}

	// 
	glm::vec3 torque(0.0f);
	glm::mat3 I(0.0f);
	for (int i = 0; i < rBody->rNodes.size(); i++) {
		torque += glm::cross((rBody->rMatrix * rBody->rNodes[i].leverArm), rBody->torque);
		glm::mat3 Itemp = rb_SysSettings.particleMass * (glm::dot(rBody->rNodes[i].leverArm, rBody->rNodes[i].leverArm) * glm::mat3(1.0f) - glm::outerProduct(rBody->rNodes[i].leverArm, rBody->rNodes[i].leverArm));
		I += Itemp;
	}
	rBody->MoI = I;
}

void rigidBodySystem::updateParticles(const float dt) 
{
	integrate(dt);
	
	/*rBody->aMomentum += rBody->torque * dt;
	rBody->pVelocity += (rBody->pForce / rBody->totalMass) * dt;
	glm::mat3 I = rBody->rMatrix * rBody->MoI * glm::transpose(rBody->rMatrix);
	rBody->aVelocity = glm::inverse(I) * rBody->aMomentum;*/

	collisionHandle(dt);

}

void rigidBodySystem::updateForces() 
{
	rBody->pForce = glm::vec3(0.0f, -0.5f, 0.0f);
	rBody->torque = glm::vec3(0.0f, 0.0f, 0.0f);

	for (rigidBodyNode& n : rBody->rNodes) {
		glm::vec3 nForce = rb_SysSettings.particleMass * glm::vec3(0.0f, 0.0f, 0.0f);
		rBody->pForce += nForce;
		glm::vec3 r = rBody->rMatrix * n.leverArm;
		rBody->torque += glm::cross(r, nForce);
	}
}

void rigidBodySystem::leapFrog(const float dt) 
{
	rBody->CenterOfMass += 0.5f * rBody->pVelocity * dt;

	float angle = glm::length(rBody->aVelocity) * dt;
	if (angle > 0.000001f) {
		glm::vec3 axis = glm::normalize(rBody->aVelocity);
		glm::quat quaternion = glm::angleAxis(angle, axis);
		rBody->rMatrix = rBody->rMatrix * glm::mat3_cast(quaternion);
	}

	updateForces();

	rBody->aMomentum += rBody->torque * dt;
	rBody->pVelocity += (rBody->pForce / rBody->totalMass) * dt;

	glm::mat3 I = rBody->rMatrix * rBody->MoI * glm::transpose(rBody->rMatrix);
	rBody->aMomentum = I * rBody->aVelocity;
	rBody->aVelocity = glm::inverse(I) * rBody->aMomentum;

	rBody->CenterOfMass += 0.5f * rBody->pVelocity * dt;
}

void rigidBodySystem::integrate(const float dt) 
{
	double a = 1.0f / (4.0f - std::pow(4.0, 1.0 / 3.0));
	double b = 1.0 - 4.0 * a;

	leapFrog(dt * a);
	leapFrog(dt * a);
	leapFrog(dt * b);
	leapFrog(dt * a);
	leapFrog(dt * a);
}

// new fixed collision handler with bisection method from slides
void rigidBodySystem::collisionHandle(const float dt) {
	float bound = 2.5f;
	float testdt = dt;

	while (testdt > 0.0f) {
		float dtHigh = testdt;
		int colNode = -1;
		int colAxis = -1;
		glm::vec3 colNorm(0.0f);

		for (int i = 0; i < rBody->rNodes.size(); i++) {
			glm::vec3 leverArm = rBody->rNodes[i].leverArm;
			glm::vec3 ra = rBody->rMatrix * leverArm;
			glm::vec3 xOld = rBody->CenterOfMass + ra;

			float angle = glm::length(rBody->aVelocity) * testdt;
			glm::mat3 Rdt = glm::mat3(1.0f);
			if (angle > 0.000001f) {
				glm::vec3 axis = glm::normalize(rBody->aVelocity);
				glm::quat quaternion = glm::angleAxis(angle, axis);
				Rdt = glm::mat3_cast(quaternion);
			}
			glm::vec3 xNew = rBody->CenterOfMass + rBody->pVelocity * testdt + Rdt * ra;

			for (int axis = 0; axis < 3; axis++) {
				glm::vec3 n(0.0f);
				if (xOld[axis] < -bound && xNew[axis] < -bound) { continue; }
				if (xOld[axis] > bound && xNew[axis] > bound) { continue; }
				if (xOld[axis] < -bound || xNew[axis] < -bound) { n[axis] = 1.0f; }
				else if (xOld[axis] > bound || xNew[axis] > bound) { n[axis] = -1.0f; }
				else { continue; }

				glm::vec3 xP = glm::vec3(0.0f);
				if (n[axis] > 0) { xP[axis] = -bound; }
				else { xP[axis] = bound; }
				float fOld = glm::dot(n, xOld - xP);
				float fNew = glm::dot(n, xNew - xP);
				if (fOld * fNew >= 0.0f) { continue; }

				float dt1 = 0.0f;
				float dt2 = testdt;
				float tolerance = 0.000001;
				float dtCand = dt2;

				for (int iter = 0; iter < 10; iter++) {
					float dtMid = 0.5f * (dt1 + dt2);
					float midAngle = glm::length(rBody->aVelocity) * dtMid;
					glm::mat3 Rmid = glm::mat3(1.0f);
					if (midAngle > 0.00001f) {
						glm::vec3 axis = glm::normalize(rBody->aVelocity);
						glm::quat q = glm::angleAxis(midAngle, axis);
						Rmid = glm::mat3_cast(q);
					}

					glm::vec3 xMid = rBody->CenterOfMass + rBody->pVelocity * dtMid + Rmid * ra;
					float fMid = glm::dot(n, xMid - xP);
					if (fabs(fMid) < tolerance) { dtCand = dtMid; break; }
					if (fOld * fMid > 0.0f) { dt1 = dtMid; fOld = fMid; }
					else dt2 = dtMid;
					dtCand = dtMid;
				}

				if (dtCand < dtHigh) {
					dtHigh = dtCand;
					colNode = i;
					colAxis = axis;
					colNorm = n;
				}
				if (dtHigh < 0.00001) { dtHigh = 0.00001; }
			}
		}
		if (colNode == -1) {
			rBody->CenterOfMass += rBody->pVelocity * testdt;
			float angle = glm::length(rBody->aVelocity) * testdt;
			if (angle > 0.000001) {
				glm::vec3 axis = glm::normalize(rBody->aVelocity);
				glm::quat q = glm::angleAxis(angle, axis);
				rBody->rMatrix =  rBody->rMatrix * glm::mat3_cast(q);
			}
			break;
		}
		if (testdt < 0.000001) {
			testdt = 0.0;
			break;
		}

		rBody->CenterOfMass += rBody->pVelocity * dtHigh;
		float angleHit = glm::length(rBody->aVelocity) * dtHigh;
		glm::mat3 RHit = glm::mat3(1.0f);
		if (angleHit > 0.000001) {
			glm::vec3 axis = glm::normalize(rBody->aVelocity);
			glm::quat q = glm::angleAxis(angleHit, axis);
			RHit = glm::mat3_cast(q);
		}
		rBody->rMatrix = rBody->rMatrix * RHit;

		glm::mat3 I = rBody->rMatrix * rBody->MoI * glm::transpose(rBody->rMatrix);
		rBody->aMomentum = I * rBody->aVelocity;
		glm::vec3 ra = rBody->rMatrix * rBody->rNodes[colNode].leverArm;
		glm::vec3 vp = rBody->pVelocity + glm::cross(rBody->aVelocity, ra);
		float vn = glm::dot(vp, colNorm);
		if (vn < -0.05f) {
			glm::vec3 nCross = glm::cross(colNorm, ra);
			float m = rBody->rNodes[colNode].mass;
			float M = rBody->totalMass;

			float numerator = -(1.0f + rb_SysSettings.restitution) * glm::dot(rBody->pVelocity + glm::cross(rBody->aVelocity, ra), colNorm);
			float denominator = 1.0 + ((m * m) / M) + glm::dot(nCross, glm::inverse(I) * nCross);
			float A = numerator / denominator;

			rBody->pVelocity += A * colNorm;
			rBody->aMomentum += glm::cross( ra, A * colNorm);
			rBody->aVelocity = glm::inverse(I) * rBody->aMomentum;

			
			float omegaMax = 5.0f;
			if (glm::length(rBody->aVelocity) > omegaMax) {
				rBody->aVelocity = glm::normalize(rBody->aVelocity) * omegaMax;
				rBody->aMomentum = I * rBody->aVelocity;
			}
			

			glm::vec3 vt = vp - vn * colNorm;
			float vtLen = glm::length(vt);
			if (vtLen > 0.00001 && rb_SysSettings.stickiness > 0.0f) {
				glm::vec3 t = vt / vtLen;
				float fImpulse = -rb_SysSettings.stickiness * vtLen;
				rBody->pVelocity += fImpulse * t / M;
				rBody->aMomentum += glm::cross(ra, fImpulse * t);
				rBody->aVelocity = glm::inverse(I) * rBody->aMomentum;
			}

			float maxPen = 0.0f;
			for (int i = 0; i < rBody->rNodes.size(); i++) {
				glm::vec3 raNew = rBody->rMatrix * rBody->rNodes[i].leverArm;
				glm::vec3 currX = rBody->CenterOfMass + raNew;
				float pen = 0.0f;
				if (currX[colAxis] < -bound) { pen = -bound - currX[colAxis]; }
				else if (currX[colAxis] > bound) { pen = bound - currX[colAxis]; }
				if (glm::abs(pen) > glm::abs(maxPen)) { maxPen = pen; }
			}
			if (glm::abs(maxPen) > 0.001f) {
				rBody->CenterOfMass[colAxis] += maxPen;
			}

			
		}
		else {
			rBody->aVelocity *= 0.95f;
			rBody->aMomentum = I * rBody->aVelocity;
		}

		testdt -= dtHigh;
	}
}


/*void rigidBodySystem::handleCollisions(const float dt)
{
	float bound = 2.5f;
	float M = rBody->totalMass;

	for (rigidBodyNode& testNode : rBody->rNodes) {
		float m = testNode.mass;
		glm::vec3 ra = rBody->rMatrix * testNode.leverArm;
		glm::vec3 nPos = rBody->CenterOfMass + ra;

		for (int axis = 0; axis < 3; axis++) {
			glm::vec3 n = glm::vec3(0.0f);

			if (nPos[axis] < -bound) { n[axis] = 1.0f; }
			else if (nPos[axis] > bound){ n[axis] = -1.0f; }
			else { continue; }

			glm::vec3 vp = rBody->pVelocity + glm::cross(rBody->aVelocity, ra);
			float vn = glm::dot(vp, n);
			if (vn <= 0.0f) {
				glm::mat3 I = rBody->rMatrix * rBody->MoI * glm::transpose(rBody->rMatrix);

				glm::vec3 nCross = glm::cross(n, ra);

				float vcm = glm::dot(rBody->pVelocity, n);
				float numerator = -2.0f * vn - (m / M) * glm::dot(rBody->aVelocity, nCross);
				float denominator = (1.0f / M) * glm::dot(nCross, glm::inverse(I) * nCross);
				float A = numerator / denominator;
				
				rBody->pVelocity += (A * n);
				glm::vec3 r = rBody->rMatrix * ra;
				rBody->aMomentum += m * glm::cross(A * n, r);
				rBody->aVelocity = glm::inverse(I) * rBody->aMomentum;

				glm::vec3 vt = vp - vn * n;
				float vtLength = glm::length(vt);

				if (vtLength > 0.000001) {
					glm::vec3 t = vt / vtLength;

					rBody->pVelocity += (-rb_SysSettings.stickiness * vtLength * t) / rBody->totalMass;
					rBody->aMomentum += glm::cross(ra, -rb_SysSettings.stickiness * vtLength * t);
					rBody->aVelocity = glm::inverse(I) * rBody->aMomentum;
				}

				float maxPen = 0.0f;
				for (rigidBodyNode& penN : rBody->rNodes) {
					glm::vec3 penPos = rBody->CenterOfMass + rBody->rMatrix * penN.leverArm;
					float pen = 0.0f;
					if (penPos[axis] < -bound) { pen = -bound - penPos[axis]; }
					else if (penPos[axis] > bound) { pen = penPos[axis] - bound; }
					maxPen = glm::max(maxPen, pen);
				}

				rBody->CenterOfMass += n * maxPen;

				//break;
			}
		}
	}
}*/





