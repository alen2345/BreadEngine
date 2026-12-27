#include "Core/Application.h"
#include "Debug/Log.h"
#include "Debug/Profiler.h"

#include <glad/glad.h>
#include <SDL3/SDL.h>
#include <string>
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_opengl3.h>

//LOOPS APPLICATION//
bool Application::Init()
{
	if (!SDL_Init(SDL_INIT_VIDEO))
	{
		LOG_ERROR("SDL_Init failed: {}", SDL_GetError());
		return false;
	}

	//OpenGL 3.3 Core Context-
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
	SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24); // 24-bit depth buffer

	m_Window = SDL_CreateWindow("BreadEngine", 1280, 720,
		SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE); // Name, Resolution

	if (!m_Window)
	{
		LOG_ERROR("SDL_CreateWindow failed: {}", SDL_GetError());
		return false;
	}

	//OpenGL State Context-
	m_GLContext = SDL_GL_CreateContext(m_Window);
	if (!m_GLContext)
	{
		LOG_ERROR("SDL_GL_CreateContext failed: {}", SDL_GetError());
		return false;
	}

	//Testing if GLAD failed to look OpenGL functions through SDL-
	if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress))
	{
		LOG_ERROR("Failed to load OpenGL functions");
		return false;
	}

	ApplyVSync(); // Vsync ON-

	LOG_INFO("OpenGL {} on {}", reinterpret_cast<const char*>(glGetString(GL_VERSION)), reinterpret_cast<const char*>(glGetString(GL_RENDERER)));

	int w = 0, h = 0;
	SDL_GetWindowSizeInPixels(m_Window, &w, &h); //Windows Resolution Size-
	glViewport(0, 0, w, h);

	if (h > 0) m_Camera.aspect = (float)w / (float)h;

	glEnable(GL_DEPTH_TEST);

	Profiler::Get().InitGpu();

	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGui::StyleColorsDark();
	ImGui_ImplSDL3_InitForOpenGL(m_Window, m_GLContext);
	ImGui_ImplOpenGL3_Init("#version 330 core");

	m_Camera.position = glm::vec3(0.0f, 1.0f, 4.0f);
	m_Camera.pitch = -15.0f;

	const char* basePath = SDL_GetBasePath();
	std::string base = basePath ? basePath : "";

	if (!m_Shader.LoadFromFiles(base + "shaders/basic.vert",
								  base + "shaders/basic.frag"))
	{
		LOG_ERROR("Failed to load shaders");
		return false;
	}

	LOG_INFO("Shader loaded");

	if (!m_Texture.LoadFromFile(base + "textures/test.png"))
	{
		LOG_WARN("No test.png found, using checkerboard texture");
		m_Texture.CreateChecker();
	}

	std::vector<float> vertices =
	{   
		-0.5f, -0.5f, 0.5f,  0,0,1, 0,0,  0.5f, -0.5f, 0.5f,  0,0,1,  1,0,//front
		0.5f, 0.5f, 0.5f,  0,0,1, 1,1,   -0.5f, 0.5f, 0.5f,  0,0,1,  0,1,//normal(0, 0, 1)

		0.5f, -0.5f, -0.5f,  0,0,-1, 0,0,  -0.5f, -0.5f, -0.5f,  0,0,-1,  1,0,//back 
		-0.5f, 0.5f, -0.5f,  0,0,-1, 1,1,  0.5f, 0.5f, -0.5f,  0,0,-1,  0,1,//normal(0, 0, -1)


		0.5f, -0.5f, 0.5f,  1, 0, 0, 0,0,  0.5f, -0.5f, -0.5f,  1,0,0, 1,0,//right  
		0.5f, 0.5f, -0.5f,  1, 0, 0, 1,1,  0.5f, 0.5f, 0.5f,  1,0,0, 0,1,//normal(1, 0, 0)


		-0.5f, -0.5f, -0.5f,  -1,0,0, 0,0,  -0.5f, -0.5f, 0.5f, -1,0,0, 1,0,//left
		-0.5f, 0.5f, 0.5f,  -1,0,0, 1,1,  -0.5f, 0.5f, -0.5f, -1,0,0, 0,1,//normal(-1, 0, 0)


		-0.5f, 0.5f, 0.5f,  0,1,0, 0,0,  0.5f, 0.5f, 0.5f,  0,1,0, 1,0,//top 
		0.5f, 0.5f, -0.5f,  0,1,0, 1,1,  -0.5f, 0.5f, -0.5f, 0,1,0, 0,1,//normal(0, -1, 0)


		-0.5f, -0.5f, -0.5f,  0,-1,0, 0,0, 0.5f, -0.5f, -0.5f, 0,-1,0, 1,0,//bottom(-y)  
		0.5f, -0.5f, 0.5f,  0,-1,0, 1,1,  -0.5f, -0.5f, 0.5f, 0,-1,0, 0,1//normal(0, -1, 0)

	};

	const int gridSize = 10;
	const float spacing = 2.5f;

	m_CubeBoundingRadius = 0.5f * std::sqrt(3.0f);

	m_CubeTransform.clear();
	for (int x = 0; x < gridSize; ++x)
	{
		for (int z = 0; z < gridSize; ++z)
		{
			Transform t;
			t.position = glm::vec3((x - gridSize / 2) * spacing, 0.0f, (z - gridSize / 2) * spacing);
			m_CubeTransform.push_back(t);
		}
	}
	m_TotalCubes = (int)m_CubeTransform.size();

	std::vector<unsigned int>indices; 
	for (unsigned int face = 0; face < 6; ++face)
	{
		unsigned int b = face * 4; // index of the first vertex face
		indices.insert(indices.end(), { b, b + 1, b + 2,  b + 2, b + 3, b });
	}

	if (!m_Terrain.Generate(/*chunksPerSide*/ 4, /*chunkResolution*/ 10, /*cellSize*/ 1.0f, /*uvTileSize*/ 2.0f,
		/*heightScale*/ 4.0f, /*noiseScale*/ 0.08f))
	{
		LOG_ERROR("Failed to create terrain");
		return false;
	}

	if (!m_Mesh.Create(vertices, indices))
	{
		LOG_ERROR("Failed to create cube mesh");
		return false;
	}

	m_Mesh.SetupInstancing(m_TotalCubes);

	if (!m_TestModel.LoadFromFile(base + "models/Box.glb"))
	{
		LOG_WARN("No test model found - skipping model draw");
	}
	else
	{
		m_TestModel.transform.position = glm::vec3(0.0f, 6.0f, 0.0f); // float above terrain/cube
		m_TestModel.transform.scale = glm::vec3(2.0f);
	}

	m_Running = true;
	SetMouseCaptured(true);
	//SDL_SetWindowRelativeMouseMode(m_Window, true); // hide cursor. report raw movement.
	return true;
}

