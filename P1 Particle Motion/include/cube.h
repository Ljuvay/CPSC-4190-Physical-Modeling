#ifndef CUBE_H
#define CUBE_H

#include <glad/glad.h>
#include <glm/glm.hpp>

#include <vector>

struct Cube {
	std::vector<glm::vec3> vertices;
	std::vector<unsigned int> indices;

	void buildCube() {
		// Create box vertices
		for (int i = -1; i <= 1; i += 2) {
			for (int j = -1; j <= 1; j += 2) {
				for (int k = -1; k <= 1; k += 2) {
					glm::vec3 corner{ static_cast<float>(i),static_cast<float>(j),static_cast<float>(k) };
					vertices.push_back(corner);
				}
			}
		}
		// Create box indices (hardcoded for now)
		indices = {
			0, 1, 4,
			1, 5, 4,

			2, 6, 3,
			3, 6, 7,

			0, 2, 1,
			1, 2, 3,

			4, 5, 6,
			5, 7, 6,

			0, 4, 2,
			2, 4, 6
		};
	};
};

#endif