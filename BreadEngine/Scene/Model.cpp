#include "Scene/Model.h"
#include "Debug/Log.h"

#define CGLTF_IMPLEMENTATION
#include <cgltf.h>

bool Model::LoadFromFile(const std::string& path)
{
	Destroy();

	cgltf_options options = {};
	cgltf_data* data = nullptr;

	cgltf_result result = cgltf_parse_file(&options, path.c_str(), &data);
	if (result != cgltf_result_success)
	{
		LOG_ERROR("Model: failed to parse '{}' (cgltf error {})", path, (int)result);
		return false;
	}

	//-Loads external .bin buffers
	result = cgltf_load_buffers(&options, data, path.c_str());
	if (result != cgltf_result_success)
	{
		LOG_ERROR("Model: failed to load buffers for '{}'(cgltf error {})", path, (int)result);
		cgltf_free(data);
		return false;
	}

	for (cgltf_size mi = 0; mi < data->meshes_count; ++mi)
	{
		const cgltf_mesh& gmesh = data -> meshes[mi];

		for (cgltf_size pi = 0; pi < gmesh.primitives_count; ++pi)
		{
			const cgltf_primitive& prim = gmesh.primitives[pi];

			const cgltf_accessor* posAcc = nullptr;
			const cgltf_accessor* normAcc = nullptr;
			const cgltf_accessor* uvAcc = nullptr;

			for (cgltf_size ai = 0; ai < prim.attributes_count; ++ai)
			{
				const cgltf_attribute& attr = prim.attributes[ai];
				if (attr.type == cgltf_attribute_type_position)
				{
					posAcc = attr.data;
				}
				else if (attr.type == cgltf_attribute_type_normal)
				{
					normAcc = attr.data;
				}
				else if (attr.type == cgltf_attribute_type_texcoord)
				{
					uvAcc = attr.data;
				}
			}

			if (!posAcc)
			{
				LOG_WARN("Model: primitive with no POSITION attribute, skipping");
				continue;
			}

			//vertex format: x,y,z|nx,ny,nz|u,v
			std::vector<float> vertices;
			vertices.reserve(posAcc->count * 8);


			for (cgltf_size v = 0; v < posAcc->count; ++v)
			{
				float pos[3] = { 0, 0, 0 };
				cgltf_accessor_read_float(posAcc, v, pos, 3);

				float normal[3] = { 0, 1, 0 }; //Fallback if the model has no normal.
				if (normAcc)
				{
					cgltf_accessor_read_float(normAcc, v, normal, 3);
				}

				float uv[2] = { 0, 0 };
				if (uvAcc)
				{
					cgltf_accessor_read_float(uvAcc, v, uv, 2);
				}

				vertices.insert(vertices.end(), { pos[0], pos[1], pos[2],
												normal[0], normal[1], normal[2],
												uv[0], uv[1] });
			}

			std::vector<unsigned int>indices;
			if (prim.indices)
			{
				indices.reserve(prim.indices->count);
				for (cgltf_size i = 0; i < prim.indices->count; ++i)
				{
					indices.push_back((unsigned int)cgltf_accessor_read_index(prim.indices, i));
				}
			}
			else
			{
				indices.reserve(posAcc->count);
				for (cgltf_size i = 0; i < posAcc->count; ++i)
				{
					indices.push_back((unsigned int)i);
				}
			}

			Mesh mesh;

			if (!mesh.Create(vertices, indices))
			{
				LOG_ERROR("Model: failed to create GPU mesh for primitive {} of mesh {}", pi, mi);
				continue;
			}
			mesh.SetupInstancing(1);

			m_Meshes.push_back(std::move(mesh));
		}
	}

	cgltf_free(data);

	LOG_INFO("Model: loaded '{}' - {} submesh(es)", path, m_Meshes.size());
	return !m_Meshes.empty();
}

void Model::Draw()
{
	std::vector<glm::mat4> instance = { transform.GetMatrix() };
	for (auto& mesh : m_Meshes)
	{
		mesh.UpdateInstances(instance);
		mesh.DrawInstanced(1);
	}
}

void Model::Destroy()
{
	for (auto& mesh : m_Meshes)
	{
		mesh.Destroy();
	}

	m_Meshes.clear();
}