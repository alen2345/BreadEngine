#pragma once

#include "Mesh/Mesh.h"
#include "Transform.h"

#include <string>
#include <vector>

class Model
{
public:
	Model() = default;

	bool LoadFromFile(const std::string& path);
	void Draw();
	void Destroy();

	Transform transform; //-Place/Scale the whole model from outside.

private:
	std::vector<Mesh> m_Meshes; // one per glTF primitive
};