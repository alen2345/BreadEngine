#pragma once

#include <string>

class Texture
{
public:
	Texture() = default;
	~Texture();

	Texture(const Texture&) = delete;
	Texture& operator=(const Texture&) = delete;

	bool LoadFromFile(const std::string& path);
	bool CreateChecker(int size = 256, int cells = 8); //Texture test.
	void Bind(unsigned int slot = 0) const;
	void Destroy();

private:
	bool Upload(const unsigned char* rgba, int width, int height);

	unsigned int m_ID = 0; // 0 = no texture.
	int m_Width = 0;
	int m_Height = 0;
};