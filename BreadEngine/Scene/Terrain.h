#pragma once 

#include "Mesh/Mesh.h"
#include "Camera/Frustum.h"

#include <vector>
#include <glm/glm.hpp>

class Terrain
{
public:
	Terrain() = default;

	//chunksPerSide = number of chunks along each axis (4 => 4x4 = 16 total)
	//chunkResolution = cells per chunk per side
	//cellSize = world-space size of each cell
	//uvTileSize = world units per texture repeat

	bool Generate(int chunksPerSide, int chunkResolution, float cellSize, float uvTileSize,
		float heightScale, float noiseScale);

	void Draw(const Frustum& frustum, bool enableCulling);
	void Destroy();

	int GetChunksDrawn() const { return m_ChunksDrawn; }
	int GetChunksCulled() const { return m_ChunksCulled; }
	int GetChunksTotal() const { return (int)m_Chunks.size(); }

private:
	struct Chunk
	{
		Mesh mesh;
		glm::vec3 center{ 0.0f }; // world space on center for culling
		float radius = 0.0f; //bounding sphere radius for culling
	};

	std::vector<Chunk> m_Chunks;
	int m_ChunksDrawn = 0;
	int m_ChunksCulled = 0;
};