void Application::Run()
{
	Uint64 last = SDL_GetPerformanceCounter();

	while (m_Running)
	{
		Uint64 now = SDL_GetPerformanceCounter();
		float dt = float(now - last) / float(SDL_GetPerformanceFrequency());
		last = now;

		Profiler::Get().BeginFrame(dt);

		{ ScopedTimer t(Profiler::Section::Events); ProcessEvents(); }
		{ ScopedTimer t(Profiler::Section::Update); Update(dt); }

		//ProcessEvents();
		//Update(dt);
		Render();

		//FrameLimiter
		if (m_TargetFPS > 0)
		{
			const Uint64 targetNs = 1000000000ull / (Uint64)m_TargetFPS;
			const Uint64 elapsedNs = (SDL_GetPerformanceCounter() - now) * 1000000000ull / SDL_GetPerformanceFrequency();

			if (elapsedNs < targetNs)
			{
				SDL_DelayPrecise(targetNs - elapsedNs);
			}
		}
	}
}

void Application::ProcessEvents()
{
	m_Input.BeginFrame(); // reset values first per-frame

	SDL_Event e;
	while (SDL_PollEvent(&e))
	{
		ImGui_ImplSDL3_ProcessEvent(&e);
		m_Input.HandleEvent(e);

		switch (e.type)
		{
		case SDL_EVENT_QUIT:
			m_Running = false;
			break;

		case SDL_EVENT_KEY_DOWN:
			if (e.key.key == SDLK_ESCAPE)
			{
				m_Running = false;
			}

			//Panel key
			if (e.key.key == SDLK_F1 && !e.key.repeat)
			{
				m_ShowDebug = !m_ShowDebug;
				SetMouseCaptured(!m_ShowDebug);	
			}

			//Mouse cursor switch
			//if (e.key.key == SDLK_TAB && !e.key.repeat)
			//{
			//	SetMouseCaptured(!m_MouseCaptured);
			//}
			break;

		case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
			glViewport(0, 0, e.window.data1, e.window.data2);

			if (e.window.data2 > 0)
			{
				m_Camera.aspect = (float)e.window.data1 / (float)e.window.data2;
			}

			break;
		} 
	}
}

