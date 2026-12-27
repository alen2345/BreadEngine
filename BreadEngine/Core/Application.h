#pragma once  

#include <SDL3/SDL_video.h>
#include <random>

#include "Shader/Shader.h"
#include "Mesh/Mesh.h"
#include "Camera/Camera.h"
#include "Camera/Frustum.h"
#include "Input/Input.h"
#include "Texture/Texture.h"
#include "Scene/Transform.h"
#include "Scene/Terrain.h"
#include "Scene/Model.h"

enum class InspectorType { None, Camera, Model, Cube};

class Application
{
public:
	void SetTargetFPS(float fps);
	float GetTargetFPS() const { return m_TargetFPS;  }

	Application() = default;
	~Application();

	Application(const Application&) = delete;
	Application& operator=(const Application&) = delete;

	bool Init();
	void Run();

private:
	enum class InspectorType { None, Camera, Model, Cube };

	void ProcessEvents();
	void Update(float dt);
	void Render();
	void Shutdown();
	void SetMouseCaptured(bool captured);
	void ApplyVSync();

	SDL_Window* m_Window = nullptr;
	SDL_GLContext m_GLContext = nullptr;
	bool m_Running = false;

	//Component
	Shader m_Shader;
	Mesh m_Mesh;
	Texture m_Texture;
	Camera m_Camera;
	Input m_Input;
	Frustum m_Frustum;
	Terrain m_Terrain;
	Model m_TestModel;

	//Inspector
	InspectorType m_InspectorSelection = InspectorType::None;
	int m_InspectorCubeIndex = -1;

	void DrawInspector();
	glm::vec3 GetSelectedWorldPosition() const;
	void FocusCameraOn(const glm::vec3& target);

	//Cube
	std::vector<Transform> m_CubeTransform;
	int m_TotalCubes = 0;
	int m_DrawnCubes = 0;
	int m_CulledCubes = 0;
	
	//Lighting
	glm::vec3 m_LightDir{ -0.4f, -0.8f, -0.3f };
	glm::vec3 m_LightColor{ 1.0f, 0.95f, 0.85f };
	glm::vec3 RandomColor();
	glm::vec3 m_ColorCycleTarget{ 1.0f, 1.0f, 1.0f };
	float m_AmbientStrength = 0.15f;
	float m_SpecularStrength = 0.4f;
	float m_Shininess = 32.0f;
	float m_ColorCycleTimer = 0.0f;
	float m_ColorCycleInterval = 0.3f;
	float m_ColorCycleSpeed = 2.0f;

	//System
	float m_Time = 0.0f;
	float m_MoveSpeed = 4.0f;
	float m_Sensitivity = 0.1f;

	//Framerate
	float m_TargetFPS = 0; //0 = No Cap
	
	//Culling system
	bool m_EnableCulling = true;
	float m_CubeBoundingRadius = 0.0f;

	//DebugPanel
	bool m_MouseCaptured = false;
	bool m_ShowDebug = false;
	bool m_SpinCube = true;
	bool m_VSync = true;
	bool m_ColorCycle = false;
};