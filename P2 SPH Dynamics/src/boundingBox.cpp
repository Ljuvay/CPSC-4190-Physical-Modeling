#include <glad/glad.h>
#include <glm/glm.hpp>

#include <vector>
#include <iostream>

#include "boundingBox.h"

BoundingBox::BoundingBox(float min, float max) 
	: _min(min), _max(max)
{
	float vertDist = _max - _min;
	for(int x = _min; x <= _max; x+=vertDist) {
		for(int y = _min; y <= _max; y+=vertDist) {
			for(int z = _min; z <= _max; z+=vertDist) {
				_BBVertices.push_back(glm::vec3(x, y, z));
			}
		}
	}

	_BBIndices = {
		// Don't draw front face so we can see inside the box
		0,1,2,1,3,2,
		4,6,5,5,6,7,
		0,4,1,1,4,5,
		2,3,6,3,7,6,
		0,2,4,2,6,4,
	};
}

void BoundingBox::setBBVertices(std::vector<glm::vec3> vertices) {
	_BBVertices = vertices;
}

void BoundingBox::setBBIndices(std::vector<GLuint> indices) {
	_BBIndices = indices;
}

std::vector<glm::vec3> BoundingBox::getBBVertices() {
	return _BBVertices;
}

std::vector<GLuint> BoundingBox::getBBIndices() {
	return _BBIndices;
}