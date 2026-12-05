#ifndef COLLISIONS_H
#define COLLISIONS_H

#include <glm/glm.hpp>

#include <vector>
#include <iostream>
#include <algorithm>

#include "BaseParticle.h"
#include "SphParticle.h"
#include "spatialGrid.h"
#include "SPHPhys.h"

namespace Phys::Collision
{
	
	template <typename ParticleT>
	spatialGrid buildGrid(const std::vector<ParticleT>& particles, float size, float h)
	{
		spatialGrid occupancyGrid;
		// First we create and pass a temporary particle in order to get the global particle radius size
		if (particles.empty())
		{
			return occupancyGrid;
		}

		occupancyGrid.cellSize = h; // Cellsize is 2 * (particle Radius)
		occupancyGrid.iCellSize = 1.0f / occupancyGrid.cellSize;
		occupancyGrid.BBsize = size * 0.5f;

		occupancyGrid.nx = (size * occupancyGrid.iCellSize) + 1;
		occupancyGrid.ny = occupancyGrid.nx;
		occupancyGrid.nz = occupancyGrid.nx;
		//std::cout << "nx: " << nx << "ny: " << ny << "nz: " << nz << std::endl; // Temp output to determine if cellsize is properly made 21

		// This grid will only hold indices of particles within the particles vector
		occupancyGrid.cells.resize(occupancyGrid.nx * occupancyGrid.ny * occupancyGrid.nz);

		// Iterate through each particle in the particle system and insert it into the occupancy gird accordingly
		for (size_t a = 0; a < particles.size(); a++) {
			int i = (particles[a].Position.x + occupancyGrid.BBsize) * occupancyGrid.iCellSize;
			int j = (particles[a].Position.y + occupancyGrid.BBsize) * occupancyGrid.iCellSize;
			int k = (particles[a].Position.z + occupancyGrid.BBsize) * occupancyGrid.iCellSize;

			i = std::clamp(i, 0, occupancyGrid.nx - 1);
			j = std::clamp(j, 0, occupancyGrid.ny - 1);
			k = std::clamp(k, 0, occupancyGrid.nz - 1);

			int index = i + occupancyGrid.nx * (j + occupancyGrid.ny * k);

			occupancyGrid.cells[index].push_back(a);
		}
		//std::cout << "occupancyGrid Size: " << occupancyGrid.cells.size() << std::endl;
		return occupancyGrid;
	}

	template <typename ParticleT>
	void updateGrid(std::vector<ParticleT>& particles, spatialGrid& grid)
	{
		// Clear
		/*for (std::vector<size_t>& cell : grid.cells) {
			cell.clear();
		}*/
		grid.cells.clear();
		grid.cells.resize(grid.nx * grid.ny * grid.nz);

		// Update
		for (size_t a = 0; a < particles.size(); a++) {
			int i = (particles[a].Position.x + grid.BBsize) * grid.iCellSize;
			int j = (particles[a].Position.y + grid.BBsize) * grid.iCellSize;
			int k = (particles[a].Position.z + grid.BBsize) * grid.iCellSize;
			i = std::clamp(i, 0, grid.nx - 1);
			j = std::clamp(j, 0, grid.ny - 1);
			k = std::clamp(k, 0, grid.nz - 1);
			int index = i + grid.nx * (j + grid.ny * k);
			grid.cells[index].push_back(a);
		}
	}

	template <typename ParticleT>
	void findNeighbors(ParticleT& p, const std::vector<ParticleT>& particles, const spatialGrid& grid)
	{
		p.neighbors.clear();
		p.neighbors.reserve(64);
		auto& neighbors = p.neighbors;

		float h = grid.cellSize;
		float h2 = h * h;

		int i = (p.Position.x + grid.BBsize) * grid.iCellSize;
		int j = (p.Position.y + grid.BBsize) * grid.iCellSize;
		int k = (p.Position.z + grid.BBsize) * grid.iCellSize;

		i = std::clamp(i, 0, grid.nx - 1);
		j = std::clamp(j, 0, grid.ny - 1);
		k = std::clamp(k, 0, grid.nz - 1);

		for (int iIter = -1; iIter <= 1; iIter++) {
			int testX = i + iIter;
			if (testX < 0 || testX >= grid.nx) { continue; }
			for (int jIter = -1; jIter <= 1; jIter++) {
				int testY = j + jIter;
				if (testY < 0 || testY >= grid.ny) { continue; }
				for (int kIter = -1; kIter <= 1; kIter++) {
					int testZ = k + kIter;
					if (testZ < 0 || testZ >= grid.nz) { continue; }

					int cellIndex2 = testX + grid.nx * (testY + grid.ny * testZ);
					for (int gridIter2 : grid.cells[cellIndex2]) {
						if (&p == &particles[gridIter2]) { continue; }
						glm::vec3 r_vec = p.Position - particles[gridIter2].Position;
						float r2 = glm::dot(r_vec, r_vec);
						if (r2 > h2) { continue; }
						p.neighbors.push_back(gridIter2);
					}
				}
			}
		}
	}

	void boundingBoxCollision(std::vector<SPHParticle>& particles, float dt);
}

#endif // !COLLISIONS_H