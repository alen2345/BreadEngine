#pragma once  

#include <SDL3/SDL_video.h>
#include "Shader.h"
class Application
{
public:

	Application() = default;
	~Application();

	Application(const Application&) = delete;
	Application& operator=(const Application&) = delete;

	bool Init();
	void Run();

private:
	void ProcessEvents();
	void Update(float dt);
	void Render();
	void Shutdown();

	SDL_Window* m_Window = nullptr;
	SDL_GLContext m_GLContext = nullptr;
	bool m_Running = false;

	Shader m_Shader;

	unsigned int m_VAO = 0; // NONE
	unsigned int m_VBO = 0;
};