void Application::Update(float dt)
{

	if (m_SpinCube)
	{
		m_Time += dt;
		glm::quat rot = glm::angleAxis(m_Time, glm::normalize(glm::vec3(0.5f, 1.0f, 0.0f)));
		for (auto& t : m_CubeTransform)
		{
			t.rotation = rot;
		}
	}

	if(m_ColorCycle)
	{
		m_ColorCycleTimer += dt;
		if (m_ColorCycleTimer >= m_ColorCycleInterval)
		{
			m_ColorCycleTimer = 0.0f;
			m_ColorCycleTarget = RandomColor();
		}

		m_LightColor = glm::mix(m_LightColor, m_ColorCycleTarget, dt * m_ColorCycleSpeed);
	}

	if (!m_MouseCaptured)
	{
		return; //free cursor
	}

	// Mouse Look
	glm::vec2 d = m_Input.GetMouseDelta();
	m_Camera.yaw += d.x * m_Sensitivity; // left and right
	m_Camera.pitch -= d.y * m_Sensitivity; // up and down
	m_Camera.pitch = glm::clamp(m_Camera.pitch, -89.0f, 89.0f);

	float speed = m_MoveSpeed;
	if (m_Input.IsKeyDown(SDL_SCANCODE_LSHIFT)) speed *= 3.0f;

	glm::vec3 forward = m_Camera.GetForward();
	glm::vec3 right = m_Camera.GetRight();
	glm::vec3 up(0.0f, 1.0f, 0.0f);

	glm::vec3 move(0.0f);
	//movement keys
	if (m_Input.IsKeyDown(SDL_SCANCODE_W)) move += forward;
	if (m_Input.IsKeyDown(SDL_SCANCODE_S)) move -= forward; // backward
	if (m_Input.IsKeyDown(SDL_SCANCODE_D)) move += right;
	if (m_Input.IsKeyDown(SDL_SCANCODE_A)) move -= right; // left
	if (m_Input.IsKeyDown(SDL_SCANCODE_E)) move += up;
	if (m_Input.IsKeyDown(SDL_SCANCODE_Q)) move -= up; // down

	if (glm::length(move) > 0.0f)
	{
		m_Camera.position += glm::normalize(move) * speed * dt;
	}

}

