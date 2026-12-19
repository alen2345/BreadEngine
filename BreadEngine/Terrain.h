#pragma once 

#include "Mesh.h"
#include "Transform.h"

class Terrain
{
public:
	Terrain() = default;

	//gridSize = number of cells per side
	//cellSize = world-space size of each cell
	//uvTileSize = world units per texture repeat

	bool Generate(int gridSize, float cellSize, float uvTileSize,
		float heightScale, float noiseScale);

	void Draw();
	void Destroy();

private:
	Mesh m_Mesh;
	Transform m_Transform;
};