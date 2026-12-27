#include "Texture/Texture.h"

#include <glad/glad.h>
#include <cstdio>
#include <vector>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

bool Texture::Upload(const unsigned char* rgba, int width, int height)
{
	Destroy();

	glGenTextures(1, &m_ID);
	glBindTexture(GL_TEXTURE_2D, m_ID);

	//Wrapping
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

	//Filtering
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	//Send to the gpu a copies.
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, rgba);

	//Build the copies
	glGenerateMipmap(GL_TEXTURE_2D);

	m_Width = width;
	m_Height = height;
	return true;
}

bool Texture::LoadFromFile(const std::string& path)
{
	stbi_set_flip_vertically_on_load(1);

	int w = 0, h = 0, channels = 0;
	unsigned char* pixels = stbi_load(path.c_str(), &w, &h, &channels, 4);
	if(!pixels)
	{
		std::printf("Texture: could not load '%s' : %s\n", path.c_str(), stbi_failure_reason());
		return false;
	}

	bool ok = Upload(pixels, w, h);
	stbi_image_free(pixels);
	return ok;
}

void Texture::Bind(unsigned int slot) const
{
	glActiveTexture(GL_TEXTURE0 + slot);
	glBindTexture(GL_TEXTURE_2D, m_ID);
}

bool Texture::CreateChecker(int size, int cells)
{
	std::vector<unsigned char> pixels(size * size * 4);
	int cellSize = size / cells;
	
	//Loops
	for (int y = 0; y < size; ++y)
		for (int x = 0; x < size; ++x)
		{
			bool light = ((x / cellSize) + (y / cellSize)) % 2 == 0;
			unsigned char c = light ? 230 : 60;
			int i = (y * size + x) * 4;
			pixels[i + 0] = c;
			pixels[i + 1] = c;
			pixels[i + 2] = c;
			pixels[i + 3] = 255;
		}

	return Upload(pixels.data(), size, size);
}

void Texture::Destroy()
{
	if (m_ID)
	{
		glDeleteTextures(1, &m_ID);
		m_ID = 0;
	}
}

Texture::~Texture()
{
	Destroy();
}