void Application::Render()
{
	glm::mat4 view = m_Camera.GetViewMatrix();
	glm::mat4 proj = m_Camera.GetProjectionMatrix();

	m_Frustum.ExtractFromMatrix(proj * view);

	static std::vector<glm::mat4> visibleModels;
	visibleModels.clear();

	m_DrawnCubes = 0;
	m_CulledCubes = 0;

	for (auto& cubeT : m_CubeTransform)
	{

		if (m_EnableCulling && !m_Frustum.SphereInFrustum(cubeT.position, m_CubeBoundingRadius))
		{
			++m_CulledCubes;
			continue;
		}

		//glm::mat4 model = cubeT.GetMatrix();
		//glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(model)));

		//m_Shader.SetMat4("uModel", model);
		//m_Shader.SetMat3("uNormalMatrix", normalMatrix);
		//m_Mesh.Draw();

		visibleModels.push_back(cubeT.GetMatrix());
		++m_DrawnCubes;
	}

	glClearColor(0.08f, 0.08f, 0.12f, 1.0f); //App Background Color
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	//Drawing
	//Scene
	Profiler::Get().BeginGpu();
	{
		ScopedTimer t(Profiler::Section::SceneCpu);

		//Shaders
		m_Shader.Bind();
		m_Texture.Bind();
		m_Shader.SetInt("uTexture", 0);
		m_Shader.SetMat4("uView", view);
		m_Shader.SetMat4("uProjection", proj);
		m_Shader.SetVec3("uLightDir", glm::normalize(m_LightDir));
		m_Shader.SetVec3("uLightColor", m_LightColor);
		m_Shader.SetVec3("uViewPos", m_Camera.position);
		m_Shader.SetFloat("uAmbientStrength", m_AmbientStrength);
		m_Shader.SetFloat("uSpecularStrength", m_SpecularStrength);
		m_Shader.SetFloat("uShininess", m_Shininess);

		//Terrain
		m_Terrain.Draw(m_Frustum, m_EnableCulling);

		//Testing gltf 3d model. 
		m_TestModel.Draw();
		if (m_InspectorSelection == InspectorType::Model)
		{
			glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
			m_TestModel.Draw();
			glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
		}

		if (!visibleModels.empty())
		{
			m_Mesh.UpdateInstances(visibleModels);
			m_Mesh.DrawInstanced((int)visibleModels.size());
		}

		//Wireframe highlight for selected object
		if (m_InspectorSelection == InspectorType::Cube &&
			m_InspectorCubeIndex >= 0 && m_InspectorCubeIndex < (int)m_CubeTransform.size())
		{
			Transform highlight = m_CubeTransform[m_InspectorCubeIndex];
			highlight.scale *= 1.05f; // avoid z-fighting with the solid cube underneath

			std::vector<glm::mat4> single = { highlight.GetMatrix() };
			m_Mesh.UpdateInstances(single);

			glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
			m_Mesh.DrawInstanced(1);
			glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
		}
	}
	Profiler::Get().EndGpu();

	ImGuiIO& io = ImGui::GetIO();
	if (m_MouseCaptured)
	{
		io.ConfigFlags |= ImGuiConfigFlags_NoMouse;
	}
	else
	{
		io.ConfigFlags &= ~ImGuiConfigFlags_NoMouse;
	}

	ImGui_ImplOpenGL3_NewFrame();
	ImGui_ImplSDL3_NewFrame();
	ImGui::NewFrame();

	if (m_ShowDebug)
	{
		ImGui::Begin("Debug");
		ImGui::Text("FPS: %.0f (%.2f ms)", io.Framerate, 1000.0f / io.Framerate);
		ImGui::Separator();

		//Camera
		ImGui::Text("Camera");
		ImGui::Text("Position: %.2f, %.2f, %.2f",
			m_Camera.position.x, m_Camera.position.y, m_Camera.position.z);
		ImGui::Text("Yaw %.1f, Pitch %.1f", m_Camera.yaw, m_Camera.pitch);
		ImGui::SliderFloat("FOV", &m_Camera.fov, 30.0f, 120.0f);
		ImGui::SliderFloat("Move speed", &m_MoveSpeed, 1.0f, 40.0f);
		ImGui::SliderFloat("Mouse Sensitivity", &m_Sensitivity, 0.01f, 0.5f);
		ImGui::Separator();

		//Lighting
		ImGui::Text("Lighting");
		ImGui::SliderFloat3("Light Direction", &m_LightDir.x, -1.0f, 1.0f);
		ImGui::ColorEdit3("Light Color", &m_LightColor.x);
		ImGui::SliderFloat("Ambient", &m_AmbientStrength, 0.0f, 1.0f);
		ImGui::SliderFloat("Specular", &m_SpecularStrength, 0.0f, 2.0f);
		ImGui::SliderFloat("Shininess", &m_Shininess, 1.0f, 256.0f);
		ImGui::Separator();

		//Frustum Culling
		ImGui::Checkbox("Enable Frustum Culling", &m_EnableCulling);
		ImGui::Text("Object: %d drawn, %d culled, %d total", m_DrawnCubes, m_CulledCubes, m_TotalCubes);

		ImGui::Text("Terrain: %d drawn, %d culled, %d total",
			m_Terrain.GetChunksDrawn(), m_Terrain.GetChunksCulled(), m_Terrain.GetChunksTotal());

		//RandomColor Randomizer
		if (ImGui::Button("Randomize Light Color"))
		{
			m_LightColor = RandomColor();
		}
		ImGui::Checkbox("Cycle Colors", &m_ColorCycle);
		if (m_ColorCycle)
		{
			ImGui::SliderFloat("New Cycle interval (s)", &m_ColorCycleInterval, 0.2f, 5.0f);
			ImGui::SliderFloat("Blend Speed", &m_ColorCycleSpeed, 0.2f, 10.0f);
		}

		ImGui::Checkbox("Spin cube", &m_SpinCube);

		//Vsync Toggle
		if (ImGui::Checkbox("Vsync", &m_VSync))
		{
			ApplyVSync();

			if (m_VSync)
			{
				SetTargetFPS(60.0f);
			}
		}

		//Framerate config
		float fps = m_TargetFPS;

		ImGui::BeginDisabled(m_VSync);

		if (ImGui::SliderFloat("FPS cap (0 = no cap)", &fps, 0.0f, 120.0f))
		{
			SetTargetFPS(fps);
		}

		ImGui::EndDisabled();

		ImGui::TextDisabled("Framerate Toggler");
		if (ImGui::Button("24 (animatic)"))\
		{
			ImGui::SameLine();
			m_VSync = false;
			SetTargetFPS(24.0f);
		}
		if (ImGui::Button("30 FPS"))
		{
			ImGui::SameLine();
			ApplyVSync();
			m_VSync = false;
			SetTargetFPS(30.0f);
		}
		if (ImGui::Button("60 FPS"))
		{
			ImGui::SameLine();
			ApplyVSync();
			m_VSync = false;
			SetTargetFPS(60.0f);
		}
		if (ImGui::Button("60 Consistency Vsync screen tearing (Experimental)"))
		{
			ImGui::SameLine();
			ApplyVSync();
			m_VSync = false;
			SetTargetFPS(59.94f);
		}
		if (ImGui::Button("120 FPS"))
		{
			ImGui::SameLine();
			m_VSync = false;
			ApplyVSync();
			SetTargetFPS(120.0f);
		}
		if (ImGui::Button("No Cap"))
		{
			m_VSync = false;
			ApplyVSync();
			SetTargetFPS(0);
		}
		//____________________________

		ImGui::Separator();
		if (ImGui::CollapsingHeader("Profiler", ImGuiTreeNodeFlags_DefaultOpen))
		{
			Profiler::Get().DrawUI();
		}

		ImGui::TextDisabled("Tab: release cursor    F1: hide panel");
		ImGui::End();

		DrawInspector();
	}

	ImGui::Render();
	ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

	SDL_GL_SwapWindow(m_Window); //Finished Frame here
}

