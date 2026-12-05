#ifndef PARTICLE_RENDER_H
#define PARTICLE_RENDER_H

#include <glad/glad.h>
#include <glm/glm.hpp>

#include <vector>

#include "particle.h"

class particleRenderer {
public:
	particleRenderer(const std::vector<particle>& particles);
	~particleRenderer();

	void drawParticles();
	void swapBuffers(std::vector<particle>& particles);

private:
	GLuint VAO;
	GLuint VBO;
	GLuint particleCount;
	GLuint currentBufferSize;
};

#endif
