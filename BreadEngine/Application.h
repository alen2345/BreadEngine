#pragma once  

#include <SDL3/SDL_video.h>
#include "Shader.h"
#include "Mesh.h"
#include "Transform.h"
#include "Camera.h"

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
	Mesh m_Mesh;
	Transform m_CubeTransform;
	Camera m_Camera;

	float m_Time = 0.0f;
};