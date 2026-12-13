#pragma once  

#include <SDL3/SDL_video.h>

#include "Shader.h"
#include "Mesh.h"
#include "Transform.h"
#include "Camera.h"
#include "Input.h"
#include "Texture.h"

class Application
{
public:
	void SetTargetFPS(float fps);
	int GetTargetFPS() const { return m_TargetFPS;  }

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
	void SetMouseCaptured(bool captured);
	void ApplyVSync();

	SDL_Window* m_Window = nullptr;
	SDL_GLContext m_GLContext = nullptr;
	bool m_Running = false;

	Shader m_Shader;
	Mesh m_Mesh;
	Texture m_Texture;
	Transform m_CubeTransform;
	Camera m_Camera;
	Input m_Input;

	float m_Time = 0.0f;
	float m_MoveSpeed = 4.0f;
	float m_Sensitivity = 0.1f;
	float m_TargetFPS = 0; //0 = No Cap
	
	bool m_MouseCaptured = false;
	bool m_ShowDebug = true;
	bool m_SpinCube = true;
	bool m_VSync = true;
};