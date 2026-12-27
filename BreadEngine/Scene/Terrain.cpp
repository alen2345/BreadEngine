#include "Scene/Terrain.h"
#include "Debug/Log.h"

#include <vector>
#include <limits>

#define STB_PERLIN_IMPLEMENTATION
#include <stb_perlin.h>

static float SampleHeight(float worldX, float worldZ, float heightScale, float noiseScale)
{
	float n = stb_perlin_noise3(worldX * noiseScale, 0.0f, worldZ * noiseScale, 0, 0, 0);

	return n * heightScale;
}

bool Terrain::Generate(int chunksPerSide, int chunkResolution, float cellSize, float uvTileSize,
	float heightScale, float noiseScale)
{
	m_Chunks.clear();

	const float epsilon = 0.1f;
	const int totalGrid = chunksPerSide * chunkResolution; //overall cells per side 

	for (int cz = 0; cz < chunksPerSide; ++cz)
	{
		for (int cx = 0; cx < chunksPerSide; ++cx)
		{
			std::vector<float> vertices;
			vertices.reserve((chunkResolution + 1) * (chunkResolution + 1) * 8);

			glm::vec3 minB(std::numeric_limits<float>::max());
			glm::vec3 maxB(-std::numeric_limits<float>::max());

			//Local vertex loop
			for (int lz = 0; lz <= chunkResolution; ++lz)
			{
				for (int lx = 0; lx <= chunkResolution; ++lx)
				{
					int globalX = cx * chunkResolution + lx;
					int globalZ = cz * chunkResolution + lz;

					float worldX = (globalX - totalGrid / 2.0f) * cellSize;
					float worldZ = (globalZ - totalGrid / 2.0f) * cellSize;
					float worldY = SampleHeight(worldX, worldZ, heightScale, noiseScale);

					//Sample 4 neighbors to estimate slope
					float hL = SampleHeight(worldX - epsilon, worldZ, heightScale, noiseScale);
					float hR = SampleHeight(worldX + epsilon, worldZ, heightScale, noiseScale);
					float hD = SampleHeight(worldX, worldZ - epsilon, heightScale, noiseScale);
					float hU = SampleHeight(worldX, worldZ + epsilon, heightScale, noiseScale);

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

					minB = glm::min(minB, glm::vec3(worldX, worldY, worldZ));
					maxB = glm::max(maxB, glm::vec3(worldX, worldY, worldZ));
				}
			}

			std::vector<unsigned int> indices;
			indices.reserve(chunkResolution * chunkResolution * 6);
			auto index = [chunkResolution](int x, int z) { return z * (chunkResolution + 1) + x; };

			for (int lz = 0; lz < chunkResolution; ++lz)
			{
				for (int lx = 0; lx < chunkResolution; ++lx)
				{
					unsigned int i00 = index(lx, lz);
					unsigned int i10 = index(lx + 1, lz);
					unsigned int i11 = index(lx + 1, lz + 1);
					unsigned int i01 = index(lx, lz + 1);

					indices.insert(indices.end(), { i00, i10, i11, i11, i01, i00 });
				}
			}

			Chunk chunk;
			if (!chunk.mesh.Create(vertices, indices))
			{
				LOG_ERROR("Terrain: failed to create chunk! ({}, {})", cx, cz);
				return false;
			}

			chunk.mesh.SetupInstancing(1);

			chunk.center = (minB + maxB) * 0.5f;
			chunk.radius = glm::length(maxB - chunk.center); //sphere covering the bounding box

			m_Chunks.push_back(std::move(chunk));
		}
	}

	LOG_INFO("Terrain: generated {} chunks ({}x{}, {} cells each)",
		m_Chunks.size(), chunksPerSide, chunksPerSide, chunkResolution);
	return true;
}

void Terrain::Draw(const Frustum& frustum, bool enableCulling)
{
	static std::vector<glm::mat4> identityInstance = { glm::mat4(1.0f)};

	m_ChunksDrawn = 0;
	m_ChunksCulled = 0;
	
	for (auto& chunk : m_Chunks)
	{
		if (enableCulling && !frustum.SphereInFrustum(chunk.center, chunk.radius))
		{
			++m_ChunksCulled;
			continue;
		}

		chunk.mesh.UpdateInstances(identityInstance);
		chunk.mesh.DrawInstanced(1);
		++m_ChunksDrawn;
	}
}

void Terrain::Destroy()
{
	for (auto& chunk : m_Chunks)
		chunk.mesh.Destroy();
	m_Chunks.clear();
}