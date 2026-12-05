#ifndef PARTICLERENDERER_H
#define PARTICLERENDERER_H

#include <glad/glad.h>
#include <glm/glm.hpp>

#include <vector>
#include <iostream>
#include <cstddef>
#include <memory>

#include "SPHParticle.h"

template <typename ParticleT>
class ParticleRenderer {
public:
	ParticleRenderer()
	{
		

		// Particle billboard quad
		float quadVerts[] = {
			-1.0f, -1.0f,
			 1.0f, -1.0f,
			 1.0f,  1.0f,
			-1.0f,  1.0f
		};

		unsigned int quadInds[] = {
			0, 1, 2,
			2, 3, 0
		};

		// Initialize Buffer Objects
		glGenVertexArrays(1, &_VAO);
		glBindVertexArray(_VAO);

		glGenBuffers(1, &_quadVBO);
		glBindBuffer(GL_ARRAY_BUFFER, _quadVBO);
		glBufferData(GL_ARRAY_BUFFER, sizeof(quadVerts), quadVerts, GL_STATIC_DRAW); // Init _VBO to be empty

		glGenBuffers(1, &_quadEBO);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, _quadEBO);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(quadInds), quadInds, GL_STATIC_DRAW);
		glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
		glEnableVertexAttribArray(0);


		glGenBuffers(1, &_iVBO);
		glBindBuffer(GL_ARRAY_BUFFER, _iVBO);
		glBufferData(GL_ARRAY_BUFFER, 0, nullptr, GL_DYNAMIC_DRAW);

		

		// Setup attributes
		glBindBuffer(GL_ARRAY_BUFFER, _iVBO);

		glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(ParticleT), (void*)offsetof(ParticleT, Position));
		glEnableVertexAttribArray(1); // Position
		glVertexAttribDivisor(1, 1);
		glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, sizeof(ParticleT), (void*)offsetof(ParticleT, Color));
		glEnableVertexAttribArray(2); // Color
		glVertexAttribDivisor(2, 1);
		glVertexAttribPointer(3, 1, GL_FLOAT, GL_FALSE, sizeof(ParticleT), (void*)offsetof(ParticleT, Radius));
		glEnableVertexAttribArray(3); // Radius
		glVertexAttribDivisor(3, 1);

		glBindBuffer(GL_ARRAY_BUFFER, 0);
		glBindVertexArray(0);

		// Initialize counts
		_particleCount = 0;
		_currentBufferSize = 0;
	}

	~ParticleRenderer()
	{
		glDeleteVertexArrays(1, &_VAO);
		glDeleteBuffers(1, &_quadVBO);
		glDeleteBuffers(1, &_quadEBO);
		glDeleteBuffers(1, &_iVBO);
	}

	void updateGPU(const std::vector<ParticleT>& particles)
	{
		glBindBuffer(GL_ARRAY_BUFFER, _iVBO);

		GLuint newSize = sizeof(ParticleT) * particles.size();

		if (newSize != _currentBufferSize)
		{
			glBufferData(GL_ARRAY_BUFFER, newSize, particles.data(), GL_DYNAMIC_DRAW);
			_currentBufferSize = newSize;
			//std::cout << "new buffer size is " << newSize;
		}
		else if (newSize > 0)
		{
			glBufferSubData(GL_ARRAY_BUFFER, 0, newSize, particles.data());
		}

		_particleCount = static_cast<GLsizei>(particles.size());
	}

	void drawParticles() const
	{
		glBindVertexArray(_VAO);
		glDrawElementsInstanced(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0, _particleCount);
		glBindVertexArray(0);
	}

private:
	GLuint _VAO;
	GLuint _quadVBO;
	GLuint _quadEBO;
	GLuint _iVBO;
	GLuint _particleCount;
	GLuint _currentBufferSize;
};


#endif // !PARTICLERENDERER_H