void Application::SetMouseCaptured(bool captured)
{
	m_MouseCaptured = captured;
	SDL_SetWindowRelativeMouseMode(m_Window, captured); // lock or free mouse cursor

	if (!captured)
	{
		int w = 0, h = 0;
		SDL_GetWindowSize(m_Window, &w, &h);
		SDL_WarpMouseInWindow(m_Window, w / 2.0f, h / 2.0f);
	}
}

void Application::SetTargetFPS(float fps)
{
	m_TargetFPS = (fps < 0) ? 0 : fps;
	LOG_INFO("Target FPS: {}", m_TargetFPS == 0 ? "Unlimited" : std::to_string(m_TargetFPS));
}

void Application::ApplyVSync()
{
	if (!m_VSync)
	{
		SDL_GL_SetSwapInterval(0);
		return;
	}

	if (SDL_GL_SetSwapInterval(-1))
	{
		LOG_INFO("VSync: adaptive");
	}
	else
	{
		LOG_INFO("VSync: on (adaptive not supported)");
	}
}

void Application::DrawInspector()
{
	ImGui::Begin("Inspector");

	//Camera Inspector
	if (ImGui::Selectable("Camera", m_InspectorSelection == InspectorType::Camera))
	{
		m_InspectorSelection = InspectorType::Camera;
	}

	//Model Inspector
	if (ImGui::Selectable("Model", m_InspectorSelection == InspectorType::Model))
	{
		m_InspectorSelection = InspectorType::Model;
	}

	//Terrain Inspector (read-only for now)
	ImGui::Text("Terrain: %d chunks", m_Terrain.GetChunksTotal());

	//Cube Grid: scrollable selectable list
	if (ImGui::CollapsingHeader("Cubes", ImGuiTreeNodeFlags_DefaultOpen))
	{
		ImGui::BeginChild("CubeList", ImVec2(0, 150), true);
		for (int i = 0; i < m_TotalCubes; ++i)
		{
			bool selected = (m_InspectorSelection == InspectorType::Cube && m_InspectorCubeIndex == i);
			std::string label = "Cube" + std::to_string(i);
			if (ImGui::Selectable(label.c_str(), selected))
			{
				m_InspectorSelection = InspectorType::Cube;
				m_InspectorCubeIndex = i;
			}
		}
		ImGui::EndChild();
	}

	//Properties
	ImGui::Separator();
	ImGui::Text("Properties");

	switch (m_InspectorSelection)
	{
	case InspectorType::Camera:
		ImGui::DragFloat3("Position##insp", &m_Camera.position.x, 0.1f);
		ImGui::DragFloat("Yaw##insp", &m_Camera.yaw, 0.5f);
		ImGui::DragFloat("Pitch##insp", &m_Camera.pitch, 0.5f, -89.0f, 89.0f);
		break;

	case InspectorType::Model:
		ImGui::DragFloat3("Position##insp", &m_TestModel.transform.position.x, 0.1f);
		ImGui::DragFloat3("Scale##insp", &m_TestModel.transform.scale.x, 0.05f);
		break;

	case InspectorType::Cube:
		if (m_InspectorCubeIndex >= 0 && m_InspectorCubeIndex < (int)m_CubeTransform.size())
		{
			Transform& t = m_CubeTransform[m_InspectorCubeIndex];
			ImGui::DragFloat3("Position##insp", &t.position.x, 0.1f);
			ImGui::DragFloat3("Scale##insp", &t.scale.x, 0.05f);
			if (m_SpinCube)
			{
				ImGui::TextDisabled("(Rotation is overwritten every frame when cube spinning)");
			}
		}
		break;
	default:
		ImGui::TextDisabled("Select");
		break;
	}

	if (m_InspectorSelection != InspectorType::None)
	{
		if (ImGui::Button("Focus Camera"))
		{
			FocusCameraOn(GetSelectedWorldPosition());
		}
	}
	ImGui::End();
}

