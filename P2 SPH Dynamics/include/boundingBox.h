#ifndef BOUNDINGBOX_H
#define BOUNDINGBOX_H

#include <glad/glad.h>
#include <glm/glm.hpp>

#include <vector>

class BoundingBox
{
public:
	BoundingBox(float min, float max);

	void setBBVertices(std::vector<glm::vec3>);
	void setBBIndices(std::vector<GLuint>);

	std::vector<glm::vec3> getBBVertices();
	std::vector<GLuint> getBBIndices();

private:
	std::vector<glm::vec3> _BBVertices;
	std::vector<GLuint> _BBIndices;
	std::vector<glm::vec3> _BBColors;

	float _min;
	float _max;
};

#endif // !BOUNDINGBOX_H
