#ifndef SPATIALGRID_H
#define SPATIALGRID_H

#include <glm/glm.hpp>

#include <vector>

struct spatialGrid
{
	std::vector<std::vector<size_t>> cells;
	int nx, ny, nz;

	glm::vec3 LLC, UPC;

	float cellSize;
	float iCellSize;
	float BBsize;
};

#endif // !SPATIALGRID_H

