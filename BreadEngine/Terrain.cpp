#include "Terrain.h"
#include "Log.h"

#include <vector>

bool Terrain::Generate(int gridSize, float cellSize, float uvTileSize)
{
	std::vector<float> vertices;
	vertices.reserve((gridSize + 1) * (gridSize + 1) * 8);

	for (int z = 0; z <= gridSize; ++z)
	{
		for (int x = 0; x <= gridSize; ++x)
		{
			float worldX = (x - gridSize / 2.0f) * cellSize;
			float worldZ = (z - gridSize / 2.0f) * cellSize;

			vertices.push_back(worldX);
			vertices.push_back(0.0f);
			vertices.push_back(worldZ);

			//Normal
			vertices.push_back(0.0f);
			vertices.push_back(1.0f);
			vertices.push_back(0.0f);

			//UV tiles
			vertices.push_back(worldX / uvTileSize);
			vertices.push_back(worldZ / uvTileSize);
		}
	}

	std::vector<unsigned int> indices;
	indices.reserve(gridSize * gridSize * 6);

	auto index = [gridSize](int x, int z) { return z * (gridSize + 1) + x; };

	for (int z = 0; z < gridSize; ++z)
	{
		for (int x = 0; x < gridSize; ++x)
		{
			unsigned int i00 = index(x, z);
			unsigned int i10 = index(x + 1, z);
			unsigned int i11 = index(x + 1, z + 1);
			unsigned int i01 = index(x, z + 1);

			indices.insert(indices.end(), { i00, i10, i11, i11, i01, i00 });
		}
	}

	if (!m_Mesh.Create(vertices, indices))
	{
		LOG_ERROR("Terrain: failed to create mesh!");
		return false;
	}

	m_Mesh.SetupInstancing(1);
	return true;
}

void Terrain::Draw()
{
	std::vector<glm::mat4> model = { m_Transform.GetMatrix() };
	m_Mesh.UpdateInstances(model);
	m_Mesh.DrawInstanced(1);
}

void Terrain::Destroy()
{
	m_Mesh.Destroy();
}