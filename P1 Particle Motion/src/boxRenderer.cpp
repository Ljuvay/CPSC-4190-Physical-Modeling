#include <glad/glad.h>
#include <glm/glm.hpp>

#include <vector>

#include "boxRenderer.h"
#include "cube.h"

// Here we will construct the buffers for our containing box
boxRenderer::boxRenderer(const std::vector<glm::vec3>& vertices, const std::vector<unsigned int>& indices) {
	glGenVertexArrays(1, &VAO);
	glBindVertexArray(VAO);

	glGenBuffers(1, &VBO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(glm::vec3) * vertices.size(), vertices.data(), GL_STATIC_DRAW);

	glGenBuffers(1, &EBO);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(unsigned int) * indices.size(), indices.data(), GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), (void*)0);
	glEnableVertexAttribArray(0);

	glBindVertexArray(0);

	indexCount = static_cast<GLsizei>(indices.size());
}

// Here we will clear/cleanup the buffers for our containing box
boxRenderer::~boxRenderer() {
	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
	glDeleteBuffers(1, &EBO);
}

// Here we will draw the containing box using its buffers
const void boxRenderer::drawCube() {
	glBindVertexArray(VAO);
	glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0);
}

// Here we will swap the buffers for our cube
void boxRenderer::swapBuffers() {
	return;
}