void Application::FocusCameraOn(const glm::vec3& target)
{
	glm::vec3 offset(0.0f, 2.0f, 6.0f);
	m_Camera.position = target + offset;

	glm::vec3 toTarget = glm::normalize(target - m_Camera.position);
	m_Camera.pitch = glm::degrees(asin(toTarget.y));
	m_Camera.yaw = glm::degrees(atan2(toTarget.z, toTarget.x));
}

void Application::Shutdown()
{
	m_TestModel.Destroy();
	m_Terrain.Destroy();
	m_Mesh.Destroy();
	m_Texture.Destroy();
	m_Shader.Destroy();

	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplSDL3_Shutdown();
	ImGui::DestroyContext();

	Profiler::Get().ShutdownGpu();

	if (m_GLContext)
	{
		SDL_GL_DestroyContext(m_GLContext);
		m_GLContext = nullptr;
	}

	if (m_Window)
	{
		SDL_DestroyWindow(m_Window);
		m_Window = nullptr;
	}

	SDL_Quit();
}

glm::vec3 Application::RandomColor()
{
	static std::mt19937 rng(std::random_device{}());
	static std::uniform_real_distribution<float> dist(0.0f, 1.0f);

	return glm::vec3(dist(rng), dist(rng), dist(rng));
}

glm::vec3 Application::GetSelectedWorldPosition() const
{
	switch (m_InspectorSelection)
	{
	case InspectorType::Camera: return m_Camera.position;
	case InspectorType::Model: return m_TestModel.transform.position;
	case InspectorType::Cube:
		if (m_InspectorCubeIndex >= 0 && m_InspectorCubeIndex < (int)m_CubeTransform.size())
		{
			return m_CubeTransform[m_InspectorCubeIndex].position;
		}
		return glm::vec3(0.0f);
	default: return glm::vec3(0.0f);
	}
}

Application::~Application()
{
	Shutdown();
}