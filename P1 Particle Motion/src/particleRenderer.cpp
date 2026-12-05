#include <glad/glad.h>
#include <glm/glm.hpp>

#include <vector>

#include "particleRenderer.h"
#include "particle.h"
#include "cube.h"

// Here we construct buffers for our particles
particleRenderer::particleRenderer(const std::vector<particle>& particles) {
	glGenVertexArrays(1, &VAO);
	glBindVertexArray(VAO);
	glGenBuffers(1, &VBO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(particle) * particles.size(), particles.data(), GL_DYNAMIC_DRAW);

	currentBufferSize = sizeof(particle) * particles.size();

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(particle), (void*)offsetof(particle, pos));
	glEnableVertexAttribArray(0);
	glBindVertexArray(0);

	particleCount = static_cast<GLsizei>(particles.size());
}

// Here we clear and cleanup our particle buffers
particleRenderer::~particleRenderer() {
	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
}

// Here we draw the particles on screen using our buffers
void particleRenderer::drawParticles() {
	glBindVertexArray(VAO);
	glDrawArrays(GL_POINTS, 0, particleCount);
}

// Here we swap the buffers for our particles
void particleRenderer::swapBuffers(std::vector<particle>& particles) {
	glBindBuffer(GL_ARRAY_BUFFER, VBO);

	GLuint newSize = sizeof(particle) * particles.size();

	if (newSize != currentBufferSize) {
		glBufferData(GL_ARRAY_BUFFER, newSize, particles.data(), GL_DYNAMIC_DRAW);
		currentBufferSize = newSize;
	}
	else {
		glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(particle) * particles.size(), particles.data());
	}

	particleCount = static_cast<GLsizei>(particles.size());
}
