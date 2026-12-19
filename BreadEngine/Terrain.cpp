#include "Terrain.h"
#include "Log.h"

#include <vector>

#define STB_PERLIN_IMPLEMENTATION
#include <stb_perlin.h>

static float SampleHeight(float worldX, float worldZ, float heightScale, float noiseScale)
{
	float n = stb_perlin_noise3(worldX * noiseScale, 0.0f, worldZ * noiseScale, 0, 0, 0);

	return n * heightScale;
}

bool Terrain::Generate(int gridSize, float cellSize, float uvTileSize,
	float heightScale, float noiseScale)
{
	std::vector<float> vertices;
	vertices.reserve((gridSize + 1) * (gridSize + 1) * 8);

	const float epsilon = 0.1f;

	for (int z = 0; z <= gridSize; ++z)
	{
		for (int x = 0; x <= gridSize; ++x)
		{
			float worldX = (x - gridSize / 2.0f) * cellSize;
			float worldZ = (z - gridSize / 2.0f) * cellSize;
			float worldY = SampleHeight(worldX, worldZ, heightScale, noiseScale);

			//Sample 4 neighbors to estimate slope
			float hL = SampleHeight(worldX - epsilon, worldZ, heightScale, noiseScale);
			float hR = SampleHeight(worldX + epsilon, worldZ, heightScale, noiseScale);
			float hD = SampleHeight(worldX, epsilon - worldZ, heightScale, noiseScale);
			float hU = SampleHeight(worldX, epsilon + worldZ, heightScale, noiseScale);

			//2 tangent vectors along the surface, built from height differences
			glm::vec3 tangentX(2.0f * epsilon, hR - hL, 0.0f);
			glm::vec3 tangentZ(0.0f, hU - hD, 2.0f * epsilon);
			glm::vec3 normal = glm::normalize(glm::cross(tangentZ, tangentX));

			vertices.push_back(worldX);
			vertices.push_back(worldY);
			vertices.push_back(worldZ);

			//Normal
			vertices.push_back(normal.x);
			vertices.push_back(normal.y);
			vertices.push_back(normal.z);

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