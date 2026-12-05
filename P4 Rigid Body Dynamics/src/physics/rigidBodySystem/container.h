#ifndef CONTAINER_H
#define CONTAINER_H

#include <glad/glad.h>
#include <glm/glm.hpp>

#include <vector>
#include <iostream>

#include "mesh.h"
#include "vertex.h"

struct triangle {
	glm::vec3 p0, p1, p2;
	glm::vec3 normal;
};

struct container {
	std::vector<triangle> triangles;

	void initializeContainer(const Mesh& containerMesh) {
		for (int i = 0; i < containerMesh.indices.size(); i += 3) {
			triangle t;
			t.p0 = containerMesh.vertices[containerMesh.indices[i]].position;
			t.p1 = containerMesh.vertices[containerMesh.indices[i + 1]].position;
			t.p2 = containerMesh.vertices[containerMesh.indices[i + 2]].position;
			t.normal = glm::normalize(glm::cross(t.p1 - t.p2, t.p2 - t.p0));
			triangles.push_back(t);
		}
		//std::cout << "Container loaded successfully" << std::endl;
	}
};



#endif // !CONTAINER_H